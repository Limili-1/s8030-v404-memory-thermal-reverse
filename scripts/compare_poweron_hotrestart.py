import bisect
import csv
import json
import math
from pathlib import Path
import statistics

import matplotlib.pyplot as plt


WORKDIR = Path(r"G:\7R13UbuntuSSH")
COLD = {
    "name": "Cold power-on",
    "events": WORKDIR / "poweron_ram_events.csv",
    "bmc": WORKDIR / "poweron_ram_sensor_1s.csv",
    "ubuntu": WORKDIR / "poweron_ram_ubuntu_sensors_1s.jsonl",
    "bandwidth": WORKDIR / "poweron_ram_bandwidth.csv",
    "metadata": WORKDIR / "poweron_ram_metadata.json",
}
HOT = {
    "name": "Hot restart",
    "events": WORKDIR / "hotrestart_ram_events.csv",
    "bmc": WORKDIR / "hotrestart_ram_sensor_1s.csv",
    "ubuntu": WORKDIR / "hotrestart_ram_ubuntu_sensors_1s.jsonl",
    "bandwidth": WORKDIR / "hotrestart_ram_bandwidth.csv",
    "metadata": WORKDIR / "hotrestart_ram_metadata.json",
}
OUT_CSV = WORKDIR / "poweron_vs_hotrestart_synced_1s.csv"
OUT_KEYPOINTS = WORKDIR / "poweron_vs_hotrestart_keypoints.csv"
OUT_SUMMARY = WORKDIR / "poweron_vs_hotrestart_summary.json"
OUT_PLOT = WORKDIR / "poweron_vs_hotrestart_curves.png"


def numeric(value):
    if value in (None, ""):
        return None
    try:
        return float(value)
    except (TypeError, ValueError):
        return None


def event_times(path):
    with path.open(newline="", encoding="utf-8") as handle:
        return {
            row["event"]: float(row["elapsed_s"])
            for row in csv.DictReader(handle)
        }


def load_bmc(path, test_start):
    with path.open(newline="", encoding="utf-8") as handle:
        rows = list(csv.DictReader(handle))
    series = {}
    for name in (
        "P0_UMC0_CH_A0",
        "P0_UMC1_CH_B0",
        "P0_UMC6_CH_E0",
        "P0_UMC7_CH_F0",
        "CPU_Tctl_Value",
        "MB_Air_Inlet",
    ):
        points = []
        for row in rows:
            value = numeric(row.get(name))
            if value is not None:
                points.append((float(row["elapsed_s"]) - test_start, value))
        series[name] = points
    return series


def load_ubuntu(path, test_start):
    records = []
    with path.open(encoding="utf-8") as handle:
        for line in handle:
            if not line.strip():
                continue
            document = json.loads(line)
            records.append(
                {
                    "elapsed_s": float(document["elapsed_s"]) - test_start,
                    "sensors": document["sensors"],
                }
            )
    series = {}
    for name in (
        "k10temp.Tctl",
        "k10temp.Tccd1",
        "k10temp.Tccd2",
        "cpu_freq_mhz.avg",
    ):
        series[name] = [
            (record["elapsed_s"], float(record["sensors"][name]))
            for record in records
            if name in record["sensors"]
        ]
    return series


def load_bandwidth(path):
    with path.open(newline="", encoding="utf-8") as handle:
        return [
            (float(row["elapsed_s"]), float(row["total_gbs"]))
            for row in csv.DictReader(handle)
        ]


def interpolate(points, x, max_gap=4.0):
    if not points:
        return None
    times = [point[0] for point in points]
    right = bisect.bisect_left(times, x)
    if right == 0:
        return points[0][1] if abs(times[0] - x) <= max_gap else None
    if right >= len(points):
        return points[-1][1] if abs(times[-1] - x) <= max_gap else None
    left = right - 1
    x0, y0 = points[left]
    x1, y1 = points[right]
    if x1 - x0 > max_gap:
        nearest = min(points[left], points[right], key=lambda p: abs(p[0] - x))
        return nearest[1] if abs(nearest[0] - x) <= 2.0 else None
    if x1 == x0:
        return y0
    fraction = (x - x0) / (x1 - x0)
    return y0 + fraction * (y1 - y0)


