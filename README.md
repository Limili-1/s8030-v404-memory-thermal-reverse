# TYAN S8030GM2NE V4.04 内存带宽与热限速逆向归档

公开共享的研究归档，保存一台 TYAN S8030GM2NE 服务器在
AMD EPYC 7R13 平台上的 BIOS 静态逆向、运行期 HSMP/DF 遥测、
温度与内存带宽实验数据，以及对应的离线分析脚本。主分析周期为
2026-11-25 至 2026-12-19；`docs/` 同时归档后续扩展的
DIMM/NPS/交织实验、硬件接口资料和同平台加速器研究记录。

## 适用硬件与固件

| 项目 | 值 |
|---|---|
| 主板 | TYAN S8030GM2NE |
| 处理器 | AMD EPYC 7R13 48-Core |
| 固件版本 | V4.04 |
| 固件文件 | `s8030_bios_v4.04/8030V404.ROM` |
| 文件大小 | 33,554,432 bytes |
| SHA-256 | `216552837334ed5140321c71e002e67337801da58ec382eef58d63d4b355f8aa` |
| 主分析周期 | 2026-11-25 至 2026-12-19 |

本归档中的结论只适用于上述主板和固件。研究期间实际更换和重插过
多组内存，结论必须连同 DIMM 插槽、容量、NPS、Memory Interleaving
Size 和 BIOS 版本一起引用。已覆盖的主要配置包括：

- `A0/B0/E0/F0`：早期四通道与 A0/B0 热节流分析；
- `A0/B0/C0/E0/F0/G0`：低带宽六条布局，NPS2 仅约 `23.9 GB/s`；
- `A0/B0/E0/F0/G0/H0`：NPS2 峰值约 `47.3 GB/s`；
- `A0/C0/D0/E0/G0/H0`：NPS1 加固定小交织粒度后峰值约 `63.8 GB/s`。

其他 BIOS、内存拓扑或散热结构需要重新验证。

## 核心结论

- 静态 BIOS 中存在 DF/FCLK 动态 PState、ODTS 命令节流、
  `Mem Bus Freq Limit`、温控刷新和双倍刷新等控制面。
- 运行期 HSMP 实验直接测得 FCLK/MCLK 始终为 `1200/1200 MHz`，
  `PROCHOT=0`，CCLK limit 始终为 `3450 MHz`。带宽从约
  `23.5 GB/s` 跌到 `6.9 GB/s`，以及从 `24.6 GB/s` 跌到
  `8.7 GB/s` 时，时钟均未切换。
- 因此，DF/FCLK 低 PState、MCLK 降频、CPU PROCHOT 和 CPU
  CCLK 热降频已被直接排除为当前复现的即时原因。
- 72 GiB 工作集使 DF 通道 0/1/6/7 同时承载主流量。当 A0/B0 达到
  约 `68/66°C` 时，四条活动通道同步进入低吞吐状态；此时 E0/F0
  仅约 `55/55°C`。
- 当前高概率机制是 A0/B0 热状态触发主机级 UMC 命令节流。HSMP
  protocol v2 无法读取本平台的 ODTS 阈值、内部 TSOD 或完整
  metric table，因此尚未区分 `Odts Cmd Throt` 与另一种 UMC
  总线限频寄存器。
- D0 通道损坏且保持忽略时，使用 A0/B0/E0/F0，设置 `NPS2` 并把
  工作负载分布到两个 NUMA 节点，可让全部四条健康通道工作，
  高平台聚合带宽达到约 `40.7-48.1 GB/s`。
- `NPS2` 仍不能消除 A0/B0 热降速。即使 `Fan Speed Control=Full Speed`，
  2/4/8/12 线程测试最终仍在 A0/B0 达到约 `67-68/64-65°C` 时降速。
  当前机箱只有 `SYS_FAN_1` 可见，满速约 `1794-1932 RPM`，不足以
  持续冷却 A0/B0。

### 后续实验对适用条件的修正

- 不能把“NPS2 最好”或“NPS1/NPS4 只有一半带宽”推广到所有六条布局。
  `A0/B0/E0/F0/G0/H0` 在 NPS2 下达到 `47.266 GB/s`，而
  `A0/C0/D0/E0/G0/H0` 在 NPS2 + Auto 下只有 `23.924 GB/s`。
- `A0/C0/D0/E0/G0/H0` 改用 `NPS1 + 固定 Memory Interleaving Size`
  后，Auto 的 `23.924 GB/s` 提升到 `63.587-63.829 GB/s`：
  `2KB=63.587`、`4KB=61.073`、`512B=63.746`、`1KB=63.817`、
  `256B=63.829 GB/s`。
