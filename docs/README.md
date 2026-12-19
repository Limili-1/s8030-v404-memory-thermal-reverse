# 文档与参考资料

本目录归档 TYAN S8030GM2NE V4.04 逆向、内存带宽和后续硬件/推理
实验期间形成的分析文档、实验总结、官方参考 PDF、曲线图和完整主板手册。

完整机器可读索引见 [INDEX.tsv](INDEX.tsv)。该索引包含相对路径、
类别、中文用途和文件 SHA-256。

未纳入本目录的内容包括：完整对话导出、`.secrets`、`Key.txt`、
原始 CSV/JSONL 遥测、可执行代码、第三方仓库和临时输出。原始证据可
在 `work/s8030-bios-v404/evidence/` 查看。

### 平台与硬件分析

| 文件 | 用途 |
|---|---|
| [`hardware/NPS2降速对比_温度墙_20261128.md`](hardware/NPS2降速对比_温度墙_20261128.md) | 记录 2026-11-28 NPS2 降速对比、温度墙位置和观察结论。 |
| [`hardware/NUMA_NPS_测速对比_20261128.md`](hardware/NUMA_NPS_测速对比_20261128.md) | 对比 2026-11-28 NUMA/NPS 模式下的内存拓扑、带宽与测速结果。 |
| [`hardware/S8030GM2NE_BIOS_V4.04_analysis.md`](hardware/S8030GM2NE_BIOS_V4.04_analysis.md) | 分析 TYAN S8030GM2NE V4.04 BIOS 的固件结构与内存控制线索。 |
| [`hardware/S8030_后续实验综合结论_20261219.md`](hardware/S8030_后续实验综合结论_20261219.md) | 汇总 2026-11-25 至 2026-12-19 的四/六通道内存、NPS、Memory Interleaving Size、ECC、温度阈值和 J38 接口结论，并修正早期结论的适用条件。 |
| [`hardware/three_round_evidence_brief.md`](hardware/three_round_evidence_brief.md) | 汇总三轮冷启动、热重启与不重启 RAM 降速实验的关键数据和证据。 |
| [`hardware/内存带宽_同类平台实测理论比率_20261126.md`](hardware/内存带宽_同类平台实测理论比率_20261126.md) | 比较同类平台实测内存带宽与理论带宽的比率。 |
| [`hardware/最新结论_20261205_BMC蜂鸣器报警.md`](hardware/最新结论_20261205_BMC蜂鸣器报警.md) | 记录 2026-12-05 “BMC蜂鸣器报警” 主题的阶段性实验结论与数据摘要。 |

### RAM 与 NPS 实验总结

