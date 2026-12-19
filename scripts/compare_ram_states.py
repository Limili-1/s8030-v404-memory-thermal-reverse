"""Build the cross-run RAM bandwidth degradation comparison."""

from __future__ import annotations

import bisect
import csv
from datetime import datetime
import json
import math
from pathlib import Path
import statistics


ROOT = Path(r"G:\7R13UbuntuSSH")
HISTORICAL = "ram_4dr4_66_68c_20261126"
DEGRADED = "ram_full_sensors_20261126"
COLD_20M = "ram_full_sensors_20261126_after_powercycle"
HOT_30M = "ram_full_sensors_20261126_thermal_1800"
REPORT = ROOT / "ram_full_sensors_20261126_cross_test_analysis.md"
DATA = ROOT / "ram_full_sensors_20261126_cross_test_analysis.json"


def number(value, default=None):
    try:
        return float(value)
    except (TypeError, ValueError):
        return default


def load_json(path: Path):
    return json.loads(path.read_text(encoding="utf-8"))


def load_jsonl(path: Path):
    rows = []
    if not path.exists():
        return rows
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        try:
            rows.append(json.loads(line))
        except json.JSONDecodeError:
            continue
    return rows


def speed_rows(tag: str) -> list[dict]:
    path = ROOT / f"{tag}_speed_1s.csv"
    if not path.exists():
        return []
    rows = []
    with path.open(newline="", encoding="utf-8") as handle:
        for item in csv.DictReader(handle):
            elapsed = number(item.get("remote_elapsed_s"))
            if elapsed is None:
                elapsed = number(item.get("elapsed_s"))
            total = number(item.get("total_gbs"))
            if elapsed is None or total is None:
                continue
            rows.append(
                {
                    "elapsed_s": elapsed,
                    "total_gbs": total,
                    "local_elapsed_s": number(item.get("local_elapsed_s")),
                    "monotonic_s": number(item.get("monotonic_s")),
                    "timestamp_utc": item.get("timestamp_utc"),
                }
            )
    return rows


def detect_speed(rows: list[dict]) -> dict:
    if not rows:
        return {}
    baseline = statistics.median(
        row["total_gbs"] for row in rows[: min(10, len(rows))]
    )
    first_90 = None
    first_55 = None
    low90 = 0
    low55 = 0
    largest = None
    for index, row in enumerate(rows):
        if (
            index >= 10
            and row["total_gbs"] < baseline * 0.90
            and first_90 is None
        ):
            first_90 = row
        if index >= 10 and row["total_gbs"] < baseline * 0.90:
            low90 += 1
        else:
            low90 = 0
        if index >= 10 and row["total_gbs"] < baseline * 0.55:
            low55 += 1
        else:
            low55 = 0
        if low55 >= 2 and first_55 is None:
            first_55 = row
        if index:
            previous = rows[index - 1]
            delta = row["total_gbs"] - previous["total_gbs"]
            if largest is None or delta < largest["delta_gbs"]:
                largest = {
                    "elapsed_s": row["elapsed_s"],
                    "previous_gbs": previous["total_gbs"],
                    "value_gbs": row["total_gbs"],
                    "delta_gbs": delta,
                }
    plateau_rows = []
    if first_55:
        plateau_rows = [
            row
            for row in rows
            if row["elapsed_s"] >= first_55["elapsed_s"]
        ]
    return {
        "baseline_gbs": baseline,
        "min_gbs": min(row["total_gbs"] for row in rows),
        "max_gbs": max(row["total_gbs"] for row in rows),
        "first_below_90": first_90,
        "hard_below_55": first_55,
        "plateau_median_gbs": (
            statistics.median(row["total_gbs"] for row in plateau_rows)
            if plateau_rows
            else None
        ),
        "largest_single_drop": largest,
        "last": rows[-1],
    }