- `256B / 1KB / 512B` 的差异处于噪声级；纯大块连续吞吐可选 `256B`，
  兼顾随机访问时 `1KB` 更稳妥。`4KB` 比 `256B` 低约 `4.5%`，
  `Auto` 在该布局下不可作为性能配置。
- 六条 DDR4-2400 的名义带宽为 `115.2 GB/s`；当前最高实测
  `63.829 GB/s`，约为 `55.4%`。同一类 EPYC 八通道均衡平台的公开
  STREAM 结果约为理论值的 `71%-88%`，因此完整八通道仍是更高目标。
- `A0/B0/E0/F0/G0/H0` 下 12 线程为 `47.266 GB/s`，96 线程为
  `45.830 GB/s`，SMT 全开反而下降 `3.04%`。在该布局下
  `numactl --interleave=all` 的 24/36 线程结果为
  `44.490/44.704 GB/s`，没有超过默认 12 线程基线。
- 当前 15 秒微基准默认约 6 GiB 数组，并由并行 first-touch 形成接近
  50:50 的节点权重；它是节点等权 STREAM 类微基准，不代表按全部
  188 GiB 容量比例加权的带宽，也不能单独证明每条物理通道都已被覆盖。
- 温度阈值审计显示，显式落在 `64-68°C` 区间的可读上限只有两路
  JC42 的 `66°C`；BMC、BIOS 属性和 ACPI thermal-zone 未发现其它
  64-68°C 上限。CPU UMC/DIMM TSOD 与 `MEMHOT#` 等内部阶段仍不可读。
- 后续已在 `P0_UMC6_CH_E0` 和 `P0_UMC7_CH_F0` 位置观察到可纠正 ECC；
  同时 `MB_Air_Inlet` 在 `49/50°C` 临界附近反复触发 BMC 蜂鸣器。
  A0/B0 热节流、六条 DIMM 地址映射/交织问题和 E0/F0 ECC 必须分别分析。

完整分析、证据编号和置信度见主报告、`FINDINGS.md` 以及
[`docs/hardware/S8030_后续实验综合结论_20261219.md`](docs/hardware/S8030_后续实验综合结论_20261219.md)。

## 目录结构

| 路径 | 内容 |
|---|---|
| `s8030_bios_v4.04/` | 原始 V4.04 BIOS 镜像 |
| `work/s8030-bios-v404/notes/` | UEFI、LZMA、HII/IFR、APCB、PSP 和 IDA 静态分析脚本 |
| `work/s8030-bios-v404/evidence/` | E-001 至 E-017、解包模块、原始运行期 CSV/JSON 与遥测 |
| `work/s8030-bios-v404/report/` | 正式报告、Findings、Paths、评审结果、流程图和哈希清单 |
| `work/s8030-bios-v404/timeline.md` | 追加式分析时间线 |
| `scripts/` | 运行期 HSMP、DF 通道、NPS2、带宽和温度离线分析程序 |
| `docs/` | 后续实验总结、硬件/加速器研究资料、官方 PDF、曲线图和完整 TYAN 手册 |
| `docs/README.md` | 逐文件中文用途说明 |
| `docs/INDEX.tsv` | 文档相对路径、类别、用途和 SHA-256 的机器可读索引 |
| `SHA256SUMS.txt` | 仓库关键文件 SHA-256 清单 |

<!-- DOCS_SECTION_START -->
## 文档

工作目录中的分析文档、实验总结、官方参考 PDF、曲线图和完整 TYAN 手册已
归档到 [`docs/`](docs/)，共 110 个文件。逐文件中文用途如下；
机器可读版本见 [`docs/INDEX.tsv`](docs/INDEX.tsv)。

### 平台与硬件分析

