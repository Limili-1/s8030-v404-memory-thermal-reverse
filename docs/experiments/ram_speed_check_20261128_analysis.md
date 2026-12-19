# RAM 测速掉速检查：ram_speed_check_20261128

## 配置

- CPU：AMD EPYC 7R13 48C/96T
- 内存：4×32GB Micron 2Rx4 RDIMM，A0/B0/E0/F0
- 物理标称：A0 为 2133 MT/s，B0/E0/F0 为 2400 MT/s
- 当前统一配置速度：2133 MT/s
- NUMA：1 个节点
- EDAC：测试前 0 CE/0 UE，测试后 1 CE/0 UE

## 10 分钟测速

- 基线（前 10 个样本中位数）：`21.093 GB/s`
- 正常样本范围：`21.003–21.121 GB/s`
- 唯一明显瞬态：`301.458 s`，`19.853 GB/s`
- 瞬态恢复：下一采样恢复至约 `21.09 GB/s`
- 是否出现持续低于基线 90%：否
- 是否出现持续低于基线 55%：否
- 是否出现 7.3 GB/s 平台：否

结论：本次 10 分钟没有发生持续带宽掉速，只有约 `5.9%` 的单点瞬态。

## 线程扩展

| OpenMP 线程 | 稳定总带宽约值 |
|---:|---:|
| 4 | `21.10 GB/s` |
| 8 | `21.10–21.20 GB/s` |
| 12 | `21.04–21.08 GB/s` |
| 16 | `20.97–20.99 GB/s` |
| 24 | `20.86–20.88 GB/s` |
| 32 | `20.76–20.77 GB/s` |
| 48 | `20.70–20.72 GB/s` |

线程数从 4 增加到 48 没有提高带宽，反而缓慢下降，说明本次瓶颈不是
OpenMP 线程不足，而是当前 4 条 2133 MT/s 配置的实际平台带宽或内存交织路径。

## ECC 与温度

- Linux JC42 最高：`65.937°C`
- Linux k10temp Tctl 最高：`55.000°C`
- BMC A0 UMC 最高：`58.000°C`
- BMC B0 UMC 最高：`66.000°C`
- BMC E0 UMC 最高：`49.000°C`
- BMC F0 UMC 最高：`47.000°C`
- BMC CPU Tctl 最高：`55.000°C`
- BMC CPU MOSFET 最高：`50.000°C`
- BMC DIMM MOSFET 1/2 最高：`55.000/45.000°C`
- SYS_FAN_1 范围：`1242–1242 RPM`

本次新增 EDAC 为 `mc0 csrow1 channel1`，内核报错位置为：

```text
EDAC MC0: 1 CE on mc#0csrow#1channel#1
```

该通道对应插槽 B0。单次 CE 没有造成持续降速。

## 判断

当前配置应称为 **4 条内存、2 个 channel pair、DDR4-2133、12 线程测试**。
在本次测试中不存在持续掉速；存在一次约 `19.85 GB/s` 的瞬态和一次
B0/channel1 的 CE。

当前 `21.1 GB/s` 的绝对带宽偏低，原因需要与 2400 MT/s、NPS 模式、
A0 低速条和 channel pair 交织策略一起分析。不能把该值直接与
DDR4-2400 四通道理论 `76.8 GB/s` 比较；当前理论应按 2133 MT/s 计算：

```text
4 × 2133 MT/s × 8 Byte = 68.3 GB/s
```

原始文件：

- `ram_speed_check_20261128_speed_1s.csv`
- `ram_speed_check_20261128_ubuntu_raw.jsonl`
- `ram_speed_check_20261128_bmc_raw.jsonl`
- `ram_speed_check_20261128_events.csv`
- `ram_speed_check_20261128_summary.md`
