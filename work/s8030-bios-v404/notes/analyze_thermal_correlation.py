#!/usr/bin/env python3
"""Correlate RAM bandwidth state transitions with recorded temperature signals."""

from __future__ import annotations

import csv
import json
import math
import statistics
from pathlib import Path


ROOT = Path(__file__).resolve().parents[3]
CASE = ROOT / "work" / "s8030-bios-v404"
EVIDENCE = CASE / "evidence"


def read_csv(path: Path) -> list[dict[str, float]]:
    rows = []
    with path.open(newline="", encoding="utf-8-sig") as source:
        for row in csv.DictReader(source):
            parsed = {}
            for key, value in row.items():
                try:
                    parsed[key] = float(value)
                except (TypeError, ValueError):
                    parsed[key] = value
            rows.append(parsed)
    return rows


def med(values: list[float]) -> float:
    return float(statistics.median(values)) if values else 0.0


def mean(values: list[float]) -> float:
    return float(statistics.fmean(values)) if values else 0.0


def pearson(xs: list[float], ys: list[float]) -> float | None:
    if len(xs) != len(ys) or len(xs) < 3:
        return None
    mx, my = mean(xs), mean(ys)
    numerator = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
    denominator = math.sqrt(
        sum((x - mx) ** 2 for x in xs) * sum((y - my) ** 2 for y in ys)
    )
    return numerator / denominator if denominator else None


def first_cross(rows: list[dict[str, float]], field: str, threshold: float) -> float | None:
    for row in rows:
        value = row.get(field)
        if isinstance(value, float) and value >= threshold:
            return float(row["elapsed_s"])
    return None


def analyze_round(rows: list[dict[str, float]], prefix: str) -> dict[str, object]:
    bandwidth_field = f"{prefix}_total_gbs"
    rows = [row for row in rows if 0.0 <= row["elapsed_s"] <= 100.0]
    baseline = med([
        row[bandwidth_field] for row in rows if row["elapsed_s"] <= 10.0
    ])
    low = med([
        row[bandwidth_field] for row in rows if row["elapsed_s"] >= 80.0
    ])
    transition_level = (baseline + low) / 2.0
    drop_time = None
    for index in range(1, len(rows) - 2):
        if rows[index]["elapsed_s"] < 5:
            continue
        window = [rows[index + delta][bandwidth_field] for delta in range(3)]
        if all(value < transition_level for value in window):
            drop_time = float(rows[index]["elapsed_s"])
            break

    drop_row = rows[-1]
    if drop_time is not None:
        drop_row = min(rows, key=lambda row: abs(row["elapsed_s"] - drop_time))
    temp_fields = [
        field for field in rows[0]
        if field.endswith("_C")
    ]
    temperatures = {}
    for field in temp_fields:
        values = [
            (row["elapsed_s"], row[field])
            for row in rows
            if isinstance(row[field], float)
        ]
        if not values:
            continue
        bandwidth_values = [
            row[bandwidth_field]
            for row in rows
            if isinstance(row[field], float)
        ]
        temperature_values = [value for _, value in values]
        temperatures[field] = {
            "at_drop_C": drop_row.get(field),
            "max_0_100_C": max(temperature_values),
            "correlation_with_bandwidth": pearson(temperature_values, bandwidth_values),
            "first_cross_C": {
                str(threshold): first_cross(rows, field, threshold)
                for threshold in (60, 64, 65, 66, 67, 68, 70, 75, 88)
            },
        }
    return {
        "prefix": prefix,
        "baseline_gbs": baseline,
        "low_gbs": low,
        "transition_level_gbs": transition_level,
        "drop_time_s": drop_time,
        "drop_row": {
            "elapsed_s": drop_row["elapsed_s"],
            bandwidth_field: drop_row.get(bandwidth_field),
            **{field: drop_row.get(field) for field in temp_fields},
        },
        "temperatures": temperatures,
    }


def analyze_round3() -> dict[str, object]:
    rows = read_csv(ROOT / "ram_jc42_100ms.csv")
    event_time = 18.657
    nearest = min(rows, key=lambda row: abs(row["elapsed_s"] - event_time))
    pre = [row for row in rows if 17.0 <= row["elapsed_s"] <= 18.5]
    post = [row for row in rows if 19.0 <= row["elapsed_s"] <= 25.0]
    relevant_fields = [
        key for key in rows[0]
        if key.endswith(".temp1_input")
        or key.endswith(".temp1_max")
        or key.endswith(".temp1_max_alarm")
        or key.endswith(".temp1_crit")
    ]
    return {
        "event_time_s": event_time,
        "nearest_sample_s": nearest["elapsed_s"],
        "values_at_nearest": {field: nearest.get(field) for field in relevant_fields},
        "pre_event_median": {field: med([float(row[field]) for row in pre]) for field in relevant_fields},
        "post_event_median": {field: med([float(row[field]) for row in post]) for field in relevant_fields},
        "max_alarm": {
            field: max(float(row[field]) for row in rows)
            for field in relevant_fields
            if field.endswith(".temp1_max_alarm")
        },
        "max_input": {
            field: max(float(row[field]) for row in rows)
            for field in relevant_fields
            if field.endswith(".temp1_input")
        },
    }


def main() -> int:
    rows = read_csv(ROOT / "poweron_vs_hotrestart_synced_1s.csv")
    result = {
        "cold": analyze_round(rows, "cold"),
        "hot": analyze_round(rows, "hot"),
        "round3_jc42": analyze_round3(),
    }
    output = EVIDENCE / "thermal_correlation_summary.json"
    output.write_text(json.dumps(result, indent=2, ensure_ascii=False), encoding="utf-8")
    print(json.dumps(result, indent=2, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