| 文件 | 用途 |
|---|---|
| [`docs/hardware/NPS2降速对比_温度墙_20261128.md`](docs/hardware/NPS2降速对比_温度墙_20261128.md) | 记录 2026-11-28 NPS2 降速对比、温度墙位置和观察结论。 |
| [`docs/hardware/NUMA_NPS_测速对比_20261128.md`](docs/hardware/NUMA_NPS_测速对比_20261128.md) | 对比 2026-11-28 NUMA/NPS 模式下的内存拓扑、带宽与测速结果。 |
| [`docs/hardware/S8030GM2NE_BIOS_V4.04_analysis.md`](docs/hardware/S8030GM2NE_BIOS_V4.04_analysis.md) | 分析 TYAN S8030GM2NE V4.04 BIOS 的固件结构与内存控制线索。 |
| [`docs/hardware/S8030_后续实验综合结论_20261219.md`](docs/hardware/S8030_后续实验综合结论_20261219.md) | 汇总 2026-11-25 至 2026-12-19 的四/六通道内存、NPS、Memory Interleaving Size、ECC、温度阈值和 J38 接口结论，并修正早期结论的适用条件。 |
| [`docs/hardware/three_round_evidence_brief.md`](docs/hardware/three_round_evidence_brief.md) | 汇总三轮冷启动、热重启与不重启 RAM 降速实验的关键数据和证据。 |
| [`docs/hardware/内存带宽_同类平台实测理论比率_20261126.md`](docs/hardware/内存带宽_同类平台实测理论比率_20261126.md) | 比较同类平台实测内存带宽与理论带宽的比率。 |
| [`docs/hardware/最新结论_20261205_BMC蜂鸣器报警.md`](docs/hardware/最新结论_20261205_BMC蜂鸣器报警.md) | 记录 2026-12-05 “BMC蜂鸣器报警” 主题的阶段性实验结论与数据摘要。 |

### RAM 与 NPS 实验总结