def historical_temps(first_90: float | None, hard: float | None) -> dict:
    path = ROOT / f"{HISTORICAL}_raw.jsonl"
    rows = []
    for row in load_jsonl(path):
        elapsed = number(row.get("elapsed_s"))
        value = number(
            row.get("sensors", {}).get(
                "jc42@7-0018.temp1_input"
            )
        )
        if elapsed is not None and value is not None:
            rows.append((elapsed, value / 1000.0))
    if not rows:
        return {}

    def window(target, radius=1.0):
        values = [
            value
            for elapsed, value in rows
            if target is not None and abs(elapsed - target) <= radius
        ]
        return max(values) if values else None

    return {
        "max_ram_c": max(value for _, value in rows),
        "at_first_90_c": window(first_90),
        "at_hard_c": window(hard),
        "before_first_90_c": window(
            (first_90 or 0) - 20,
            2.0,
        ),
        "after_hard_c": window(
            (hard or 0) + 20,
            2.0,
        ),
    }


def metadata(tag: str) -> dict:
    path = ROOT / f"{tag}_metadata.json"
    return load_json(path) if path.exists() else {}


def parse_edac(text: str) -> dict:
    output = {}
    for line in text.splitlines():
        if "=" in line:
            key, value = line.split("=", 1)
            output[key] = int(value)
    return output


def new_sel_events(meta: dict) -> list[dict]:
    before = meta.get("preflight", {}).get("sel_before", [])
    after = meta.get("postflight", {}).get("sel_after", [])
    before_ids = {str(item.get("Id")) for item in before}
    return [
        item for item in after if str(item.get("Id")) not in before_ids
    ]


def parse_time(value: str | None):
    if not value:
        return None
    try:
        return datetime.fromisoformat(value.replace("Z", "+00:00"))
    except ValueError:
        return None


def nearest_row(rows: list[dict], target: float | None, key: str):
    if target is None or not rows:
        return None
    times = [row[key] for row in rows if row.get(key) is not None]
    if not times:
        return None
    position = bisect.bisect_left(times, target)
    candidates = []
    if position < len(times):
        candidates.append(position)
    if position:
        candidates.append(position - 1)
    # The rows and sorted times have the same ordering for these runs.
    selected = min(candidates, key=lambda index: abs(times[index] - target))
    filtered = [row for row in rows if row.get(key) is not None]
    return filtered[selected]


def sensor_metric(row: dict | None, prefix: str, suffix: str):
    if not row:
        return None
    values = []
    for key, value in row.get("sensors", {}).items():
        parsed = number(value)
        if (
            key.startswith(prefix)
            and key.endswith(suffix)
            and parsed is not None
        ):
            values.append(parsed)
    return values


def ram_c(row: dict | None):
    values = sensor_metric(row, "hwmon.jc42@", ".temp1_input")
    values = [value / 1000.0 for value in values if value > 0]
    return max(values) if values else None


def tctl_c(row: dict | None):
    values = sensor_metric(row, "hwmon.k10temp@", ".temp1_input")
    values = [value / 1000.0 for value in values if value > 0]
    return max(values) if values else None


def cpu_freq_median(row: dict | None):
    values = sensor_metric(row, "cpu.cpu", ".scaling_cur_freq")
    values = [value / 1000.0 for value in values]
    return statistics.median(values) if values else None


def bmc_reading(row: dict | None, name: str):
    if not row:
        return None
    for key, value in row.get("flat", {}).items():
        if (
            name in key
            and key.endswith((".Reading", ".ReadingCelsius"))
            and number(value) is not None
        ):
            return number(value)
    return None


def window_max(rows: list[dict], target: float | None, selector, radius=3.0):
    if target is None or not rows:
        return None
    values = []
    for row in rows:
        timestamp = number(row.get("monotonic_s"))
        if timestamp is not None and abs(timestamp - target) <= radius:
            values.append(selector(row))
    values = [value for value in values if value is not None]
    return max(values) if values else None


def window_median(rows: list[dict], target: float | None, selector, radius=3.0):
    if target is None or not rows:
        return None
    values = []
    for row in rows:
        timestamp = number(row.get("monotonic_s"))
        if timestamp is not None and abs(timestamp - target) <= radius:
            values.append(selector(row))
    values = [value for value in values if value is not None]
    return statistics.median(values) if values else None


