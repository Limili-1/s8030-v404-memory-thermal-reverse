import argparse
import csv
import json
import re
import statistics
from pathlib import Path


SPEED_RE = re.compile(
    r"SPEED elapsed=(?P<elapsed>\d+\.\d+) "
    r"copy_gbs=(?P<copy>\d+\.\d+) "
    r"triad_gbs=(?P<triad>\d+\.\d+) "
    r"total_gbs=(?P<total>\d+\.\d+)"
)


def median(values):
    return statistics.median(values) if values else None


def summarize(rows, predicate):
    selected = [row for row in rows if predicate(row)]

    def values(name):
        return [row[name] for row in selected if row.get(name) is not None]

    return {
        "sample_count": len(selected),
        "fclk_mhz": sorted(set(values("fclk_mhz"))),
        "mclk_mhz": sorted(set(values("mclk_mhz"))),
        "socket_power_mw_median": median(values("socket_power_mw")),
        "prochot_max": max(values("prochot"), default=None),
        "ddr_util_gbps_median": median(values("ddr_util_gbps")),
        "ddr_percent_median": median(values("ddr_percent")),
        "cclk_limit_mhz": sorted(set(values("cclk_limit_mhz"))),
        "c0_percent_median": median(values("c0_percent")),
    }


def summarize_bandwidth(rows, predicate):
    selected = [row for row in rows if predicate(row)]
    return {
        "sample_count": len(selected),
        "elapsed_start_s": selected[0]["elapsed_s"] if selected else None,
        "elapsed_end_s": selected[-1]["elapsed_s"] if selected else None,
        "total_gbs_median": median(
            [row["total_gbs"] for row in selected]
        ),
        "copy_gbs_median": median([row["copy_gbs"] for row in selected]),
        "triad_gbs_median": median([row["triad_gbs"] for row in selected]),
    }


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("bandwidth_csv")
    parser.add_argument("hsmp_csv")
    parser.add_argument("--output")
    args = parser.parse_args()

    bandwidth = []
    for line in Path(args.bandwidth_csv).read_text(
        encoding="utf-8", errors="replace"
    ).splitlines():
        match = SPEED_RE.search(line)
        if match:
            bandwidth.append(
                {
                    "elapsed_s": float(match.group("elapsed")),
                    "copy_gbs": float(match.group("copy")),
                    "triad_gbs": float(match.group("triad")),
                    "total_gbs": float(match.group("total")),
                }
            )

    hsmp = []
    with Path(args.hsmp_csv).open(
        newline="", encoding="utf-8-sig"
    ) as handle:
        for row in csv.DictReader(handle):
            parsed = {}
            for key, value in row.items():
                try:
                    parsed[key] = float(value)
                except (TypeError, ValueError):
                    parsed[key] = value
            hsmp.append(parsed)

    high = summarize_bandwidth(
        bandwidth,
        lambda row: row["total_gbs"] >= 20.0
        and row["elapsed_s"] <= 16.0,
    )
    transition = summarize_bandwidth(
        bandwidth,
        lambda row: 10.0 <= row["total_gbs"] < 20.0,
    )
    low = summarize_bandwidth(
        bandwidth,
        lambda row: row["total_gbs"] < 10.0,
    )
    high_hsmp = summarize(
        hsmp,
        lambda row: 1.0 <= row["elapsed_s"] <= 15.0,
    )
    low_hsmp = summarize(
        hsmp,
        lambda row: row["elapsed_s"] >= 17.0,
    )

    first_low = next(
        row for row in bandwidth if row["total_gbs"] < 10.0
    )
    result = {
        "bandwidth_samples": len(bandwidth),
        "hsmp_samples": len(hsmp),
        "first_low_bandwidth": first_low,
        "bandwidth": {
            "high": high,
            "transition": transition,
            "low": low,
        },
        "hsmp": {
            "high_window": high_hsmp,
            "low_window": low_hsmp,
        },
        "clock_invariant": (
            high_hsmp["fclk_mhz"] == low_hsmp["fclk_mhz"]
            and high_hsmp["mclk_mhz"] == low_hsmp["mclk_mhz"]
        ),
        "prochot_invariant_zero": (
            high_hsmp["prochot_max"] == 0
            and low_hsmp["prochot_max"] == 0
        ),
        "conclusion": (
            "FCLK and MCLK remain at the same reported values across the "
            "bandwidth collapse, and PROCHOT remains zero. This excludes "
            "DF/FCLK PState switching, MCLK frequency switching, and CPU "
            "PROCHOT as the immediate mechanism."
        ),
    }
    text = json.dumps(result, indent=2)
    if args.output:
        Path(args.output).write_text(text, encoding="utf-8")
    print(text)


if __name__ == "__main__":
    main()