| 文件 | 用途 |
|---|---|
| [`docs/experiments/ram_2400_a0_3min_20261202_summary.md`](docs/experiments/ram_2400_a0_3min_20261202_summary.md) | 记录 RAM 实验“ram_2400_a0_3min_20261202_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_30s_20261128_summary.md`](docs/experiments/ram_30s_20261128_summary.md) | 记录 RAM 实验“ram_30s_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_4dr4_66_68c_20261126_summary.md`](docs/experiments/ram_4dr4_66_68c_20261126_summary.md) | 记录 RAM 实验“ram_4dr4_66_68c_20261126_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_4x32_2r4_3min_20261126_summary.md`](docs/experiments/ram_4x32_2r4_3min_20261126_summary.md) | 记录 RAM 实验“ram_4x32_2r4_3min_20261126_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_full_sensors_20261126_after_powercycle_summary.md`](docs/experiments/ram_full_sensors_20261126_after_powercycle_summary.md) | 记录 RAM 实验“ram_full_sensors_20261126_after_powercycle_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_full_sensors_20261126_cross_test_analysis.md`](docs/experiments/ram_full_sensors_20261126_cross_test_analysis.md) | 记录全传感器交叉测试的分析过程、温度曲线和结论。 |
| [`docs/experiments/ram_full_sensors_20261126_summary.md`](docs/experiments/ram_full_sensors_20261126_summary.md) | 记录 RAM 实验“ram_full_sensors_20261126_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_full_sensors_20261126_thermal_1800_summary.md`](docs/experiments/ram_full_sensors_20261126_thermal_1800_summary.md) | 记录 RAM 实验“ram_full_sensors_20261126_thermal_1800_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_nps0_20261128_summary.md`](docs/experiments/ram_nps0_20261128_summary.md) | 记录 RAM 实验“ram_nps0_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_nps1_20261128_summary.md`](docs/experiments/ram_nps1_20261128_summary.md) | 记录 RAM 实验“ram_nps1_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_nps2_20261128_summary.md`](docs/experiments/ram_nps2_20261128_summary.md) | 记录 RAM 实验“ram_nps2_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_nps2_after_nps0_final_20261128_summary.md`](docs/experiments/ram_nps2_after_nps0_final_20261128_summary.md) | 记录 RAM 实验“ram_nps2_after_nps0_final_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_nps2_cold_final_20261128_summary.md`](docs/experiments/ram_nps2_cold_final_20261128_summary.md) | 记录 RAM 实验“ram_nps2_cold_final_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_nps2_final_20261128_summary.md`](docs/experiments/ram_nps2_final_20261128_summary.md) | 记录 RAM 实验“ram_nps2_final_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_nps4_20261128_summary.md`](docs/experiments/ram_nps4_20261128_summary.md) | 记录 RAM 实验“ram_nps4_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/ram_speed_check_20261128_analysis.md`](docs/experiments/ram_speed_check_20261128_analysis.md) | 详细分析 2026-11-28 RAM 速度复核测试的带宽、温度与降速行为。 |
| [`docs/experiments/ram_speed_check_20261128_summary.md`](docs/experiments/ram_speed_check_20261128_summary.md) | 记录 RAM 实验“ram_speed_check_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`docs/experiments/最新结论_20261209_6x32GB六通道内存测速.md`](docs/experiments/最新结论_20261209_6x32GB六通道内存测速.md) | 分析 A/B/C/E/F/G 六条 DIMM 下仅 3 个 DF 控制器承载流量、NPS2 微基准约 23.9 GB/s 的原因和插槽限制。 |
| [`docs/experiments/最新结论_20261209_NPS1_4x32_EH_15秒峰值.md`](docs/experiments/最新结论_20261209_NPS1_4x32_EH_15秒峰值.md) | 记录 2026-12-09 “NPS1 4x32 EH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`docs/experiments/最新结论_20261209_NPS1_NPS2_6x32_ABEFGH_15秒峰值.md`](docs/experiments/最新结论_20261209_NPS1_NPS2_6x32_ABEFGH_15秒峰值.md) | 对比 A/B/E/F/G/H 六条 DIMM 在 NPS1 与 NPS2 下的 15 秒峰值；NPS2 达到 47.266 GB/s。 |
| [`docs/experiments/最新结论_20261209_NPS1_NPS2_NPS4_15秒峰值.md`](docs/experiments/最新结论_20261209_NPS1_NPS2_NPS4_15秒峰值.md) | 对比 23.8 GB/s 低带宽六条布局下 NPS1/NPS2/NPS4 的差异，并记录 NPS4 未形成四域。 |
| [`docs/experiments/最新结论_20261209_NPS2_4x32_EH_15秒峰值.md`](docs/experiments/最新结论_20261209_NPS2_4x32_EH_15秒峰值.md) | 记录 2026-12-09 “NPS2 4x32 EH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`docs/experiments/最新结论_20261209_NPS4_4x32_EH_15秒峰值.md`](docs/experiments/最新结论_20261209_NPS4_4x32_EH_15秒峰值.md) | 记录 2026-12-09 “NPS4 4x32 EH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`docs/experiments/最新结论_20261209_NPS4_6x32_ABEFGH_15秒峰值.md`](docs/experiments/最新结论_20261209_NPS4_6x32_ABEFGH_15秒峰值.md) | 记录 2026-12-09 “NPS4 6x32 ABEFGH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`docs/experiments/最新结论_20261210_BIOS内存交织设置检查.md`](docs/experiments/最新结论_20261210_BIOS内存交织设置检查.md) | 检查 NPS、Memory Interleaving、BankGroupSwap、ECC、TSME 等 BIOS 当前值与待应用值，并判断可调整方向。 |
| [`docs/experiments/最新结论_20261210_NPS1_Interleave2KB_4KB_ACDEGH.md`](docs/experiments/最新结论_20261210_NPS1_Interleave2KB_4KB_ACDEGH.md) | 记录 A/C/D/E/G/H 布局下 NPS1 固定 2KB/4KB 交织的带宽结果。 |
| [`docs/experiments/最新结论_20261210_NPS1_全部内存交织粒度测速.md`](docs/experiments/最新结论_20261210_NPS1_全部内存交织粒度测速.md) | 记录 A/C/D/E/G/H 布局下 Auto/4KB/2KB/512B/1KB/256B 全粒度测速；固定小粒度最高约 63.8 GB/s。 |
| [`docs/experiments/最新结论_20261210_NPS2_6x32_ABEFGH_全线程带宽.md`](docs/experiments/最新结论_20261210_NPS2_6x32_ABEFGH_全线程带宽.md) | 对比 NPS2 下 A/B/E/F/G/H 布局的 12 线程与 96 线程带宽，证明 SMT 全开没有提升。 |
| [`docs/experiments/最新结论_20261210_NPS2_6x32_ACDEGH_15秒峰值.md`](docs/experiments/最新结论_20261210_NPS2_6x32_ACDEGH_15秒峰值.md) | 记录 A/C/D/E/G/H 均衡 NUMA 容量布局在 NPS2 下仍只有约 23.9 GB/s，说明容量均衡不等于通道均衡。 |
| [`docs/experiments/最新结论_20261210_NPS2_InterleaveAll_24t_36t.md`](docs/experiments/最新结论_20261210_NPS2_InterleaveAll_24t_36t.md) | 验证 NPS2 下 numactl interleave=all 与 24/36 线程，结果低于默认 12 线程基线。 |
| [`docs/experiments/最新结论_20261210_测速脚本NUMA覆盖检查.md`](docs/experiments/最新结论_20261210_测速脚本NUMA覆盖检查.md) | 审计测速脚本的 NUMA 绑定、first-touch、线程分布、6 GiB 数组容量和节点权重覆盖边界。 |

### 计算与加速器研究