| 文件 | 用途 |
|---|---|
| [`experiments/ram_2400_a0_3min_20261202_summary.md`](experiments/ram_2400_a0_3min_20261202_summary.md) | 记录 RAM 实验“ram_2400_a0_3min_20261202_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_30s_20261128_summary.md`](experiments/ram_30s_20261128_summary.md) | 记录 RAM 实验“ram_30s_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_4dr4_66_68c_20261126_summary.md`](experiments/ram_4dr4_66_68c_20261126_summary.md) | 记录 RAM 实验“ram_4dr4_66_68c_20261126_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_4x32_2r4_3min_20261126_summary.md`](experiments/ram_4x32_2r4_3min_20261126_summary.md) | 记录 RAM 实验“ram_4x32_2r4_3min_20261126_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_full_sensors_20261126_after_powercycle_summary.md`](experiments/ram_full_sensors_20261126_after_powercycle_summary.md) | 记录 RAM 实验“ram_full_sensors_20261126_after_powercycle_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_full_sensors_20261126_cross_test_analysis.md`](experiments/ram_full_sensors_20261126_cross_test_analysis.md) | 记录全传感器交叉测试的分析过程、温度曲线和结论。 |
| [`experiments/ram_full_sensors_20261126_summary.md`](experiments/ram_full_sensors_20261126_summary.md) | 记录 RAM 实验“ram_full_sensors_20261126_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_full_sensors_20261126_thermal_1800_summary.md`](experiments/ram_full_sensors_20261126_thermal_1800_summary.md) | 记录 RAM 实验“ram_full_sensors_20261126_thermal_1800_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_nps0_20261128_summary.md`](experiments/ram_nps0_20261128_summary.md) | 记录 RAM 实验“ram_nps0_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_nps1_20261128_summary.md`](experiments/ram_nps1_20261128_summary.md) | 记录 RAM 实验“ram_nps1_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_nps2_20261128_summary.md`](experiments/ram_nps2_20261128_summary.md) | 记录 RAM 实验“ram_nps2_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_nps2_after_nps0_final_20261128_summary.md`](experiments/ram_nps2_after_nps0_final_20261128_summary.md) | 记录 RAM 实验“ram_nps2_after_nps0_final_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_nps2_cold_final_20261128_summary.md`](experiments/ram_nps2_cold_final_20261128_summary.md) | 记录 RAM 实验“ram_nps2_cold_final_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_nps2_final_20261128_summary.md`](experiments/ram_nps2_final_20261128_summary.md) | 记录 RAM 实验“ram_nps2_final_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_nps4_20261128_summary.md`](experiments/ram_nps4_20261128_summary.md) | 记录 RAM 实验“ram_nps4_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/ram_speed_check_20261128_analysis.md`](experiments/ram_speed_check_20261128_analysis.md) | 详细分析 2026-11-28 RAM 速度复核测试的带宽、温度与降速行为。 |
| [`experiments/ram_speed_check_20261128_summary.md`](experiments/ram_speed_check_20261128_summary.md) | 记录 RAM 实验“ram_speed_check_20261128_summary”的带宽、温度、降速点、传感器和状态快照分析结果。 |
| [`experiments/最新结论_20261209_6x32GB六通道内存测速.md`](experiments/最新结论_20261209_6x32GB六通道内存测速.md) | 分析 A/B/C/E/F/G 六条 DIMM 下仅 3 个 DF 控制器承载流量、NPS2 微基准约 23.9 GB/s 的原因和插槽限制。 |
| [`experiments/最新结论_20261209_NPS1_4x32_EH_15秒峰值.md`](experiments/最新结论_20261209_NPS1_4x32_EH_15秒峰值.md) | 记录 2026-12-09 “NPS1 4x32 EH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`experiments/最新结论_20261209_NPS1_NPS2_6x32_ABEFGH_15秒峰值.md`](experiments/最新结论_20261209_NPS1_NPS2_6x32_ABEFGH_15秒峰值.md) | 对比 A/B/E/F/G/H 六条 DIMM 在 NPS1 与 NPS2 下的 15 秒峰值；NPS2 达到 47.266 GB/s。 |
| [`experiments/最新结论_20261209_NPS1_NPS2_NPS4_15秒峰值.md`](experiments/最新结论_20261209_NPS1_NPS2_NPS4_15秒峰值.md) | 对比 23.8 GB/s 低带宽六条布局下 NPS1/NPS2/NPS4 的差异，并记录 NPS4 未形成四域。 |
| [`experiments/最新结论_20261209_NPS2_4x32_EH_15秒峰值.md`](experiments/最新结论_20261209_NPS2_4x32_EH_15秒峰值.md) | 记录 2026-12-09 “NPS2 4x32 EH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`experiments/最新结论_20261209_NPS4_4x32_EH_15秒峰值.md`](experiments/最新结论_20261209_NPS4_4x32_EH_15秒峰值.md) | 记录 2026-12-09 “NPS4 4x32 EH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`experiments/最新结论_20261209_NPS4_6x32_ABEFGH_15秒峰值.md`](experiments/最新结论_20261209_NPS4_6x32_ABEFGH_15秒峰值.md) | 记录 2026-12-09 “NPS4 6x32 ABEFGH 15秒峰值” 主题的阶段性实验结论与数据摘要。 |
| [`experiments/最新结论_20261210_BIOS内存交织设置检查.md`](experiments/最新结论_20261210_BIOS内存交织设置检查.md) | 检查 NPS、Memory Interleaving、BankGroupSwap、ECC、TSME 等 BIOS 当前值与待应用值，并判断可调整方向。 |
| [`experiments/最新结论_20261210_NPS1_Interleave2KB_4KB_ACDEGH.md`](experiments/最新结论_20261210_NPS1_Interleave2KB_4KB_ACDEGH.md) | 记录 A/C/D/E/G/H 布局下 NPS1 固定 2KB/4KB 交织的带宽结果。 |
| [`experiments/最新结论_20261210_NPS1_全部内存交织粒度测速.md`](experiments/最新结论_20261210_NPS1_全部内存交织粒度测速.md) | 记录 A/C/D/E/G/H 布局下 Auto/4KB/2KB/512B/1KB/256B 全粒度测速；固定小粒度最高约 63.8 GB/s。 |
| [`experiments/最新结论_20261210_NPS2_6x32_ABEFGH_全线程带宽.md`](experiments/最新结论_20261210_NPS2_6x32_ABEFGH_全线程带宽.md) | 对比 NPS2 下 A/B/E/F/G/H 布局的 12 线程与 96 线程带宽，证明 SMT 全开没有提升。 |
| [`experiments/最新结论_20261210_NPS2_6x32_ACDEGH_15秒峰值.md`](experiments/最新结论_20261210_NPS2_6x32_ACDEGH_15秒峰值.md) | 记录 A/C/D/E/G/H 均衡 NUMA 容量布局在 NPS2 下仍只有约 23.9 GB/s，说明容量均衡不等于通道均衡。 |
| [`experiments/最新结论_20261210_NPS2_InterleaveAll_24t_36t.md`](experiments/最新结论_20261210_NPS2_InterleaveAll_24t_36t.md) | 验证 NPS2 下 numactl interleave=all 与 24/36 线程，结果低于默认 12 线程基线。 |
| [`experiments/最新结论_20261210_测速脚本NUMA覆盖检查.md`](experiments/最新结论_20261210_测速脚本NUMA覆盖检查.md) | 审计测速脚本的 NUMA 绑定、first-touch、线程分布、6 GiB 数组容量和节点权重覆盖边界。 |

