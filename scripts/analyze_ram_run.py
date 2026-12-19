import argparse
import csv
import json
import math
from pathlib import Path
import statistics


def read_csv(path):
    with path.open(newline="", encoding="utf-8-sig") as handle:
        return list(csv.DictReader(handle))


def number(value):
    try:
        return float(value)
    except (TypeError, ValueError):
        return None


def median(values):
    clean = [value for value in values if value is not None]
    return statistics.median(clean) if clean else None


def pearson(xs, ys):
    pairs = [
        (x, y)
        for x, y in zip(xs, ys)
        if x is not None and y is not None
    ]
    if len(pairs) < 3:
        return None
    mx = statistics.fmean(x for x, _ in pairs)
    my = statistics.fmean(y for _, y in pairs)
    numerator = sum((x - mx) * (y - my) for x, y in pairs)
    denominator = math.sqrt(
        sum((x - mx) ** 2 for x, _ in pairs)
        * sum((y - my) ** 2 for _, y in pairs)
    )
    return numerator / denominator if denominator else None


def nearest(rows, elapsed):
    return min(rows, key=lambda row: abs(row["elapsed_s"] - elapsed))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("prefix")
    parser.add_argument("--output")
    args = parser.parse_args()
    prefix = Path(args.prefix)

    bandwidth = read_csv(Path(f"{prefix}_bandwidth.csv"))
    events = read_csv(Path(f"{prefix}_events.csv"))
    bmc = read_csv(Path(f"{prefix}_sensor_1s.csv"))
    ubuntu = read_csv(Path(f"{prefix}_ubuntu_sensors_1s.csv"))

    start = next(
        float(row["elapsed_s"])
        for row in events
        if row["event"] == "benchmark_started"
    )
    for row in bandwidth:
        row["elapsed_s"] = float(row["elapsed_s"])
        row["total_gbs"] = float(row["total_gbs"])
    for rows in (bmc, ubuntu):
        for row in rows:
            row["elapsed_s"] = float(row["elapsed_s"]) - start
            for key, value in list(row.items()):
                if key == "elapsed_s":
                    continue
                parsed = number(value)
                if parsed is not None:
                    row[key] = parsed

    baseline = median(
        row["total_gbs"]
        for row in bandwidth
        if row["elapsed_s"] <= 10.0
    )
    low = median(
        row["total_gbs"]
        for row in bandwidth
        if row["elapsed_s"] >= bandwidth[-1]["elapsed_s"] - 30.0
    )
    threshold = max(10.0, baseline * 0.55)
    drop = next(
        row for row in bandwidth if row["total_gbs"] < threshold
    )
    drop_time = drop["elapsed_s"]

    def sensor_summary(rows):
        output = {}
        for key in rows[0]:
            if key in ("timestamp_utc", "phase", "sensor_error"):
                continue
            values = [
                (row["elapsed_s"], row[key])
                for row in rows
                if isinstance(row.get(key), float)
            ]
            if not values:
                continue
            pre = [
                value
                for elapsed, value in values
                if drop_time - 10.0 <= elapsed < drop_time
            ]
            post = [
                value
                for elapsed, value in values
                if drop_time <= elapsed <= drop_time + 10.0
            ]
            at_drop = nearest(
                [
                    {"elapsed_s": elapsed, key: value}
                    for elapsed, value in values
                ],
                drop_time,
            )
            bandwidth_pairs = [
                (
                    sensor_row[key],
                    row["total_gbs"],
                )
                for row in bandwidth
                for sensor_row in [nearest(rows, row["elapsed_s"])]
                if isinstance(sensor_row.get(key), float)
            ]
            output[key] = {
                "at_drop": at_drop.get(key),
                "nearest_elapsed_s": at_drop["elapsed_s"],
                "pre_10s_median": median(pre),
                "post_10s_median": median(post),
                "max": max(value for _, value in values),
                "correlation_with_bandwidth": pearson(
                    [pair[0] for pair in bandwidth_pairs],
                    [pair[1] for pair in bandwidth_pairs],
                ),
            }
        return output

    result = {
        "prefix": str(prefix),
        "benchmark_start_global_s": start,
        "baseline_gbs": baseline,
        "drop_detected_gbs": drop["total_gbs"],
        "drop_elapsed_s": drop_time,
        "low_gbs": low,
        "drop_ratio": drop["total_gbs"] / baseline if baseline else None,
        "bmc_temperatures": sensor_summary(bmc),
        "ubuntu_sensors": sensor_summary(ubuntu),
    }
    text = json.dumps(result, indent=2, ensure_ascii=False)
    if args.output:
        Path(args.output).write_text(text, encoding="utf-8")
    print(text)


if __name__ == "__main__":
    raise SystemExit(main())