| 文件 | 用途 |
|---|---|
| [`docs/compute/2080Ti_张量解锁可行性分析.md`](docs/compute/2080Ti_张量解锁可行性分析.md) | 分析 RTX 2080 Ti 张量解锁的可行性、约束和风险。 |
| [`docs/compute/2080Ti_张量解锁执行记录.md`](docs/compute/2080Ti_张量解锁执行记录.md) | 记录 RTX 2080 Ti 张量解锁的执行步骤、结果和异常。 |
| [`docs/compute/Q4推理_张量解锁检索_20261125.md`](docs/compute/Q4推理_张量解锁检索_20261125.md) | 整理 Q4 推理与张量解锁相关的检索资料。 |
| [`docs/compute/Strata-rdna3_RX7900XTX_文件选择分析_20261128.md`](docs/compute/Strata-rdna3_RX7900XTX_文件选择分析_20261128.md) | 分析 Strata RDNA3 在 RX 7900 XTX 上的文件选择和适配内容。 |
| [`docs/compute/Strata-rdna3_覆盖更新记录_20261202.md`](docs/compute/Strata-rdna3_覆盖更新记录_20261202.md) | 记录 Strata RDNA3 覆盖更新的修改内容与验证结果。 |
| [`docs/compute/最新结论_20261202_Strata官方主干复核.md`](docs/compute/最新结论_20261202_Strata官方主干复核.md) | 记录 2026-12-02 “Strata官方主干复核” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261202_内存2400_Q4V2_MTP.md`](docs/compute/最新结论_20261202_内存2400_Q4V2_MTP.md) | 记录 2026-12-02 “内存2400 Q4V2 MTP” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_2080Ti_Drex精度选择.md`](docs/compute/最新结论_20261203_2080Ti_Drex精度选择.md) | 记录 2026-12-03 “2080Ti Drex精度选择” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_AMD_FP32转INT8能否超越2080Ti.md`](docs/compute/最新结论_20261203_AMD_FP32转INT8能否超越2080Ti.md) | 记录 2026-12-03 “AMD FP32转INT8能否超越2080Ti” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_Gaudi2_Pearl理论算力预估.md`](docs/compute/最新结论_20261203_Gaudi2_Pearl理论算力预估.md) | 记录 2026-12-03 “Gaudi2 Pearl理论算力预估” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_NaceAI_Drex权重大小.md`](docs/compute/最新结论_20261203_NaceAI_Drex权重大小.md) | 记录 2026-12-03 “NaceAI Drex权重大小” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_Pearl_AMD光栅与算力差异.md`](docs/compute/最新结论_20261203_Pearl_AMD光栅与算力差异.md) | 记录 2026-12-03 “Pearl AMD光栅与算力差异” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_Pearl矿工算力选择.md`](docs/compute/最新结论_20261203_Pearl矿工算力选择.md) | 记录 2026-12-03 “Pearl矿工算力选择” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_Q4V2MTP_三并发解码速度.md`](docs/compute/最新结论_20261203_Q4V2MTP_三并发解码速度.md) | 记录 2026-12-03 “Q4V2MTP 三并发解码速度” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_Strata_API已暴露.md`](docs/compute/最新结论_20261203_Strata_API已暴露.md) | 记录 2026-12-03 “Strata API已暴露” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_Strata_API暴露能力.md`](docs/compute/最新结论_20261203_Strata_API暴露能力.md) | 记录 2026-12-03 “Strata API暴露能力” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_桌面一键启动API.md`](docs/compute/最新结论_20261203_桌面一键启动API.md) | 记录 2026-12-03 “桌面一键启动API” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_远端API调用已加载权重.md`](docs/compute/最新结论_20261203_远端API调用已加载权重.md) | 记录 2026-12-03 “远端API调用已加载权重” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261203_远端DeepSeek权重检查.md`](docs/compute/最新结论_20261203_远端DeepSeek权重检查.md) | 记录 2026-12-03 “远端DeepSeek权重检查” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261204_Strata_512K填充测试.md`](docs/compute/最新结论_20261204_Strata_512K填充测试.md) | 记录 2026-12-04 “Strata 512K填充测试” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261204_Strata_512K小说测速与一键启动.md`](docs/compute/最新结论_20261204_Strata_512K小说测速与一键启动.md) | 记录 2026-12-04 “Strata 512K小说测速与一键启动” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261205_2080Ti历史测速.md`](docs/compute/最新结论_20261205_2080Ti历史测速.md) | 记录 2026-12-05 “2080Ti历史测速” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261205_Q4多轮优化测速对比.md`](docs/compute/最新结论_20261205_Q4多轮优化测速对比.md) | 记录 2026-12-05 “Q4多轮优化测速对比” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261206_Qwen3.8优化架构加载.md`](docs/compute/最新结论_20261206_Qwen3.8优化架构加载.md) | 记录 2026-12-06 “Qwen3.8优化架构加载” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261206_远端权重卸载.md`](docs/compute/最新结论_20261206_远端权重卸载.md) | 记录 2026-12-06 “远端权重卸载” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261212_2080Ti离线交叉检查.md`](docs/compute/最新结论_20261212_2080Ti离线交叉检查.md) | 记录 2026-12-12 “2080Ti离线交叉检查” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_2080Ti_PCIE_E不可枚举.md`](docs/compute/最新结论_20261217_2080Ti_PCIE_E不可枚举.md) | 记录 2026-12-17 “2080Ti PCIE E不可枚举” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_2080Ti故障概率与检查优先级.md`](docs/compute/最新结论_20261217_2080Ti故障概率与检查优先级.md) | 记录 2026-12-17 “2080Ti故障概率与检查优先级” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_2080Ti离线前负载操作记录.md`](docs/compute/最新结论_20261217_2080Ti离线前负载操作记录.md) | 记录 2026-12-17 “2080Ti离线前负载操作记录” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_7900XTX_Qwen4开源推理框架分析.md`](docs/compute/最新结论_20261217_7900XTX_Qwen4开源推理框架分析.md) | 记录 2026-12-17 “7900XTX Qwen4开源推理框架分析” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_CCSwitch_Crimson_Codex_TEST修复.md`](docs/compute/最新结论_20261217_CCSwitch_Crimson_Codex_TEST修复.md) | 记录 2026-12-17 “CCSwitch Crimson Codex TEST修复” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_Crimson_262K_API.md`](docs/compute/最新结论_20261217_Crimson_262K_API.md) | 记录 2026-12-17 “Crimson 262K API” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_Crimson_Qwen4_7900XTX加载测速.md`](docs/compute/最新结论_20261217_Crimson_Qwen4_7900XTX加载测速.md) | 记录 2026-12-17 “Crimson Qwen4 7900XTX加载测速” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261217_Huihui_Qwen4_Abliterated_Crimson_262K.md`](docs/compute/最新结论_20261217_Huihui_Qwen4_Abliterated_Crimson_262K.md) | 记录 2026-12-17 “Huihui Qwen4 Abliterated Crimson 262K” 主题的阶段性实验结论与数据摘要。 |
| [`docs/compute/最新结论_20261218_Huihui_Qwen4_图像支持启用.md`](docs/compute/最新结论_20261218_Huihui_Qwen4_图像支持启用.md) | 记录远端 Huihui Qwen4 UD-IQ4_XS 在 Crimson 262K 服务中启用 mmproj 图像投影器、图像缓存与 CC Switch 图像链路的结果。 |

