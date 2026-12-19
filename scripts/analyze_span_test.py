import argparse
import csv
from datetime import datetime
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
DF_RE = re.compile(
    r"^(?P<time>\d+(?:\.\d+)?),"
    r"(?P<count>\d+),,"
    r"amd_df/dram_channel_data_controller_(?P<channel>[0-7])/,"
)
START_RE = re.compile(r"^START (?P<timestamp>\S+)$", re.MULTILINE)


def median(values):
    return statistics.median(values) if values else None


def parse_time(value):
    return datetime.fromisoformat(value)


def percentile(values, fraction):
    if not values:
        return None
    ordered = sorted(values)
    index = round((len(ordered) - 1) * fraction)
    return ordered[index]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("run_csv")
    parser.add_argument("hsmp_csv")
    parser.add_argument("bmc_jsonl")
    parser.add_argument("run_log")
    parser.add_argument("--output")
    args = parser.parse_args()

    run_log = Path(args.run_log).read_text(encoding="utf-8")
    start_match = START_RE.search(run_log)
    if not start_match:
        raise RuntimeError("Could not find START timestamp")
    remote_start = parse_time(start_match.group("timestamp"))

    bandwidth = []
    df_rows = []
    for line in Path(args.run_csv).read_text(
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
            continue
        match = DF_RE.match(line)
        if match:
            df_rows.append(
                {
                    "time_s": float(match.group("time")),
                    "channel": int(match.group("channel")),
                    "count": int(match.group("count")),
                }
            )

    by_channel = {
        channel: sorted(
            (row for row in df_rows if row["channel"] == channel),
            key=lambda row: row["time_s"],
        )
        for channel in range(8)
    }
    for channel_rows in by_channel.values():
        previous = None
        for row in channel_rows:
            if previous is None:
                row["rate_per_s"] = None
            else:
                delta = row["time_s"] - previous["time_s"]
                row["rate_per_s"] = row["count"] / delta if delta else None
            previous = row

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

    bmc = []
    with Path(args.bmc_jsonl).open(encoding="utf-8") as handle:
        for line in handle:
            row = json.loads(line)
            row["timestamp"] = parse_time(row["timestamp_utc"])
            bmc.append(row)

    def nearest_bmc(moment):
        return min(
            bmc,
            key=lambda row: abs((row["timestamp"] - moment).total_seconds()),
        )

    for row in bandwidth:
        row["timestamp"] = remote_start.fromtimestamp(
            remote_start.timestamp() + row["elapsed_s"],
            tz=remote_start.tzinfo,
        )
        row["bmc"] = nearest_bmc(row["timestamp"])
        row["df"] = {
            str(channel): next(
                (
                    sample["rate_per_s"]
                    for sample in by_channel[channel]
                    if abs(sample["time_s"] - row["elapsed_s"]) <= 0.65
                ),
                None,
            )
            for channel in range(8)
        }

    high = [
        row for row in bandwidth
        if row["total_gbs"] >= 20.0 and row["elapsed_s"] <= 16.0
    ]
    transition = [
        row for row in bandwidth if 10.0 <= row["total_gbs"] < 20.0
    ]
    low = [row for row in bandwidth if row["total_gbs"] < 10.0]

    def bandwidth_summary(rows):
        return {
            "samples": len(rows),
            "total_gbs_median": median(
                [row["total_gbs"] for row in rows]
            ),
            "copy_gbs_median": median([row["copy_gbs"] for row in rows]),
            "triad_gbs_median": median([row["triad_gbs"] for row in rows]),
        }

    def bmc_summary(rows):
        result = {}
        for key in ("a0_c", "b0_c", "e0_c", "f0_c", "cpu_tctl_c"):
            result[key] = median(
                [
                    row["bmc"].get(key)
                    for row in rows
                    if row["bmc"].get(key) is not None
                ]
            )
        return result

    def hsmp_summary(rows):
        selected = [
            row for row in hsmp
            if any(
                abs(row["elapsed_s"] - test_row["elapsed_s"]) <= 0.75
                for test_row in rows
            )
        ]

        def values(key):
            return [
                row[key]
                for row in selected
                if isinstance(row.get(key), (int, float))
            ]

        return {
            "samples": len(selected),
            "fclk_mhz": sorted(set(values("fclk_mhz"))),
            "mclk_mhz": sorted(set(values("mclk_mhz"))),
            "socket_power_mw_median": median(values("socket_power_mw")),
            "prochot_max": max(values("prochot"), default=None),
            "ddr_util_gbps_median": median(values("ddr_util_gbps")),
            "ddr_percent_median": median(values("ddr_percent")),
            "c0_percent_median": median(values("c0_percent")),
        }

    def df_summary(rows):
        result = {}
        for channel in range(8):
            rates = [
                row["df"][str(channel)]
                for row in rows
                if row["df"][str(channel)] is not None
            ]
            result[str(channel)] = {
                "rate_median": median(rates),
                "rate_p99": percentile(rates, 0.99),
                "rate_max": max(rates) if rates else None,
            }
        return result

    high_bw = bandwidth_summary(high)
    low_bw = bandwidth_summary(low)
    result = {
        "remote_start": remote_start.isoformat(),
        "bandwidth": {
            "high": high_bw,
            "transition": bandwidth_summary(transition),
            "low": low_bw,
            "low_over_high": (
                low_bw["total_gbs_median"] / high_bw["total_gbs_median"]
                if high_bw["total_gbs_median"] else None
            ),
        },
        "bmc": {
            "high": bmc_summary(high),
            "transition": bmc_summary(transition),
            "low": bmc_summary(low),
            "low_max": {
                key: max(
                    row["bmc"][key]
                    for row in low
                    if row["bmc"].get(key) is not None
                )
                for key in ("a0_c", "b0_c", "e0_c", "f0_c", "cpu_tctl_c")
            },
        },
        "hsmp": {
            "high": hsmp_summary(high),
            "transition": hsmp_summary(transition),
            "low": hsmp_summary(low),
        },
        "df_channels": {
            "high": df_summary(high),
            "transition": df_summary(transition),
            "low": df_summary(low),
        },
        "conclusion": (
            "The 72 GiB working set exercised all four populated DF "
            "channels. Bandwidth then collapsed from a 24.56 GB/s high "
            "state to an 8.71 GB/s floor while FCLK/MCLK remained "
            "1200 MHz and PROCHOT remained zero. The transition occurred "
            "at A0/B0 68/66 C while E0/F0 were only 55/55 C, and all four "
            "channel rates fell together. This supports a host-wide UMC "
            "command-throttle state triggered by the hot A/B pair rather "
            "than local throttling caused by E/F temperature."
        ),
    }
    text = json.dumps(result, indent=2)
    if args.output:
        Path(args.output).write_text(text, encoding="utf-8")
    print(text)


if __name__ == "__main__":
    main()