### 计算与加速器研究

| 文件 | 用途 |
|---|---|
| [`compute/2080Ti_张量解锁可行性分析.md`](compute/2080Ti_张量解锁可行性分析.md) | 分析 RTX 2080 Ti 张量解锁的可行性、约束和风险。 |
| [`compute/2080Ti_张量解锁执行记录.md`](compute/2080Ti_张量解锁执行记录.md) | 记录 RTX 2080 Ti 张量解锁的执行步骤、结果和异常。 |
| [`compute/Q4推理_张量解锁检索_20261125.md`](compute/Q4推理_张量解锁检索_20261125.md) | 整理 Q4 推理与张量解锁相关的检索资料。 |
| [`compute/Strata-rdna3_RX7900XTX_文件选择分析_20261128.md`](compute/Strata-rdna3_RX7900XTX_文件选择分析_20261128.md) | 分析 Strata RDNA3 在 RX 7900 XTX 上的文件选择和适配内容。 |
| [`compute/Strata-rdna3_覆盖更新记录_20261202.md`](compute/Strata-rdna3_覆盖更新记录_20261202.md) | 记录 Strata RDNA3 覆盖更新的修改内容与验证结果。 |
| [`compute/最新结论_20261202_Strata官方主干复核.md`](compute/最新结论_20261202_Strata官方主干复核.md) | 记录 2026-12-02 “Strata官方主干复核” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261202_内存2400_Q4V2_MTP.md`](compute/最新结论_20261202_内存2400_Q4V2_MTP.md) | 记录 2026-12-02 “内存2400 Q4V2 MTP” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_2080Ti_Drex精度选择.md`](compute/最新结论_20261203_2080Ti_Drex精度选择.md) | 记录 2026-12-03 “2080Ti Drex精度选择” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_AMD_FP32转INT8能否超越2080Ti.md`](compute/最新结论_20261203_AMD_FP32转INT8能否超越2080Ti.md) | 记录 2026-12-03 “AMD FP32转INT8能否超越2080Ti” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_Gaudi2_Pearl理论算力预估.md`](compute/最新结论_20261203_Gaudi2_Pearl理论算力预估.md) | 记录 2026-12-03 “Gaudi2 Pearl理论算力预估” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_NaceAI_Drex权重大小.md`](compute/最新结论_20261203_NaceAI_Drex权重大小.md) | 记录 2026-12-03 “NaceAI Drex权重大小” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_Pearl_AMD光栅与算力差异.md`](compute/最新结论_20261203_Pearl_AMD光栅与算力差异.md) | 记录 2026-12-03 “Pearl AMD光栅与算力差异” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_Pearl矿工算力选择.md`](compute/最新结论_20261203_Pearl矿工算力选择.md) | 记录 2026-12-03 “Pearl矿工算力选择” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_Q4V2MTP_三并发解码速度.md`](compute/最新结论_20261203_Q4V2MTP_三并发解码速度.md) | 记录 2026-12-03 “Q4V2MTP 三并发解码速度” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_Strata_API已暴露.md`](compute/最新结论_20261203_Strata_API已暴露.md) | 记录 2026-12-03 “Strata API已暴露” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_Strata_API暴露能力.md`](compute/最新结论_20261203_Strata_API暴露能力.md) | 记录 2026-12-03 “Strata API暴露能力” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_桌面一键启动API.md`](compute/最新结论_20261203_桌面一键启动API.md) | 记录 2026-12-03 “桌面一键启动API” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_远端API调用已加载权重.md`](compute/最新结论_20261203_远端API调用已加载权重.md) | 记录 2026-12-03 “远端API调用已加载权重” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261203_远端DeepSeek权重检查.md`](compute/最新结论_20261203_远端DeepSeek权重检查.md) | 记录 2026-12-03 “远端DeepSeek权重检查” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261204_Strata_512K填充测试.md`](compute/最新结论_20261204_Strata_512K填充测试.md) | 记录 2026-12-04 “Strata 512K填充测试” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261204_Strata_512K小说测速与一键启动.md`](compute/最新结论_20261204_Strata_512K小说测速与一键启动.md) | 记录 2026-12-04 “Strata 512K小说测速与一键启动” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261205_2080Ti历史测速.md`](compute/最新结论_20261205_2080Ti历史测速.md) | 记录 2026-12-05 “2080Ti历史测速” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261205_Q4多轮优化测速对比.md`](compute/最新结论_20261205_Q4多轮优化测速对比.md) | 记录 2026-12-05 “Q4多轮优化测速对比” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261206_Qwen3.8优化架构加载.md`](compute/最新结论_20261206_Qwen3.8优化架构加载.md) | 记录 2026-12-06 “Qwen3.8优化架构加载” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261206_远端权重卸载.md`](compute/最新结论_20261206_远端权重卸载.md) | 记录 2026-12-06 “远端权重卸载” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261212_2080Ti离线交叉检查.md`](compute/最新结论_20261212_2080Ti离线交叉检查.md) | 记录 2026-12-12 “2080Ti离线交叉检查” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_2080Ti_PCIE_E不可枚举.md`](compute/最新结论_20261217_2080Ti_PCIE_E不可枚举.md) | 记录 2026-12-17 “2080Ti PCIE E不可枚举” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_2080Ti故障概率与检查优先级.md`](compute/最新结论_20261217_2080Ti故障概率与检查优先级.md) | 记录 2026-12-17 “2080Ti故障概率与检查优先级” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_2080Ti离线前负载操作记录.md`](compute/最新结论_20261217_2080Ti离线前负载操作记录.md) | 记录 2026-12-17 “2080Ti离线前负载操作记录” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_7900XTX_Qwen4开源推理框架分析.md`](compute/最新结论_20261217_7900XTX_Qwen4开源推理框架分析.md) | 记录 2026-12-17 “7900XTX Qwen4开源推理框架分析” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_CCSwitch_Crimson_Codex_TEST修复.md`](compute/最新结论_20261217_CCSwitch_Crimson_Codex_TEST修复.md) | 记录 2026-12-17 “CCSwitch Crimson Codex TEST修复” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_Crimson_262K_API.md`](compute/最新结论_20261217_Crimson_262K_API.md) | 记录 2026-12-17 “Crimson 262K API” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_Crimson_Qwen4_7900XTX加载测速.md`](compute/最新结论_20261217_Crimson_Qwen4_7900XTX加载测速.md) | 记录 2026-12-17 “Crimson Qwen4 7900XTX加载测速” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261217_Huihui_Qwen4_Abliterated_Crimson_262K.md`](compute/最新结论_20261217_Huihui_Qwen4_Abliterated_Crimson_262K.md) | 记录 2026-12-17 “Huihui Qwen4 Abliterated Crimson 262K” 主题的阶段性实验结论与数据摘要。 |
| [`compute/最新结论_20261218_Huihui_Qwen4_图像支持启用.md`](compute/最新结论_20261218_Huihui_Qwen4_图像支持启用.md) | 记录远端 Huihui Qwen4 UD-IQ4_XS 在 Crimson 262K 服务中启用 mmproj 图像投影器、图像缓存与 CC Switch 图像链路的结果。 |