def detect_drop(points, threshold=10.0):
    seen_high = False
    for elapsed, value in points:
        if value >= 20.0:
            seen_high = True
        if seen_high and value < threshold:
            return elapsed, value
    return None, None


def segment_median(points, start, end):
    values = [value for elapsed, value in points if start <= elapsed <= end]
    return statistics.median(values) if values else None


def series_at(data, start, end, keys):
    points = {}
    for key in keys:
        points[key] = [interpolate(data[key], second) for second in range(start, end + 1)]
    return points


cold_events = event_times(COLD["events"])
hot_events = event_times(HOT["events"])
cold_test_start = cold_events["benchmark_started"]
hot_test_start = hot_events["benchmark_started"]

cold_bmc = load_bmc(COLD["bmc"], cold_test_start)
hot_bmc = load_bmc(HOT["bmc"], hot_test_start)
cold_ubuntu = load_ubuntu(COLD["ubuntu"], cold_test_start)
hot_ubuntu = load_ubuntu(HOT["ubuntu"], hot_test_start)
cold_bandwidth = load_bandwidth(COLD["bandwidth"])
hot_bandwidth = load_bandwidth(HOT["bandwidth"])

cold_drop, cold_drop_value = detect_drop(cold_bandwidth)
hot_drop, hot_drop_value = detect_drop(hot_bandwidth)
cold_drop_onset, cold_drop_onset_value = detect_drop(
    cold_bandwidth, threshold=20.0
)
hot_drop_onset, hot_drop_onset_value = detect_drop(
    hot_bandwidth, threshold=20.0
)

bmc_keys = [
    "P0_UMC0_CH_A0",
    "P0_UMC1_CH_B0",
    "P0_UMC6_CH_E0",
    "P0_UMC7_CH_F0",
    "CPU_Tctl_Value",
    "MB_Air_Inlet",
]
ubuntu_keys = [
    "k10temp.Tctl",
    "k10temp.Tccd1",
    "k10temp.Tccd2",
    "cpu_freq_mhz.avg",
]

grid_end = 100
cold_bmc_grid = series_at(cold_bmc, 0, grid_end, bmc_keys)
hot_bmc_grid = series_at(hot_bmc, 0, grid_end, bmc_keys)
cold_ubuntu_grid = series_at(cold_ubuntu, 0, grid_end, ubuntu_keys)
hot_ubuntu_grid = series_at(hot_ubuntu, 0, grid_end, ubuntu_keys)

