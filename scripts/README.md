# 分析脚本

本目录收录与主报告直接相关的离线分析、统计和内存基准源码。

## 运行期统计

| 文件 | 用途 |
|---|---|
| `analyze_hsmp_clock_test.py` | 对齐 HSMP 时钟、PROCHOT、功耗与 RAM 带宽 |
| `analyze_span_test.py` | 分析 72 GiB 工作集下 DF 通道计数、HSMP 与 BMC 温度 |
| `analyze_nps2_thread_scaling.py` | 汇总 NPS2 下不同线程数的四通道带宽与掉档点 |
| `analyze_ram_run.py` | 通用 RAM 运行结果统计 |
| `compare_poweron_hotrestart.py` | 对比冷启动与热重启传感器/带宽时间线 |
| `compare_ram_states.py` | 对比两组 RAM 测试状态 |
| `replot_ram_jc42_test.py` | 重绘 JC42 不重启测试 |
| `replot_ram_4x32_2r4.py` | 重绘 4x32 GiB 2R4 测试 |
| `generate_repo_sha256.py` | 生成仓库根目录 `SHA256SUMS.txt` |

## 基准与采样源码

| 文件 | 用途 |
|---|---|
| `ram_bench.c` | 跨 NUMA 节点的多线程内存带宽基准 |
| `ram_speed_drop_test.c` | 检测离散带宽掉档并记录事件 |
| `poweron_ram_sensor_test.c` | 上电阶段传感器与带宽采样 |

部分脚本保留了原始工作站上的 `G:\7R13UbuntuSSH` 路径或固定输入
文件名，这是证据复现环境的一部分。移动到不同目录运行时需要修改
顶部 `ROOT`/`WORKDIR` 常量或按命令行参数传入对应文件。

涉及 BMC 密码、SSH 私钥路径和在线设备控制的编排脚本未纳入本
仓库。其输出已保存在 `work/s8030-bios-v404/evidence/`，并由对应
Evidence 记录给出原始命令和内容哈希。