### 综合结论

| 文件 | 用途 |
|---|---|
| [`overview/最新结论.md`](overview/最新结论.md) | 阶段性综合总览；具体结论应按日期结合后续单主题文档阅读。 |

### 官方参考资料

| 文件 | 用途 |
|---|---|
| [`references/amd_19h_software_optimization_56665.pdf`](references/amd_19h_software_optimization_56665.pdf) | AMD 官方 19h 系列处理器软件优化指南，供 BIOS、线程和内存性能分析参考。 |
| [`references/amd_epyc7003_dpdk_tuning_70569.pdf`](references/amd_epyc7003_dpdk_tuning_70569.pdf) | AMD EPYC 7003 DPDK 调优指南，供网络与内存通道性能分析参考。 |
| [`references/amd_epyc7003_software_optimization_56665.pdf`](references/amd_epyc7003_software_optimization_56665.pdf) | AMD EPYC 7003 软件优化指南，供核心、NUMA、内存和 I/O 调优参考。 |
| [`references/unsloth-qwen-benchmarks-hi.png`](references/unsloth-qwen-benchmarks-hi.png) | Qwen 推理性能基准高分辨率参考图。 |
| [`references/unsloth-qwen-benchmarks.png`](references/unsloth-qwen-benchmarks.png) | Qwen 推理性能基准参考图。 |