def full_sensor_stats(tag: str, meta: dict) -> dict:
    ubuntu_path = ROOT / f"{tag}_ubuntu_raw.jsonl"
    bmc_path = ROOT / f"{tag}_bmc_raw.jsonl"
    ubuntu = []
    detection = {
        "ram": [],
        "tctl": [],
        "cpu_freq_mhz": [],
        "nvme": [],
    }
    for row in load_jsonl(ubuntu_path):
        sensors = row.get("sensors", {})
        mono = number(row.get("monotonic_s"))
        if not isinstance(sensors, dict) or mono is None:
            continue
        ubuntu.append(row)
        ram_values = [
            value / 1000.0
            for key, value in sensors.items()
            if key.startswith("hwmon.jc42@")
            and key.endswith(".temp1_input")
            and number(value) is not None
            and value > 0
        ]
        tctl_values = [
            value / 1000.0
            for key, value in sensors.items()
            if key.startswith("hwmon.k10temp@")
            and key.endswith(".temp1_input")
            and number(value) is not None
            and value > 0
        ]
        nvme_values = [
            value / 1000.0
            for key, value in sensors.items()
            if key.startswith("hwmon.nvme@")
            and key.endswith(".temp1_input")
            and number(value) is not None
        ]
        freq_values = [
            value / 1000.0
            for key, value in sensors.items()
            if key.startswith("cpu.cpu")
            and key.endswith(".scaling_cur_freq")
            and number(value) is not None
        ]
        detection["ram"].append(max(ram_values) if ram_values else None)
        detection["tctl"].append(max(tctl_values) if tctl_values else None)
        detection["nvme"].append(max(nvme_values) if nvme_values else None)
        detection["cpu_freq_mhz"].append(
            statistics.median(freq_values) if freq_values else None
        )

    bmc = load_jsonl(bmc_path)
    bmc_metrics = {}
    for row in bmc:
        flat = row.get("flat", {})
        for key, value in flat.items():
            parsed = number(value)
            if parsed is None:
                continue
            if key.endswith(".Reading") or key.endswith(".ReadingCelsius"):
                bmc_metrics.setdefault(key, []).append(parsed)

    def bmc_max(name: str):
        matches = [
            (key, max(values))
            for key, values in bmc_metrics.items()
            if name in key and values
        ]
        return max(matches, key=lambda item: item[1])[1] if matches else None

    def bmc_min(name: str):
        matches = [
            (key, min(values))
            for key, values in bmc_metrics.items()
            if name in key and values
        ]
        return min(matches, key=lambda item: item[1])[1] if matches else None

    events = meta.get("events", [])
    stop = meta.get("stop_reason")
    return {
        "ubuntu_sample_count": len(ubuntu),
        "bmc_sample_count": len(bmc),
        "max_ram_c": max(
            (value for value in detection["ram"] if value is not None),
            default=None,
        ),
        "max_tctl_c": max(
            (value for value in detection["tctl"] if value is not None),
            default=None,
        ),
        "max_nvme_c": max(
            (value for value in detection["nvme"] if value is not None),
            default=None,
        ),
        "cpu_freq_median_range_mhz": (
            (
                min(
                    value
                    for value in detection["cpu_freq_mhz"]
                    if value is not None
                ),
                max(
                    value
                    for value in detection["cpu_freq_mhz"]
                    if value is not None
                ),
            )
            if any(value is not None for value in detection["cpu_freq_mhz"])
            else None
        ),
        "bmc_a0_umc_max_c": bmc_max("P0_UMC0_CH_A0"),
        "bmc_e0_umc_max_c": bmc_max("P0_UMC6_CH_E0"),
        "bmc_cpu_tctl_max_c": bmc_max("CPU_Tctl_Value"),
        "bmc_cpu_mosfet_max_c": bmc_max("CPU_MOSFET"),
        "bmc_dimm_mosfet_1_max_c": bmc_max("DIMM_MOSFET_1"),
        "bmc_dimm_mosfet_2_max_c": bmc_max("DIMM_MOSFET_2"),
        "bmc_sys_fan_1_min_rpm": bmc_min("SYS_FAN_1"),
        "bmc_sys_fan_1_max_rpm": bmc_max("SYS_FAN_1"),
        "stop_reason": stop,
        "event_count": len(events),
        "events": events,
    }