synced_rows = []
with OUT_CSV.open("w", newline="", encoding="utf-8") as handle:
    columns = ["elapsed_s"]
    for phase in ("cold", "hot"):
        columns.extend(
            [
                f"{phase}_total_gbs",
                f"{phase}_A0_C",
                f"{phase}_B0_C",
                f"{phase}_E0_C",
                f"{phase}_F0_C",
                f"{phase}_bmc_tctl_C",
                f"{phase}_ubuntu_tctl_C",
                f"{phase}_tccd1_C",
                f"{phase}_tccd2_C",
                f"{phase}_cpu_freq_avg_mhz",
            ]
        )
    columns.extend(
        [
            "delta_total_gbs_hot_minus_cold",
            "delta_A0_C_hot_minus_cold",
            "delta_ubuntu_tctl_C_hot_minus_cold",
            "delta_tccd1_C_hot_minus_cold",
        ]
    )
    writer = csv.DictWriter(handle, fieldnames=columns)
    writer.writeheader()
    for second in range(grid_end + 1):
        cold_row = {
            "cold_total_gbs": interpolate(cold_bandwidth, second, max_gap=12.1),
            "cold_A0_C": cold_bmc_grid["P0_UMC0_CH_A0"][second],
            "cold_B0_C": cold_bmc_grid["P0_UMC1_CH_B0"][second],
            "cold_E0_C": cold_bmc_grid["P0_UMC6_CH_E0"][second],
            "cold_F0_C": cold_bmc_grid["P0_UMC7_CH_F0"][second],
            "cold_bmc_tctl_C": cold_bmc_grid["CPU_Tctl_Value"][second],
            "cold_ubuntu_tctl_C": cold_ubuntu_grid["k10temp.Tctl"][second],
            "cold_tccd1_C": cold_ubuntu_grid["k10temp.Tccd1"][second],
            "cold_tccd2_C": cold_ubuntu_grid["k10temp.Tccd2"][second],
            "cold_cpu_freq_avg_mhz": cold_ubuntu_grid["cpu_freq_mhz.avg"][second],
        }
        hot_row = {
            "hot_total_gbs": interpolate(hot_bandwidth, second, max_gap=12.1),
            "hot_A0_C": hot_bmc_grid["P0_UMC0_CH_A0"][second],
            "hot_B0_C": hot_bmc_grid["P0_UMC1_CH_B0"][second],
            "hot_E0_C": hot_bmc_grid["P0_UMC6_CH_E0"][second],
            "hot_F0_C": hot_bmc_grid["P0_UMC7_CH_F0"][second],
            "hot_bmc_tctl_C": hot_bmc_grid["CPU_Tctl_Value"][second],
            "hot_ubuntu_tctl_C": hot_ubuntu_grid["k10temp.Tctl"][second],
            "hot_tccd1_C": hot_ubuntu_grid["k10temp.Tccd1"][second],
            "hot_tccd2_C": hot_ubuntu_grid["k10temp.Tccd2"][second],
            "hot_cpu_freq_avg_mhz": hot_ubuntu_grid["cpu_freq_mhz.avg"][second],
        }
        deltas = {}
        for delta_name, hot_name, cold_name in (
            ("delta_total_gbs_hot_minus_cold", "hot_total_gbs", "cold_total_gbs"),
            ("delta_A0_C_hot_minus_cold", "hot_A0_C", "cold_A0_C"),
            (
                "delta_ubuntu_tctl_C_hot_minus_cold",
                "hot_ubuntu_tctl_C",
                "cold_ubuntu_tctl_C",
            ),
            ("delta_tccd1_C_hot_minus_cold", "hot_tccd1_C", "cold_tccd1_C"),
        ):
            hot_value = hot_row[hot_name]
            cold_value = cold_row[cold_name]
            deltas[delta_name] = (
                None
                if hot_value is None or cold_value is None
                else hot_value - cold_value
            )
        row = {
            "elapsed_s": second,
            **cold_row,
            **hot_row,
            **deltas,
        }
        writer.writerow(row)
        synced_rows.append(row)

with OUT_KEYPOINTS.open("w", newline="", encoding="utf-8") as handle:
    key_fields = [
        "elapsed_s",
        "cold_total_gbs",
        "hot_total_gbs",
        "delta_total_gbs_hot_minus_cold",
        "cold_A0_C",
        "hot_A0_C",
        "delta_A0_C_hot_minus_cold",
        "cold_tccd1_C",
        "hot_tccd1_C",
        "delta_tccd1_C_hot_minus_cold",
        "cold_cpu_freq_avg_mhz",
        "hot_cpu_freq_avg_mhz",
    ]
    writer = csv.DictWriter(handle, fieldnames=key_fields)
    writer.writeheader()
    for second in (0, 10, 20, 31, 40, 60, 80, 100):
        row = synced_rows[second]
        writer.writerow({field: row.get(field) for field in key_fields})

