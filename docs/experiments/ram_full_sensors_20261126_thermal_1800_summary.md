# 全传感器 RAM 压测与带宽降速点分析

## 测试状态

- Run tag：`ram_full_sensors_20261126_thermal_1800`
- 结束原因：`max_seconds`
- Ubuntu 传感器记录：`1800` 个 1 秒样本，约 `1363` 个实时字段
- BMC 传感器记录：`890` 个 Redfish 样本，首样本约 `421` 个字段
- GPU 排除：`amdgpu@0000:03:00.0`
- 测试配置：`12` 线程，最大 `1800` 秒，
  单次采样 Linux `1.0` 秒，
  BMC `2.0` 秒

## 带宽降速点

- 基线（前 10 个样本中位数）：`23.757 GB/s`
- 降速前范围：`22.543` 至
  `23.768 GB/s`
- 首次低于基线 90%：`n/a s`
- 连续两个样本低于基线 90%：`n/a s`
- 连续两个样本低于基线 55%：`n/a s`
- 最大单步落差：`-1.202 GB/s`，
  发生在 `156.129 s`（`23.745` ->
  `22.543 GB/s`）
- 降速后中位数：`n/a GB/s`，
  相对基线约 `n/a%`

## 同时刻的 Ubuntu 传感器

- JC42 RAM：降速前 20 秒中位 `n/a C`，
  降速后 20 秒中位 `n/a C`
- k10temp Tctl：降速前中位 `n/a C`，
  降速后中位 `n/a C`
- CPU scaling_cur_freq：降速前中位 `n/a MHz`，
  降速后中位 `n/a MHz`；
  最小值由 `n/a` 变为
  `n/a MHz`
- RAM 温度最高：`66.812 C`
- Tctl 最高：`85.000 C`

## 时间线

- `0.016 s`: `test_started` max_seconds=1800 threads=12 linux_interval=1.0s bmc_interval=2.0s
- `0.250 s`: `linux_sensor_stream_started` excluded_hwmon=amdgpu@0000:03:00.0
- `0.250 s`: `ram_benchmark_started` 
- `13.561 s`: `baseline_established` median_first_10=23.757
- `401.297 s`: `ram_temperature_above_66c` max=66.062
- `1800.079 s`: `stop_requested` reason=max_seconds

## ECC 与 BMC 告警

- 测试前 EDAC：`ce_count=0
ue_count=0
ce_noinfo_count=0
ue_noinfo_count=0`
- 测试后 EDAC：`ce_count=2
ue_count=0
ce_noinfo_count=0
ue_noinfo_count=0`
- BMC SEL 增量：新增 `2` 条 SEL 事件；最近一条：`2026-11-26T03:40:49+00:00` `Memory` `Event_Data_1 : 160, Record_Type : system event record, Sensor_Number : 104, Event_Dir : Assertion event, Event_Data_2 : 12, Timestamp : 2026-11-26T03:40:49+00:0`
- BMC 采样错误数：`0`
- Ubuntu 采样错误数：`0`

## 初步判断

本次数据把带宽台阶与同一远端单调时钟对齐。若 CPU 频率在首次台阶后同步下降，
则优先怀疑 CPU/平台限幅；若 CPU 频率基本不变而 DIMM/UMC/MOSFET 温度或
BMC 风扇读数发生同步变化，则优先检查 DIMM 风冷和平台热保护。仅凭 RAM
温度不能把本次降速解释为 JC42 阈值，因为降速点已由原始数据单独计算。

原始文件：

- `ram_full_sensors_20261126_thermal_1800_speed_1s.csv`
- `ram_full_sensors_20261126_thermal_1800_ubuntu_raw.jsonl`
- `ram_full_sensors_20261126_thermal_1800_ubuntu_meta.json`
- `ram_full_sensors_20261126_thermal_1800_bmc_raw.jsonl`
- `ram_full_sensors_20261126_thermal_1800_sensor_timeline.csv`
- `ram_full_sensors_20261126_thermal_1800_drop_analysis.png`