### 实验图表

| 文件 | 用途 |
|---|---|
| [`figures/cold5_startup_sensors.png`](figures/cold5_startup_sensors.png) | 冷启动阶段 BMC 传感器温度变化曲线。 |
| [`figures/cooled_latched_ram_20261125_sensor_curve.png`](figures/cooled_latched_ram_20261125_sensor_curve.png) | “cooled_latched_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |
| [`figures/current_state_ram_20261125_sensor_curve.png`](figures/current_state_ram_20261125_sensor_curve.png) | “current_state_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |
| [`figures/hotrestart_ram_sensor_curve.png`](figures/hotrestart_ram_sensor_curve.png) | 热重启 RAM 测速期间的传感器曲线图。 |
| [`figures/no_restart_ram_sensor_curve.png`](figures/no_restart_ram_sensor_curve.png) | 不重启 RAM 测试期间的传感器曲线图。 |
| [`figures/nps4_recovery_ram_20261125_sensor_curve.png`](figures/nps4_recovery_ram_20261125_sensor_curve.png) | “nps4_recovery_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |
| [`figures/poweron_ram_sensor_curve.png`](figures/poweron_ram_sensor_curve.png) | 上电 RAM 测速期间的传感器曲线图。 |
| [`figures/poweron_vs_hotrestart_curves.png`](figures/poweron_vs_hotrestart_curves.png) | 冷启动与热重启测试的传感器曲线对比图。 |
| [`figures/ram_2400_a0_3min_20261202_drop_analysis.png`](figures/ram_2400_a0_3min_20261202_drop_analysis.png) | “ram_2400_a0_3min_20261202_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_30s_20261128_drop_analysis.png`](figures/ram_30s_20261128_drop_analysis.png) | “ram_30s_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_4dr4_66_68c_20261126_speed_drop.png`](figures/ram_4dr4_66_68c_20261126_speed_drop.png) | 实验曲线或分析图，用于支持相应文档中的带宽与温度结论。 |
| [`figures/ram_4x32_2r4_3min_20261126_speed_drop.png`](figures/ram_4x32_2r4_3min_20261126_speed_drop.png) | 实验曲线或分析图，用于支持相应文档中的带宽与温度结论。 |
| [`figures/ram_full_sensors_20261126_after_powercycle_drop_analysis.png`](figures/ram_full_sensors_20261126_after_powercycle_drop_analysis.png) | “ram_full_sensors_20261126_after_powercycle_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_full_sensors_20261126_drop_analysis.png`](figures/ram_full_sensors_20261126_drop_analysis.png) | “ram_full_sensors_20261126_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_full_sensors_20261126_thermal_1800_drop_analysis.png`](figures/ram_full_sensors_20261126_thermal_1800_drop_analysis.png) | “ram_full_sensors_20261126_thermal_1800_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_jc42_speed_drop.png`](figures/ram_jc42_speed_drop.png) | JC42 DIMM 温度与 RAM 带宽降速点对应图。 |
| [`figures/ram_nps0_20261128_drop_analysis.png`](figures/ram_nps0_20261128_drop_analysis.png) | “ram_nps0_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_nps1_20261128_drop_analysis.png`](figures/ram_nps1_20261128_drop_analysis.png) | “ram_nps1_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_nps2_20261128_drop_analysis.png`](figures/ram_nps2_20261128_drop_analysis.png) | “ram_nps2_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_nps2_after_nps0_final_20261128_drop_analysis.png`](figures/ram_nps2_after_nps0_final_20261128_drop_analysis.png) | “ram_nps2_after_nps0_final_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_nps2_cold_final_20261128_drop_analysis.png`](figures/ram_nps2_cold_final_20261128_drop_analysis.png) | “ram_nps2_cold_final_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_nps2_final_20261128_drop_analysis.png`](figures/ram_nps2_final_20261128_drop_analysis.png) | “ram_nps2_final_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_nps4_20261128_drop_analysis.png`](figures/ram_nps4_20261128_drop_analysis.png) | “ram_nps4_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/ram_speed_check_20261128_drop_analysis.png`](figures/ram_speed_check_20261128_drop_analysis.png) | “ram_speed_check_20261128_drop_analysis”带宽掉落分析图，展示温度、时间与带宽的对应关系。 |
| [`figures/trigger_low_ram_20261125_sensor_curve.png`](figures/trigger_low_ram_20261125_sensor_curve.png) | “trigger_low_ram_20261125_sensor_curve”测试的温度与传感器时序曲线，用于核对降速时刻。 |

