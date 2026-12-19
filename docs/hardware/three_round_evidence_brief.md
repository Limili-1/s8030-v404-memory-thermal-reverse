# S8030 三轮 RAM 降速证据简报

生成时间：2026-11-24T21:55:48.242840+00:00

## 结论

三轮测试均从约 23-24 GB/s 的高带宽状态开始，并在负载开始后出现明显降速。降速后带宽稳定在约 6.9-7.0 GB/s，且没有自行恢复。三轮降速发生时间不同，但最终带宽地板高度一致。

这不是单次测速异常，而是可重复出现的状态切换。

## 测试条件

- 平台：TYAN S8030GM2NE
- BIOS：V4.04
- NPS：NPS4
- 内存交织：Auto
- 活动通道：A0/B0/E0/F0，共 4 条
- 测试线程：12
- 内存数组：3 x 2 GiB
- 三个测试均从高带宽阶段开始

## 三轮结果

| 轮次 | 高带宽基线 | 开始下降 | 完整低值 | 降速后中位数 |
|---|---:|---:|---:|---:|
| 冷启动 | 23.154 GB/s | 51.209s / 16.445 GB/s | 61.754s / 7.128 GB/s | 6.946 GB/s |
| 热重启 | 23.745 GB/s | 31.342s / 7.131 GB/s | 31.342s / 7.131 GB/s | 6.966 GB/s |
| 不重启 100 ms JC42 | 23.532 GB/s | 16.137s / 8.767 GB/s | 17.643s / 7.132 GB/s | 6.947 GB/s |

三轮降速后带宽差异很小，表明发生了相同的性能状态切换。

## 降速点温度

冷启动降速点：

```text
A0: 67.0 C
B0: 66.0 C
Tctl: 65.25 C
Tccd1: 65.75 C
```

热重启降速点：

```text
A0: 67.0 C
B0: 66.0 C
Tctl: 66.00 C
Tccd1: 66.50 C
```

不重启 100 ms JC42 降速点：

```text
JC42 0x18: 57.75 C
JC42 0x1A: 57.25 C
```

冷启动和热重启在 A0/B0 约 67/66 C 时降速，但第三轮两路可读 JC42 只有约 58 C，尚未达到当时的 66 C 上限，报警位为 0。

## 关键判断

1. 三轮从高带宽开始均出现降速，重复性成立。
2. 降速后带宽稳定在约 6.9-7.0 GB/s，没有恢复。
3. 第三轮 100 ms JC42 数据排除了“两路已暴露 JC42 的 66 C max 直接触发降速”。
4. 66-67 C 的相关性可能来自 A/B 侧未暴露的 DIMM TSOD、UMC/Fabric 或固件内部阈值。
5. 当前没有 CPU 每 UMC 温度读取接口；HSMP 因 SMU timeout/BIOS 未开放而不可用。

## 采样质量

- 冷启动/热重启 Ubuntu 温度：约 1.0 秒/点。
- 冷启动/热重启 BMC 温度：受 POST/Redfish 响应影响，部分阶段慢于 1 秒。
- 第三轮 JC42：486 点，中位间隔 100 ms，P95 约 101 ms。

## 证据文件

- 冷启动带宽：`poweron_ram_bandwidth.csv`
- 热重启带宽：`hotrestart_ram_bandwidth.csv`
- 第三轮带宽：`ram_speed_1s.csv`
- 第三轮 JC42 100 ms：`ram_jc42_100ms.csv`
- 同步对比：`poweron_vs_hotrestart_synced_1s.csv`
- 同步曲线：`poweron_vs_hotrestart_curves.png`
- 第三轮曲线：`ram_jc42_speed_drop.png`
- 结构化总汇总：`three_round_evidence_summary.json`
- 关键点 CSV：`three_round_evidence_keypoints.csv`
- SHA-256：`three_round_evidence_checksums.sha256`

## 限制

- 现有证据不能证明具体是哪一颗 UMC 或哪一路 DIMM 触发了降速。
- 没有 CPU 内部 UMC 温度、DDR4 TSOD 内部温度或 HSMP telemetry。
- 第三轮测试时 JC42 上限已因冷启动恢复为 66 C/80 C，不是 88 C/90 C。
- 需要已知正常 CPU、官方四通道人口或可用的 UMC/HSMP 遥测才能完成根因闭环。