### 综合结论

| 文件 | 用途 |
|---|---|
| [`docs/overview/最新结论.md`](docs/overview/最新结论.md) | 阶段性综合总览；具体结论应按日期结合后续单主题文档阅读。 |

### 官方参考资料

| 文件 | 用途 |
|---|---|
| [`docs/references/amd_19h_software_optimization_56665.pdf`](docs/references/amd_19h_software_optimization_56665.pdf) | AMD 官方 19h 系列处理器软件优化指南，供 BIOS、线程和内存性能分析参考。 |
| [`docs/references/amd_epyc7003_dpdk_tuning_70569.pdf`](docs/references/amd_epyc7003_dpdk_tuning_70569.pdf) | AMD EPYC 7003 DPDK 调优指南，供网络与内存通道性能分析参考。 |
| [`docs/references/amd_epyc7003_software_optimization_56665.pdf`](docs/references/amd_epyc7003_software_optimization_56665.pdf) | AMD EPYC 7003 软件优化指南，供核心、NUMA、内存和 I/O 调优参考。 |
| [`docs/references/unsloth-qwen-benchmarks-hi.png`](docs/references/unsloth-qwen-benchmarks-hi.png) | Qwen 推理性能基准高分辨率参考图。 |
| [`docs/references/unsloth-qwen-benchmarks.png`](docs/references/unsloth-qwen-benchmarks.png) | Qwen 推理性能基准参考图。 |

### 实验图表