summary = {
    "time_alignment": "t=0 at each RAM benchmark start",
    "cold": {
        "benchmark_start_global_s": cold_test_start,
        "first_drop_below_10_gbs_s": cold_drop,
        "first_drop_value_gbs": cold_drop_value,
        "first_drop_below_20_gbs_s": cold_drop_onset,
        "first_drop_below_20_value_gbs": cold_drop_onset_value,
        "bandwidth_0_40s_median_gbs": segment_median(cold_bandwidth, 0, 40),
        "bandwidth_60_100s_median_gbs": segment_median(cold_bandwidth, 60, 100),
    },
    "hot": {
        "benchmark_start_global_s": hot_test_start,
        "first_drop_below_10_gbs_s": hot_drop,
        "first_drop_value_gbs": hot_drop_value,
        "first_drop_below_20_gbs_s": hot_drop_onset,
        "first_drop_below_20_value_gbs": hot_drop_onset_value,
        "bandwidth_0_30s_median_gbs": segment_median(hot_bandwidth, 0, 30),
        "bandwidth_40_100s_median_gbs": segment_median(hot_bandwidth, 40, 100),
    },
    "delta": {
        "hot_drop_earlier_by_s": (
            None if cold_drop is None or hot_drop is None else cold_drop - hot_drop
        ),
        "hot_drop_onset_earlier_by_s": (
            None
            if cold_drop_onset is None or hot_drop_onset is None
            else cold_drop_onset - hot_drop_onset
        ),
        "initial_bandwidth_hot_minus_cold_gbs": (
            hot_bandwidth[0][1] - cold_bandwidth[0][1]
        ),
        "post_drop_bandwidth_hot_minus_cold_gbs": (
            (segment_median(hot_bandwidth, 40, 100) or 0)
            - (segment_median(cold_bandwidth, 60, 100) or 0)
        ),
    },
}

for phase_name, bmc_series, ubuntu_series in (
    ("cold", cold_bmc, cold_ubuntu),
    ("hot", hot_bmc, hot_ubuntu),
):
    summary[phase_name]["drop_temperatures"] = {
        "A0_C": interpolate(
            bmc_series["P0_UMC0_CH_A0"],
            summary[phase_name]["first_drop_below_10_gbs_s"] or 0,
        ),
        "B0_C": interpolate(
            bmc_series["P0_UMC1_CH_B0"],
            summary[phase_name]["first_drop_below_10_gbs_s"] or 0,
        ),
        "Tctl_C": interpolate(
            ubuntu_series["k10temp.Tctl"],
            summary[phase_name]["first_drop_below_10_gbs_s"] or 0,
        ),
        "Tccd1_C": interpolate(
            ubuntu_series["k10temp.Tccd1"],
            summary[phase_name]["first_drop_below_10_gbs_s"] or 0,
        ),
    }

OUT_SUMMARY.write_text(
    json.dumps(summary, indent=2, ensure_ascii=False),
    encoding="utf-8",
)

figure, axes = plt.subplots(2, 2, figsize=(16, 10), sharex=True)

def clipped(points, end=100):
    return [(elapsed, value) for elapsed, value in points if 0 <= elapsed <= end]

cold_bandwidth_clipped = clipped(cold_bandwidth)
hot_bandwidth_clipped = clipped(hot_bandwidth)

axes[0, 0].plot(
    [point[0] for point in cold_bandwidth_clipped],
    [point[1] for point in cold_bandwidth_clipped],
    marker="o",
    label="Cold power-on",
)
axes[0, 0].plot(
    [point[0] for point in hot_bandwidth_clipped],
    [point[1] for point in hot_bandwidth_clipped],
    marker="o",
    label="Hot restart",
)
axes[0, 0].axvline(cold_drop, color="tab:blue", linestyle=":", alpha=0.7)
axes[0, 0].axvline(hot_drop, color="tab:orange", linestyle=":", alpha=0.7)
axes[0, 0].annotate(
    f"Cold {cold_drop:.1f}s",
    (cold_drop, cold_drop_value),
    xytext=(8, 24),
    textcoords="offset points",
    color="tab:blue",
)
axes[0, 0].annotate(
    f"Hot {hot_drop:.1f}s",
    (hot_drop, hot_drop_value),
    xytext=(-58, 24),
    textcoords="offset points",
    color="tab:orange",
)
axes[0, 0].set_title("RAM bandwidth, aligned to load start")
axes[0, 0].set_ylabel("GB/s")
axes[0, 0].legend()
axes[0, 0].grid(True, alpha=0.25)

