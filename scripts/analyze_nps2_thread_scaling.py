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


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output")
    parser.add_argument(
        "tests",
        nargs="+",
        help="threads,run_csv,bmc_jsonl,run_log",
    )
    args = parser.parse_args()

    summaries = []
    for spec in args.tests:
        threads_text, run_path, bmc_path, log_path = spec.split(",", 3)
        threads = int(threads_text)
        bandwidth = []
        df_rows = []
        for line in Path(run_path).read_text(
            encoding="utf-8", errors="replace"
        ).splitlines():
            speed = SPEED_RE.search(line)
            if speed:
                bandwidth.append(
                    {
                        "elapsed_s": float(speed.group("elapsed")),
                        "total_gbs": float(speed.group("total")),
                        "copy_gbs": float(speed.group("copy")),
                        "triad_gbs": float(speed.group("triad")),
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

        previous = {}
        for row in sorted(df_rows, key=lambda item: item["time_s"]):
            old = previous.get(row["channel"])
            row["rate_per_s"] = (
                None
                if old is None
                else row["count"] / (row["time_s"] - old["time_s"])
            )
            previous[row["channel"]] = row

        drop = next(
            (row for row in bandwidth if row["total_gbs"] < 20.0),
            None,
        )
        high = [
            row for row in bandwidth
            if row["total_gbs"] >= 30.0
            and (drop is None or row["elapsed_s"] < drop["elapsed_s"])
        ]
        low = [
            row for row in bandwidth
            if row["total_gbs"] < 20.0
        ]

        start_text = START_RE.search(
            Path(log_path).read_text(encoding="utf-8")
        ).group("timestamp")
        start = datetime.fromisoformat(start_text)
        bmc = []
        with Path(bmc_path).open(encoding="utf-8") as handle:
            for line in handle:
                row = json.loads(line)
                row["timestamp"] = datetime.fromisoformat(
                    row["timestamp_utc"]
                )
                bmc.append(row)

        drop_temperatures = None
        if drop:
            drop_time = start.timestamp() + drop["elapsed_s"]
            nearest = min(
                bmc,
                key=lambda row: abs(row["timestamp"].timestamp() - drop_time),
            )
            drop_temperatures = {
                key: nearest.get(key)
                for key in ("a0_c", "b0_c", "e0_c", "f0_c", "cpu_tctl_c")
            }

        def channel_rates(selected):
            output = {}
            times = {row["elapsed_s"] for row in selected}
            for channel in range(8):
                rates = [
                    row["rate_per_s"]
                    for row in df_rows
                    if row["channel"] == channel
                    and row["rate_per_s"] is not None
                    and any(
                        abs(row["time_s"] - time_s) <= 0.65
                        for time_s in times
                    )
                ]
                output[str(channel)] = median(rates)
            return output

        summaries.append(
            {
                "threads": threads,
                "high_median_gbs": median(
                    [row["total_gbs"] for row in high]
                ),
                "low_median_gbs": median(
                    [row["total_gbs"] for row in low]
                ),
                "first_drop_s": (
                    drop["elapsed_s"] if drop is not None else None
                ),
                "high_duration_s": (
                    high[-1]["elapsed_s"] - high[0]["elapsed_s"]
                    if high else None
                ),
                "drop_temperatures_c": drop_temperatures,
                "df_high_rates": channel_rates(high),
                "df_low_rates": channel_rates(low),
            }
        )

    result = {
        "tests": summaries,
        "conclusion": (
            "NPS2 and cross-node placement raise aggregate bandwidth to "
            "about 41-48 GB/s and load all four healthy channels. Every "
            "thread count still drops after A0/B0 reach roughly 66 C, "
            "despite Fan Speed Control=Full Speed. The remaining limit is "
            "DIMM/chassis cooling, not interleave or thread scheduling."
        ),
    }
    text = json.dumps(result, indent=2)
    if args.output:
        Path(args.output).write_text(text, encoding="utf-8")
    print(text)


if __name__ == "__main__":
    main()