### TYAN 官方手册与接口定位

| 文件 | 用途 |
|---|---|
| [`manual/page-34.png`](manual/page-34.png) | TYAN 手册第 34 页：DIMM 槽位与内存通道位置示意。 |
| [`manual/page-35.png`](manual/page-35.png) | TYAN 手册第 35 页：推荐 DIMM 插法与内存配置说明。 |
| [`manual/S8030_UG_v2.0b.pdf`](manual/S8030_UG_v2.0b.pdf) | TYAN S8030 User Guide v2.0b 官方 156 页手册，包含板图、J38 前面板针脚、DIMM 插法、跳线和 BIOS 说明。 |
| [`manual/board-layout-page-17.png`](manual/board-layout-page-17.png) | 官方手册第 17 页板图：标出 J38（编号 8）、PCIe、DIMM、电源接口和其它跳线/连接器的相对位置。 |
| [`manual/connectors-jumpers-page-18.png`](manual/connectors-jumpers-page-18.png) | 官方手册第 18 页：连接器、槽位、LED 和 Jumper 名称对照表。 |
| [`manual/j38-front-panel-page-19.png`](manual/j38-front-panel-page-19.png) | 官方手册第 19 页：J38 2×12 前面板排针定义；Pin 11 与 Pin 13 分别为 FP_PWR_BTN_L 和 GND，可短接开机。 |