| 文件 | 用途 |
|---|---|
| [`docs/figures/cold5_startup_sensors.png`](docs/figures/cold5_startup_sensors.png) | 冷启动阶段 BMC 传感器温度变化曲线。 |
| [`docs/figures/cooled_latched_ram_20261125_sensor_curve.png`](docs/figures/cooled_latched_ram_20261125_sensor_curve.png) | “cooled_latched_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |
| [`docs/figures/current_state_ram_20261125_sensor_curve.png`](docs/figures/current_state_ram_20261125_sensor_curve.png) | “current_state_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |
| [`docs/figures/hotrestart_ram_sensor_curve.png`](docs/figures/hotrestart_ram_sensor_curve.png) | 热重启 RAM 测速期间的传感器曲线图。 |
| [`docs/figures/no_restart_ram_sensor_curve.png`](docs/figures/no_restart_ram_sensor_curve.png) | 不重启 RAM 测试期间的传感器曲线图。 |
| [`docs/figures/nps4_recovery_ram_20261125_sensor_curve.png`](docs/figures/nps4_recovery_ram_20261125_sensor_curve.png) | “nps4_recovery_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |
| [`docs/figures/poweron_ram_sensor_curve.png`](docs/figures/poweron_ram_sensor_curve.png) | 上电 RAM 测速期间的传感器曲线图。 |
| [`docs/figures/poweron_vs_hotrestart_curves.png`](docs/figures/poweron_vs_hotrestart_curves.png) | 冷启动与热重启测试的传感器曲线对比图。 |
| [`docs/figures/ram_2400_a0_3min_20261202_drop_analysis.png`](docs/figures/ram_2400_a0_3min_20261202_drop_analysis.png) | “ram_2400_a0_3min_20261202_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_30s_20261128_drop_analysis.png`](docs/figures/ram_30s_20261128_drop_analysis.png) | “ram_30s_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_4dr4_66_68c_20261126_speed_drop.png`](docs/figures/ram_4dr4_66_68c_20261126_speed_drop.png) | 实验曲线或分析图，用于支持相应文档中的带宽与温度结论。 |
| [`docs/figures/ram_4x32_2r4_3min_20261126_speed_drop.png`](docs/figures/ram_4x32_2r4_3min_20261126_speed_drop.png) | 实验曲线或分析图，用于支持相应文档中的带宽与温度结论。 |
| [`docs/figures/ram_full_sensors_20261126_after_powercycle_drop_analysis.png`](docs/figures/ram_full_sensors_20261126_after_powercycle_drop_analysis.png) | “ram_full_sensors_20261126_after_powercycle_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_full_sensors_20261126_drop_analysis.png`](docs/figures/ram_full_sensors_20261126_drop_analysis.png) | “ram_full_sensors_20261126_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_full_sensors_20261126_thermal_1800_drop_analysis.png`](docs/figures/ram_full_sensors_20261126_thermal_1800_drop_analysis.png) | “ram_full_sensors_20261126_thermal_1800_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_jc42_speed_drop.png`](docs/figures/ram_jc42_speed_drop.png) | JC42 DIMM 温度与 RAM 带宽降速点对应图。 |
| [`docs/figures/ram_nps0_20261128_drop_analysis.png`](docs/figures/ram_nps0_20261128_drop_analysis.png) | “ram_nps0_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_nps1_20261128_drop_analysis.png`](docs/figures/ram_nps1_20261128_drop_analysis.png) | “ram_nps1_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_nps2_20261128_drop_analysis.png`](docs/figures/ram_nps2_20261128_drop_analysis.png) | “ram_nps2_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_nps2_after_nps0_final_20261128_drop_analysis.png`](docs/figures/ram_nps2_after_nps0_final_20261128_drop_analysis.png) | “ram_nps2_after_nps0_final_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_nps2_cold_final_20261128_drop_analysis.png`](docs/figures/ram_nps2_cold_final_20261128_drop_analysis.png) | “ram_nps2_cold_final_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_nps2_final_20261128_drop_analysis.png`](docs/figures/ram_nps2_final_20261128_drop_analysis.png) | “ram_nps2_final_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_nps4_20261128_drop_analysis.png`](docs/figures/ram_nps4_20261128_drop_analysis.png) | “ram_nps4_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/ram_speed_check_20261128_drop_analysis.png`](docs/figures/ram_speed_check_20261128_drop_analysis.png) | “ram_speed_check_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`docs/figures/trigger_low_ram_20261125_sensor_curve.png`](docs/figures/trigger_low_ram_20261125_sensor_curve.png) | “trigger_low_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |

### TYAN 官方手册与接口定位