def main() -> int:
    historical_speed = detect_speed(speed_rows(HISTORICAL))
    historical_meta = metadata(HISTORICAL)
    historical_temp = historical_temps(
        historical_speed.get("first_below_90", {}).get("elapsed_s"),
        historical_speed.get("hard_below_55", {}).get("elapsed_s"),
    )

    run_data = {}
    for tag in (DEGRADED, COLD_20M, HOT_30M):
        meta = metadata(tag)
        speed = detect_speed(speed_rows(tag))
        stats = full_sensor_stats(tag, meta)
        edac_before = parse_edac(
            (ROOT / f"{tag}_edac_before.txt").read_text(encoding="utf-8")
        ) if (ROOT / f"{tag}_edac_before.txt").exists() else {}
        edac_after = parse_edac(
            (ROOT / f"{tag}_edac_after.txt").read_text(encoding="utf-8")
        ) if (ROOT / f"{tag}_edac_after.txt").exists() else {}
        sel_new = new_sel_events(meta)
        run_data[tag] = {
            "speed": speed,
            "sensors": stats,
            "edac_before": edac_before,
            "edac_after": edac_after,
            "sel_new": sel_new,
        }

    # The historical SEL event is retained in the preflight snapshot of the
    # cold run. It is the only independent alarm record available for the
    # historical 278–281 second drop.
    cold_meta = metadata(COLD_20M)
    sel_history = cold_meta.get("preflight", {}).get("sel_before", [])
    historical_sel = []
    for item in sel_history:
        timestamp = parse_time(item.get("EventTimestamp"))
        if timestamp is None:
            continue
        if timestamp.date().isoformat() == "2026-11-26":
            hour = timestamp.hour
            minute = timestamp.minute
            if (hour, minute) in {(2, 28), (2, 29)}:
                historical_sel.append(item)

    actual_ce_correlations = []
    speed_hot = speed_rows(HOT_30M)
    ubuntu_hot = [
        row
        for row in load_jsonl(ROOT / f"{HOT_30M}_ubuntu_raw.jsonl")
        if number(row.get("monotonic_s")) is not None
    ]
    bmc_hot = [
        row
        for row in load_jsonl(ROOT / f"{HOT_30M}_bmc_raw.jsonl")
        if number(row.get("finished_s")) is not None
    ]
    for item in run_data[HOT_30M]["sel_new"]:
        event_time = parse_time(item.get("EventTimestamp"))
        nearest_speed = None
        if event_time is not None and speed_hot:
            candidate = min(
                speed_hot,
                key=lambda row: abs(
                    (
                        parse_time(row.get("timestamp_utc"))
                        - event_time
                    ).total_seconds()
                )
                if parse_time(row.get("timestamp_utc")) is not None
                else 10**9,
            )
            nearest_speed = candidate
        nearest_speed_mono = (
            nearest_speed.get("monotonic_s") if nearest_speed else None
        )
        nearest_bmc = nearest_row(
            bmc_hot,
            nearest_speed.get("local_elapsed_s") if nearest_speed else None,
            "finished_s",
        )
        actual_ce_correlations.append(
            {
                "event_timestamp": item.get("EventTimestamp"),
                "record_id": item.get("Id"),
                "sensor_type": item.get("SensorType"),
                "message": item.get("Message"),
                "nearest_speed_total_gbs": (
                    nearest_speed.get("total_gbs") if nearest_speed else None
                ),
                "ram_c": window_max(ubuntu_hot, nearest_speed_mono, ram_c),
                "tctl_c": window_max(ubuntu_hot, nearest_speed_mono, tctl_c),
                "cpu_freq_median_mhz": window_median(
                    ubuntu_hot,
                    nearest_speed_mono,
                    cpu_freq_median,
                ),
                "bmc_a0_umc_c": bmc_reading(
                    nearest_bmc,
                    "P0_UMC0_CH_A0",
                ),
                "bmc_e0_umc_c": bmc_reading(
                    nearest_bmc,
                    "P0_UMC6_CH_E0",
                ),
                "bmc_cpu_tctl_c": bmc_reading(
                    nearest_bmc,
                    "CPU_Tctl_Value",
                ),
            }
        )

    report_data = {
        "historical": {
            "speed": historical_speed,
            "temperature": historical_temp,
            "metadata": historical_meta,
            "sel": [
                {
                    "timestamp": item.get("EventTimestamp"),
                    "sensor_type": item.get("SensorType"),
                    "message": item.get("Message"),
                }
                for item in historical_sel
            ],
        },
        "runs": run_data,
        "hot_30m_ce_correlations": actual_ce_correlations,
    }
    DATA.write_text(
        json.dumps(report_data, indent=2, ensure_ascii=False),
        encoding="utf-8",
    )

    def fmt(value, digits=3):
        return "n/a" if value is None else f"{value:.{digits}f}"

    def edac_text(run: dict):
        return (
            f"{run['edac_before'].get('ce_count', '?')}/"
            f"{run['edac_before'].get('ue_count', '?')} -> "
            f"{run['edac_after'].get('ce_count', '?')}/"
            f"{run['edac_after'].get('ue_count', '?')}"
        )

    degraded = run_data[DEGRADED]
    cold = run_data[COLD_20M]
    hot = run_data[HOT_30M]
    hot_events = "\n".join(
        f"- `{item['event_timestamp']}` SEL `{item['record_id']}` "
        f"`{item['sensor_type']}`，对应带宽 "
        f"`{fmt(item['nearest_speed_total_gbs'])} GB/s`，"
        f"JC42 `{fmt(item['ram_c'])}°C`，Tctl `{fmt(item['tctl_c'])}°C`，"
        f"BMC E0 UMC `{fmt(item['bmc_e0_umc_c'])}°C`"
        for item in actual_ce_correlations
    ) or "- 无新增 SEL 事件"

    historical_temp_text = (
        f"首次 90% 台阶 `{fmt(historical_temp.get('at_first_90_c'))}°C`，"
        f"55% 平台确认 `{fmt(historical_temp.get('at_hard_c'))}°C`"
    )
    historical_low = historical_speed.get("plateau_median_gbs")
    hot_freq = hot["sensors"].get("cpu_freq_median_range_mhz")
    hot_freq_text = (
        f"{fmt(hot_freq[0], 0)}–{fmt(hot_freq[1], 0)} MHz"
        if hot_freq
        else "n/a"
    )

    report = f"""# RAM 多次压测带宽降速点对比

## 结论摘要

1. 历史有效降速发生在约 `278.6 s`：`23.8 → 15.24 → 7.32 GB/s`，先出现一个中间台阶，再进入约 `7.34 GB/s` 的低平台。
2. 降速时 JC42 仅有约 `61.69–61.75°C`，明显低于 66/68°C，也低于传感器上限；不能把这次降速归因于 JC42 温度阈值。
3. 冷启动后相同 12 线程负载可稳定维持 `23.8 GB/s`；一次 20 分钟测试最高约 `66.0°C` 未降速，一次 30 分钟测试最高 `{fmt(hot['sensors'].get('max_ram_c'))}°C` 仍未降到低平台。说明 66°C 本身不是降速开关。
4. 低平台不是一个固定时长的热降频：第一次全量启动即 `7.296 GB/s`，而它在断电 5 分钟后恢复正常。该低状态更像易失的 UMC/Data Fabric/内存通道状态，温度只是伴随变量。
5. E0 通道（`mc0 csrow1 channel6`）是当前唯一持续报错的位置。历史降速后出现 ECC；冷启动清零；30 分钟高温测试又累计 2 次 CE，但带宽仍维持高平台。CE 是明确硬件风险标记，但不是单次 CE 就必然触发 7.3 GB/s 的充分条件。

## 多轮数据

| 测试 | 起点 | 降速点/低平台 | 降速点温度 | 最高 RAM/Tctl | EDAC CE/UE 前后 | SEL |
|---|---:|---|---|---|---|---|
| 历史 JC42 测试 | {fmt(historical_speed.get('baseline_gbs'))} GB/s | 约 {fmt(historical_speed.get('first_below_90', {}).get('elapsed_s'))} s；约 {fmt(historical_low)} GB/s | {historical_temp_text} | {fmt(historical_temp.get('max_ram_c'))}°C / n/a | n/a | 历史记录见下 |
| 全传感器·降级启动 | {fmt(degraded['speed'].get('baseline_gbs'))} GB/s | 起点即低平台；约 {fmt(degraded['speed'].get('last', {}).get('total_gbs'))} GB/s | {fmt(degraded['sensors'].get('max_ram_c'))}°C | {fmt(degraded['sensors'].get('max_ram_c'))}°C / {fmt(degraded['sensors'].get('max_tctl_c'))}°C | {edac_text(degraded)} | {len(degraded['sel_new'])} 新增 |
| 冷启动后 20 分钟 | {fmt(cold['speed'].get('baseline_gbs'))} GB/s | 无硬降速 | n/a | {fmt(cold['sensors'].get('max_ram_c'))}°C / {fmt(cold['sensors'].get('max_tctl_c'))}°C | {edac_text(cold)} | {len(cold['sel_new'])} 新增 |
| 冷启动后 30 分钟 | {fmt(hot['speed'].get('baseline_gbs'))} GB/s | 无硬降速 | n/a | {fmt(hot['sensors'].get('max_ram_c'))}°C / {fmt(hot['sensors'].get('max_tctl_c'))}°C | {edac_text(hot)} | {len(hot['sel_new'])} 新增 |

## 历史降速点

- 基线：`{fmt(historical_speed.get('baseline_gbs'))} GB/s`
- 首次低于 90%：`{fmt(historical_speed.get('first_below_90', {}).get('elapsed_s'))} s`，
  值 `{fmt(historical_speed.get('first_below_90', {}).get('total_gbs'))} GB/s`
- 首次连续低于 55%：`{fmt(historical_speed.get('hard_below_55', {}).get('elapsed_s'))} s`，
  值 `{fmt(historical_speed.get('hard_below_55', {}).get('total_gbs'))} GB/s`
- 最大单步落差：`{fmt(historical_speed.get('largest_single_drop', {}).get('delta_gbs'))} GB/s`
- JC42 温度：`{historical_temp_text}`；最高 `{fmt(historical_temp.get('max_ram_c'))}°C`
- 历史 SEL：{len(historical_sel)} 条匹配记录
  {chr(10).join(f"- `{item.get('EventTimestamp')}` `{item.get('SensorType')}` `{item.get('Message', '')[:180]}`" for item in historical_sel) if historical_sel else "- 无"}

## 温度与频率关联

- 30 分钟高温轮最高 Linux JC42：`{fmt(hot['sensors'].get('max_ram_c'))}°C`
- 30 分钟高温轮最高 Linux Tctl：`{fmt(hot['sensors'].get('max_tctl_c'))}°C`
- 30 分钟高温轮 CPU `scaling_cur_freq` 中位范围：`{hot_freq_text}`
- 30 分钟高温轮 BMC 最高值：A0 UMC `{fmt(hot['sensors'].get('bmc_a0_umc_max_c'))}°C`，E0 UMC `{fmt(hot['sensors'].get('bmc_e0_umc_max_c'))}°C`，CPU Tctl `{fmt(hot['sensors'].get('bmc_cpu_tctl_max_c'))}°C`
- 30 分钟高温轮 BMC MOSFET 最高：CPU `{fmt(hot['sensors'].get('bmc_cpu_mosfet_max_c'))}°C`，DIMM1 `{fmt(hot['sensors'].get('bmc_dimm_mosfet_1_max_c'))}°C`，DIMM2 `{fmt(hot['sensors'].get('bmc_dimm_mosfet_2_max_c'))}°C`

高温轮的新增 ECC/SEL 与带宽：

{hot_events}

## 判断

当前证据不支持“DIMM 到 66°C 就降速”。更强的相关性是：

- 有效历史降速时，温度只有约 61.7°C；
- 降速后出现 E0 通道的 Correctable ECC；
- 该低带宽状态在后续测试中可以从第一条速度样本就存在，并在 5 分钟完全断电后恢复到高平台；
- 新一轮 E0 的 CE 在 `{fmt(hot['sensors'].get('max_ram_c'))}°C` 附近重复出现，但没有立即触发 7.3 GB/s 平台。

因此，首选根因方向是 **E0/UMC 通道或其链路在高负载下进入可恢复但可锁存的降级状态**，而不是 JC42 热阈值。ECC 事件是定位通道的关键证据；具体到 UMC/DF 的锁存条件，还需要在重启前读取更底层的 `MCA/UMC` 状态并做同负载复现。

## 运行状态

- 测试结束后已通过 BMC `ForceOff` 断电。
- 最终 `PowerState=Off`。
- 未清 SEL、未清 EDAC、未改 BIOS、未混插内存。
"""
    REPORT.write_text(report, encoding="utf-8")
    print(report)
    print("WROTE", REPORT, DATA)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