for index, label, color in (
    ("P0_UMC0_CH_A0", "A0", "red"),
    ("P0_UMC1_CH_B0", "B0", "darkorange"),
):
    axes[0, 1].plot(
        [point[0] for point in clipped(cold_bmc[index])],
        [point[1] for point in clipped(cold_bmc[index])],
        color=color,
        linestyle="-",
        label=f"Cold {label}",
    )
    axes[0, 1].plot(
        [point[0] for point in clipped(hot_bmc[index])],
        [point[1] for point in clipped(hot_bmc[index])],
        color=color,
        linestyle="--",
        label=f"Hot {label}",
    )
axes[0, 1].set_title("BMC DIMM temperatures")
axes[0, 1].set_ylabel("C")
axes[0, 1].legend(ncol=2)
axes[0, 1].grid(True, alpha=0.25)

for index, label, color in (
    ("k10temp.Tctl", "Tctl", "black"),
    ("k10temp.Tccd1", "Tccd1", "tab:purple"),
):
    axes[1, 0].plot(
        [point[0] for point in clipped(cold_ubuntu[index])],
        [point[1] for point in clipped(cold_ubuntu[index])],
        color=color,
        linestyle="-",
        label=f"Cold {label}",
    )
    axes[1, 0].plot(
        [point[0] for point in clipped(hot_ubuntu[index])],
        [point[1] for point in clipped(hot_ubuntu[index])],
        color=color,
        linestyle="--",
        label=f"Hot {label}",
    )
axes[1, 0].set_title("Ubuntu CPU/CCD temperatures")
axes[1, 0].set_xlabel("Seconds from RAM load start")
axes[1, 0].set_ylabel("C")
axes[1, 0].legend(ncol=2)
axes[1, 0].grid(True, alpha=0.25)

axes[1, 1].plot(
    range(grid_end + 1),
    [
        (
            hot_bmc_grid["P0_UMC0_CH_A0"][second]
            - cold_bmc_grid["P0_UMC0_CH_A0"][second]
            if hot_bmc_grid["P0_UMC0_CH_A0"][second] is not None
            and cold_bmc_grid["P0_UMC0_CH_A0"][second] is not None
            else None
        )
        for second in range(grid_end + 1)
    ],
    label="Hot - Cold A0",
)
axes[1, 1].plot(
    range(grid_end + 1),
    [
        (
            hot_ubuntu_grid["k10temp.Tccd1"][second]
            - cold_ubuntu_grid["k10temp.Tccd1"][second]
            if hot_ubuntu_grid["k10temp.Tccd1"][second] is not None
            and cold_ubuntu_grid["k10temp.Tccd1"][second] is not None
            else None
        )
        for second in range(grid_end + 1)
    ],
    label="Hot - Cold Tccd1",
)
axes[1, 1].axhline(0, color="gray", linewidth=1)
axes[1, 1].set_title("Temperature difference (Hot - Cold)")
axes[1, 1].set_xlabel("Seconds from RAM load start")
axes[1, 1].set_ylabel("Delta C")
axes[1, 1].legend()
axes[1, 1].grid(True, alpha=0.25)

for axis in axes.flat:
    axis.set_xlim(0, 100)

figure.suptitle("S8030 cold power-on vs hot restart, synchronized at RAM load start")
figure.tight_layout()
figure.savefig(OUT_PLOT, dpi=160)
plt.close(figure)

print(OUT_CSV)
print(OUT_KEYPOINTS)
print(OUT_SUMMARY)
print(OUT_PLOT)
print(json.dumps(summary, indent=2))