| 文件 | 用途 |
|---|---|
| [`docs/manual/page-34.png`](docs/manual/page-34.png) | TYAN 手册第 34 页：DIMM 槽位与内存通道位置示意。 |
| [`docs/manual/page-35.png`](docs/manual/page-35.png) | TYAN 手册第 35 页：推荐 DIMM 插法与内存配置说明。 |
| [`docs/manual/S8030_UG_v2.0b.pdf`](docs/manual/S8030_UG_v2.0b.pdf) | TYAN S8030 User Guide v2.0b 官方 156 页手册，包含板图、J38 前面板针脚、DIMM 插法、跳线和 BIOS 说明。 |
| [`docs/manual/board-layout-page-17.png`](docs/manual/board-layout-page-17.png) | 官方手册第 17 页板图：标出 J38（编号 8）、PCIe、DIMM、电源接口和其它跳线/连接器的相对位置。 |
| [`docs/manual/connectors-jumpers-page-18.png`](docs/manual/connectors-jumpers-page-18.png) | 官方手册第 18 页：连接器、槽位、LED 和 Jumper 名称对照表。 |
| [`docs/manual/j38-front-panel-page-19.png`](docs/manual/j38-front-panel-page-19.png) | 官方手册第 19 页：J38 2×12 前面板排针定义；Pin 11 与 Pin 13 分别为 FP_PWR_BTN_L 和 GND，可短接开机。 |

<!-- DOCS_SECTION_END -->

## 主要文档

- [正式逆向报告](work/s8030-bios-v404/report/2026-11-25_firmware-S8030GM2NE-memory-bandwidth-report.md)
- [2026-11-25 至 2026-12-19 后续实验综合结论](docs/hardware/S8030_后续实验综合结论_20261219.md)
- [结构化 Findings](work/s8030-bios-v404/report/FINDINGS.md)
- [调用与解决路径](work/s8030-bios-v404/report/PATHS.md)
- [证据图严格评审](work/s8030-bios-v404/report/case-review.md)
- [Evidence 目录](work/s8030-bios-v404/evidence/)
- [分析时间线](work/s8030-bios-v404/timeline.md)
- [流程图源文件](work/s8030-bios-v404/report/memory_bandwidth_control_flow.mmd)
- [TYAN S8030 User Guide v2.0b](docs/manual/S8030_UG_v2.0b.pdf)
- [J38 前面板针脚页](docs/manual/j38-front-panel-page-19.png)
- [主板连接器与跳线布局](docs/manual/board-layout-page-17.png)
- [脚本说明](scripts/README.md)

## 静态分析入口

以下命令从仓库根目录执行，均只读取 ROM 并写入本地输出目录：

```powershell
python work\s8030-bios-v404\notes\uefi_extract.py `
  s8030_bios_v4.04\8030V404.ROM `
  --out work\s8030-bios-v404\evidence\uefi_extract

python work\s8030-bios-v404\notes\uefi_decompress.py `
  work\s8030-bios-v404\evidence\uefi_extract `
  s8030_bios_v4.04\8030V404.ROM

python work\s8030-bios-v404\notes\extract_psp.py `
  s8030_bios_v4.04\8030V404.ROM `
  --out work\s8030-bios-v404\evidence\psp

python work\s8030-bios-v404\notes\extract_apcb.py `
  s8030_bios_v4.04\8030V404.ROM `
  --out work\s8030-bios-v404\evidence\apcb
```

IDA 静态分析需要 IDA Professional 9.4。相关脚本为
`notes/ida_survey.py`、`notes/ida_cbs_survey.py` 和
`notes/inspect_binary.py`。

## 运行期实验数据

关键运行期证据位于：

- `evidence/runtime_hsmp_20261125/`：HSMP 时钟/PROCHOT 实验和 72 GiB
  全通道 DF 计数实验。
- `evidence/runtime_nps2_20261125/`：NPS2 下 2/4/8/12 线程、
  满风扇测试和最佳配置回读。
- `evidence/telemetry/`：冷启动、热重启、不重启和 100 ms JC42
  温度记录。

实际复现需要兼容的 Ubuntu/AMD HSMP 访问、DF 性能计数器和
BMC Redfish 遥测。证据记录保留了原始命令；部分实验曾临时调整
BIOS 诊断选项，E-014 和 E-017 记录了恢复后的设置与独显输出回读。

## 数据与使用边界

- 仓库现以公开链接共享，包含厂商 BIOS 镜像和实验环境遥测，不授予
  任何再分发、商用或修改许可；BIOS 的权利仍归属原厂商。
- 仓库不包含登录密码、SSH 私钥或 API token。涉及本机密钥路径
  和在线 BMC/SSH 控制的编排脚本未收录；`scripts/` 只保留离线分析
  与基准程序源码。
- `完整对话导出`、`Key.txt`、`.secrets`、原始遥测流和第三方仓库也
  未纳入 `docs/`；`docs/INDEX.tsv` 只索引已经筛选的可审阅资料。
- 公开链接不等同于通用脱敏发布包。复用或再次分发前，应重新审查
  BIOS 再分发权限、序列号、MAC、Redfish 清单和实验室路径信息。
