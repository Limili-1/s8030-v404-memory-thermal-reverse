# S8030GM2NE V4.04 固件内存带宽控制逆向分析报告

> 分析日期：2026-11-25  
> 报告类型：逆向工程报告（`flavor = null`）  
> 样本：`8030V404.ROM`，33,554,432 bytes  
> SHA-256：`216552837334ed5140321c71e002e67337801da58ec382eef58d63d4b355f8aa`  
> 平台：TYAN S8030GM2NE，AMD EPYC 7R13 48-Core  
> 工具链：Python 3.12、IDA Professional 9.4、自定义 UEFI/APCB/IFR 解析脚本  
> 授权与范围：[scope.md](../scope.md)  
> 追加时间线：[timeline.md](../timeline.md)  
> 结构化发现：[FINDINGS.md](FINDINGS.md)  
> 调用路径：[PATHS.md](PATHS.md)  
> 流程图源：[memory_bandwidth_control_flow.mmd](memory_bandwidth_control_flow.mmd)  
> 证据图评审：[case-review.md](case-review.md)

## 1. 执行摘要与范围

| 项目 | 内容 |
|---|---|
| 授权依据 | 自有离线样本，`auth.status=granted` |
| 网络档 | `offline` |
| 分析对象 | `G:\7R13UbuntuSSH\s8030_bios_v4.04\8030V404.ROM` |
| 核心问题 | 66-68°C 附近的内存带宽阶跃是否由 BIOS 中可识别的热限逻辑造成 |
| 结论强度 | 运行期统一节流机制已确认；具体 UMC/ODTS 寄存器未闭环 |

1. V4.04 中不存在一个由 x86 UEFI 代码在 Linux 启动后持续执行的
   “66°C/67°C 内存带宽限制函数”。UEFI DXE 驱动只负责启动期配置、
   生成 SMU/APOB 数据并把运行策略交给 SMU、UMC、DF 和 PMU 固件。
2. 固件公开启用了两类足以造成大幅吞吐阶跃的机制：
   - DF/FCLK 动态 PState：`FEATURE_FCLK_DPM = 0x200`、
     `FEATURE_DF_CSTATES = 0x80000`。`SmuFixupPlatformConfigSP3`
     初始写入的 SMU feature mask 是 `0x06DAFFFF`，包含上述两位。
   - DIMM/UMC 热相关控制：`Dram Temp Controlled Refresh Enable`、
     `Odts Cmd Throt Enable/Cycle`、`Dram Double Refresh Rate`、
     `Mem Bus Freq Limit`。这些是 AMD 内存配置状态字段，实际控制位于
     ABL/UMC/PMU/APCB 配置链，不在普通 AMI Setup 页面直接暴露。
3. 三轮实测均为约 `23 GB/s -> 6.9 GB/s` 的离散状态切换，
   不是随温度线性下降。低带宽地板高度几乎完全一致：
   `6.946 / 6.966 / 6.947 GB/s`。
4. 冷启动和热重启的降速点集中在 A0/B0 `66-68°C`、Tctl/Tccd
   `65-66.5°C`，但 CPU 平均频率在阶跃前后仍约 `2.75-2.77 GHz`。
   因而不支持 CPU CCLK 热降频作为主因。
5. 第三轮不重启测试在 `18.657 s` 发生 `23.532 -> 7.132 GB/s`
   阶跃时，两路可读 JC42 仅 `57.75/57.25°C`，`max_alarm=0`。
   直到约 `44.7 s` 后 JC42 才短暂达到 `69.5/67.5°C` 并触发 max
   报警，而带宽早在此前已经落到地板。故“可读 JC42 的 66°C max”
   不是三轮共用的直接触发条件。
6. 当前最可信的主因方向是：
   - 高置信度：A0/B0 热状态触发主机级 UMC 内存命令节流；
   - 已排除：DF/FCLK 低 PState、MCLK 降频、CPU PROCHOT 和 CCLK 热降频；
   - 待闭环：该节流由 `Odts Cmd Throt` 还是另一种 UMC 总线限频寄存器产生；
   - 低概率：仅由 DRAM 温控刷新或双倍刷新引起 3.3 倍下跌。
7. 2026-11-25 追加的 HSMP 运行期实验直接测得：
   - 6 GiB 基准从 `23.504` 降至 `6.934 GB/s` 时，
     `FCLK/MCLK` 始终为 `1200/1200 MHz`，`PROCHOT=0`；
   - 72 GiB 工作集使 DF 通道 0/1/6/7 均承载主流量，但从
     `24.562` 降至 `8.712 GB/s` 时四条通道同步受限；
   - 降速点 A0/B0/E0/F0 为 `68/66/55/55°C`，E/F 并未过热；
   - 因而问题来源不是时钟/PState 切换，而是 A/B 热状态触发的
     主机级 UMC 命令吞吐限制，最符合 ODTS/内存命令节流路径。
8. 在 D0 损坏并保持忽略的前提下，`NPS4 -> NPS2` 加跨 NUMA 节点
   放置可把四健康通道带宽从约 `23.5` 提升到 `40.7-48.1 GB/s`。
   但当前机箱只有 `SYS_FAN_1` 可见，满速约 `1794-1932 RPM` 时
   A0/B0 仍到 `67-68°C` 后掉档，故稳定满四通道的前提是改善
   A0/B0 DIMM 风冷，而不是继续修改交织选项。

## 2. Evidence、Finding、Path 与时间线

### Evidence 索引

| E-id | 观察 | 固定产物 | 关联 Finding |
|---|---|---|---|
| E-001 | UEFI 顶层卷与直接模块提取 | `sha256:2d353b...d3eb7` | F-001 |
| E-002 | 11/11 LZMA 解压，新增 587 个模块 | `n/a` | F-001 |
| E-003 | PSP type `0x03` SMU 载荷 | `sha256:afcd14...be9fc7` | F-002 |
| E-004 | CBS DF PState HII/IFR 问题 328/329 | `sha256:da9c38...32c19` | F-002 |
| E-005 | DIMM 热状态、ODTS、总线限频字段 | `sha256:88ee24...e98df` | F-003 |
| E-006 | SMU feature mask `0x06DAFFFF` | `sha256:266fea...73981` | F-002 |
| E-007 | APCB token override 路径 | `sha256:ba7f13...8d825` | F-002, F-003 |
| E-008 | APCB v0x30 的 PSPG/MEMG 组 | `sha256:835e4c...63615` | F-001, F-003 |
| E-009 | 三轮温度与带宽派生摘要 | `sha256:848b5c...af80` | F-004, F-005, F-006 |
| E-010 | 冷/热启动 1 s 同步原始遥测 | `sha256:536229...7c209` | F-004, F-006 |
| E-011 | 不重启 100 ms JC42 原始遥测 | `sha256:49e5f6...aad8b` | F-005, F-006 |
| E-012 | HSMP 证明 FCLK/MCLK/PROCHOT 在降速前后不变 | `sha256:a1adf2...95e34` | F-007 |
| E-013 | 72 GiB 全通道测试显示 A/B 热触发四条通道同步降速 | `sha256:ec0717...586a9` | F-008, F-009 |
| E-014 | 诊断设置恢复、NPS4 保留、活动视频保持独显 | `sha256:b5159d...317d8` | F-007, F-008 |
| E-015 | NPS2 跨节点放置将四通道带宽提升到约 41-48 GB/s | `sha256:c22445...41109` | F-010, F-012 |
| E-016 | 满风扇仍由 A0/B0 温度触发四通道降速 | `sha256:c22445...41109` | F-011 |
| E-017 | 保留 NPS2、满风扇、D0 忽略和独显输出的最佳配置 | `sha256:822b82...afd1e` | F-010, F-011, F-012 |

完整字段、原始命令和 artifact hash 位于 [evidence](../evidence/) 下的
`E-001.md` 至 `E-017.md`。

### Finding 摘要

| F-id | 结论 | 状态 | 置信度 | Evidence |
|---|---|---|---|---|
| F-001 | 内存训练和拓扑在启动期由 APCB/ABL/UMC/PMU/APOB 共同固定 | validated | high | E-001, E-002, E-008 |
| F-002 | SP3 默认启用 DF/FCLK 动态 PState，且 APCB 可覆盖 | validated | medium | E-003, E-004, E-006, E-007 |
| F-003 | UMC/ODTS 存在足以造成大幅节流的配置面，当前值未知 | candidate | medium | E-005, E-007, E-008 |
| F-004 | 降速时 CCLK 平均频率未下降 | validated | high | E-009, E-010 |
| F-005 | 可读 JC42 的 66°C max 不是三轮共同触发点 | validated | high | E-009, E-011 |
| F-006 | 66-68°C 关联明显，但表现为迟滞后的离散状态切换 | validated | high | E-009, E-010, E-011 |
| F-007 | 降速期间 FCLK、MCLK 和 PROCHOT 保持不变 | validated | high | E-012, E-013 |
| F-008 | A/B 热触发主机级 UMC 吞吐限制，E/F 同步受限但未过热 | validated | high | E-013 |
| F-009 | 默认 6 GiB 工作集存在 A/B-only 流量偏置 | validated | high | E-013 |
| F-010 | NPS2 + 跨节点放置可启用全部四条健康通道 | validated | high | E-015, E-017 |
| F-011 | 剩余四通道上限来自 A0/B0 DIMM 风冷能力 | validated | high | E-016, E-017 |
| F-012 | A0/B0/E0/F0 是 D0 损坏条件下可行的四健康通道回退拓扑 | validated | high | E-015, E-017 |

### Path 摘要

- `P-001`，`callflow`：APCB/PEIM -> APOB/HOB -> `AmdMemSspSp3Dxe` 状态页。
- `P-002`，`callflow`：SMU feature/APCB 配置 -> DF/FCLK 或 UMC/PMU 运行态
  -> Linux 带宽平台。

### 时间线摘要

| 时间 | 阶段 | 结果 |
|---|---|---|
| 07:17-07:18 | UEFI 提取 | 8 个顶层卷，754 个索引模块 |
| 07:26 | PSP/SMU | 定位 `0x176900` SMU 载荷 |
| 07:28 | CBS HII | 定位 DF PState 两个对照选项 |
| 07:30-07:32 | SMU/APCB/DIMM | 确认 FCLK DPM、DF CState、ODTS 和总线限频控制面 |
| 07:33 | 热数据关联 | 三轮均落入约 7 GB/s 固定地板 |
| 07:41-07:47 | 评审与固化 | 11 条证据 hash 校验通过 |

## 3. 样本与结构

### UEFI 解析结果

- 顶层 UEFI Firmware Volume：8
- FFS 文件：199
- 直接提取 PE/TE：167
- LZMA 解压后新增 PE/TE：587
- 总索引模块：754
- 内存/热相关关键字命中：7503 条

关键 Milan 分支模块：

| 模块 | GUID | 作用 |
|---|---|---|
| `AmdMemSspSp3Pei` | `70f582f8-1d71-4480-a64e-9755f5a9e225` | 启动期内存初始化与 PMU training 状态 |
| `AmdMemTestExPei` | `60ac9815-473a-4fc5-8bc2-dfa13ebd1bc4` | 内存 BIST、UMC MCA、坏 DIMM 隔离 |
| `AmdFabricSspPei` | `fe72846d-6c19-4237-9052-9c693cf409e3` | DRAM region、交织和 Fabric 资源 |
| `AmdMbistSspPei` | `e79cc9da-1ed9-47b3-b95a-9c8fe9f2b333` | 内存 BIST |
| `AmdApcbDxeV3` | `4d3708a0-6d9b-47d3-ad87-e80c781bc0a7` | APCB token/group 读取 |
| `AmdMemSspSp3Dxe` | `8216d0cc-7f6e-46f1-982c-e6219d4ae066` | “AMD Mem Configuration Status” HII 状态页 |
| `CbsSetupDxeGN` | `0a4e59f8-2a6b-4c9f-b824-3ee92d89a702` | Milan CBS 选项和 Setup varstore |
| `SmuV11DxeGN` | `526f13b1-ebfa-4101-a2d7-82208877e1b7` | SMU feature mask、PPTable、DF/FCLK/LCLK 配置 |

### PSP / SMU 固件

PSP directory 位于 ROM `0x176000`。其中 type `0x03` 条目：

- ROM 偏移：`0x176900`
- 大小：`0x15540`
- SHA-256：`45e1df8a8c89fad73d9ddf2d7d1fb570c8dc9a3d627446ee4067e622403a1b8e`
- 架构：ARM Thumb/ARM 混合代码，包含 `SMUFW Version`

这确认 SMU 固件本体随 BIOS 一起发布。运行期的温度采样、PState
仲裁和部分电流/热限制属于该固件与 SoC 硬件，不属于 BIOS 的 x86
DXE 驱动持续控制。

## 内存控制链

```mermaid
flowchart TD
    A[APCB / CBS 配置] --> B[ABL 内存训练]
    B --> C[UMC / PMU / TSOD / ODTS]
    B --> D[DF / FCLK 拓扑与 PState]
    B --> E[APOB 训练结果]
    E --> F[UEFI 状态页]
    D --> G[SMU 运行期 PState 仲裁]
    C --> G
    H[Tctl / Tccd / PROCHOT / PPT / TDC / EDC] --> G
    G --> I[Linux 下可见的带宽状态]
    J[JC42 / BMC DIMM 温度] -. 仅部分传感器 .-> G
```

## 启动期内存训练逻辑

### APCB 镜像

主区发现的 APCB v0x30 镜像：

- 候选偏移：`0x1507000`
- 头部大小：`0x80`
- total size：`8447`
- 可见组：`PSPG`、`MEMG`
- SHA-256：`835e4c2a29ef2caef785ad88e1f5686fa50355b906cf6827d3e930f7e5063615`

更早备份区还有 `0x287000` 与 `0x50C000` 的 APCB 副本，二者
SHA-256 相同：

`97c5ad231d1765495d0453f39e311eab508f3c8585c94fd00a818997bbd7368f`

这说明固件内至少保留了主、备份 APCB 配置。APCB 的 `MEMG` 组参与
内存控制器、PHY、刷新、ODT/ODTS、时序和训练参数供给。

### Training 与 BIST

- `AmdMemSspSp3Pei` 中有 `Pmu Train Mode`、`Memory PMU revision`、
  `Move memory PMU training failure info from APOB to HOB` 等路径。
- `AmdMemTestExPei` 可记录 UMC MCA、执行 Memory Healing BIST、
  地址校验失败处理和坏 DIMM 隔离。
- `AmdFabricSspPei` 记录 System Interleave Mode、DRAM region、
  通道交织和地址范围。

训练和 BIST 决定启动时是否存在完整通道、实际内存速度和交织方式，
但训练完成后不会在 Linux 运行期间逐秒重新执行。

## 运行期 DF/FCLK 控制

### SmuV11DxeGN 的 feature mask

`sub_129C`（VA `0x129C`）调用 SMU feature-control 接口，写入：

```text
0x06DAFFFF
```

`sub_296C`（VA `0x296C`）的位定义包括：

| Bit | 功能 |
|---:|---|
| `0x8` | `FEATURE_THERMAL` |
| `0x20` | `FEATURE_EDC` |
| `0x80` | `FEATURE_PROCHOT` |
| `0x100` | `FEATURE_CCLK_DPM` |
| `0x200` | `FEATURE_FCLK_DPM` |
| `0x400` | `FEATURE_LCLK_DPM` |
| `0x80000` | `FEATURE_DF_CSTATES` |

`0x06DAFFFF` 同时置位 `FCLK_DPM` 与 `DF_CSTATES`。这表示至少在
SP3 默认 feature 路径中，Fabric 允许动态 PState/CState 转换。

之后 `sub_6BAC`（VA `0x6BAC`）还会用 APCB token 修改：

- `0x80000` DF CState 使能
- `0x400000` CPPC 相关位
- `0x8000000` Diagnostic 位
- `0x800` DLWM 位
- EDC 和 EDC platform limit
- LCLK DPM 位图

因此最终运行值可能被 APCB 覆盖，静态 BIOS 不能单独证明当前机器
最终选中了哪个 DF PState。

### DF PState Setup 选项

Milan `CbsSetupDxeGN` 的 HII/IFR 中：

| 项 | Question ID | VarStore Info | 选项 |
|---|---:|---:|---|
| DF PState Mode Select | 328 | `0x1E1` | Normal=0，Limit Highest=1，Limit All=2，Auto=255 |
| DF PState FClk Limit | 329 | `0x1E2` | 1600/1467/1333/1200/1067/933/800 MHz，Auto=255 |

IFR 位置：

- `DF PState Mode Select`：模块偏移 `0x120F0`
- `DF PState FClk Limit`：模块偏移 `0x12135`

`Normal` 允许 SMU 使用全部 DF PState。`Limit Highest` 只使用最高
DF PState，并把 FCLK 限制为用户选择的最高值。两者正好构成可以用
来判定“降速是否由 DF/FCLK 动态切换造成”的对照实验。

## DIMM 热相关控制

`AmdMemSspSp3Dxe` 的 “AMD Mem Configuration Status” 是只读状态页，
不是普通可编辑 Setup 页面。字符串 ID 与实际字段：

| HII String ID | 字段 |
|---:|---|
| 19 | Dimm Sensor Fine Grain Mode |
| 23 | Dram Temp Controlled Refresh Enable |
| 26 | Mem Bus Freq Limit |
| 28 | Dram Double Refresh Rate |
| 37 | Odts Cmd Throt Enable |
| 38 | Odts Cmd Throt Cycle |

页面的每个状态项实际为 4 字节：首字节为 Enabled/Disabled，
后续 16 位值以 `0x%04x` 显示。该模块通过 AMD memory status
protocol 获取由 ABL/APOB/UMC 初始化的数据，不再自行决定训练参数。

### 各机制对带宽的影响判断

| 机制 | 可能影响 | 与 3.3 倍降速的匹配度 | 置信度 |
|---|---|---|---|
| DRAM temperature-controlled refresh | 调整 refresh rate，通常只有几个百分点 | 低 | 中 |
| DRAM double refresh rate | 高温时刷新加倍，吞吐通常小幅下降 | 低 | 中 |
| DIMM fine-grain sensor | 改变传感器/阈值粒度，不直接产生节流 | 低，作为触发链一部分 | 中 |
| ODTS command throttle | 直接降低命令/数据访问节拍，可形成离散地板 | 中高 | 中 |
| Mem Bus Freq Limit | 直接限制内存总线频率，可产生大幅下降 | 高 | 中 |
| DF/FCLK DPM 低 PState | 直接压低 Fabric 通道吞吐，可产生大幅阶跃 | 高 | 中高 |
| CPU CCLK thermal throttle | 会同时降低 CPU MHz | 与实测频率不符 | 高排除 |
| JC42 max=66°C 直接触发 | 第三轮降速时 JC42 仅约 57.5°C | 三轮不成立 | 高排除 |

## 三轮带宽与温度关联

### 结果总表

| 轮次 | 高带宽 | 下降开始 | 完整低值 | 降速后中位数 |
|---|---:|---:|---:|---:|
| 冷启动 | 23.154 GB/s | 51.209 s / 16.445 GB/s | 61.754 s / 7.128 GB/s | 6.946 GB/s |
| 热重启 | 23.746 GB/s | 31.342 s / 7.131 GB/s | 同一采样点 | 6.966 GB/s |
| 不重启 100 ms | 23.533 GB/s | 16.137 s / 8.767 GB/s | 17.643 s / 7.132 GB/s | 6.947 GB/s |

低状态带宽地板在三次运行中只差约 `0.02 GB/s`。这种一致性更像
进入同一个硬件/Firmware PState，而不是随机热噪声或普通负载波动。

### 冷启动

下降开始附近：

- A0：约 67°C
- B0：65-66°C
- BMC Tctl：65°C
- Ubuntu Tctl：约 65.5°C
- Tccd1：约 65.3-65.6°C
- CPU 平均频率：约 2.76 GHz

完整低带宽后温度仍继续上升，但带宽没有再按温度比例下降。

### 热重启

- A0 在约 23 s 达到 66°C，26 s 达到 67°C。
- 31.342 s 带宽直接进入约 7.13 GB/s。
- 下降点 A0/B0 约 67/66°C，Tctl/Tccd1 约 66/66.4°C。
- CPU 平均频率仍约 2.76 GHz。

热启动更早降速，与“已有热基础 + 隐藏热状态/传感器”一致，但不构成
单一温度阈值的证明。

### 不重启测试

`ram_jc42_events.csv` 记录：

```text
benchmark_started:       0.000 s
speed_drop_detected:    18.657 s
baseline / value:       23.532 / 7.132 GB/s
```

在 `18.647 s` 最近采样：

- JC42 `0x18` input：`57.75°C`
- JC42 `0x1A` input：`57.25°C`
- 两路 `temp1_max`：`66.00°C`
- 两路 `temp1_max_alarm`：`0`
- 两路 `temp1_crit`：`80.00°C`

约 `44.747 s` 首次出现 JC42 的短时 `69.5/67.5°C`，max alarm 变为 1，
但此时低带宽状态已经持续约 26 s。

## 解释

### 为什么不是单纯的 DMIC/JC42 温度墙

第三轮明确排除了当前可读 JC42 的 `66°C max` 作为直接触发点。冷启动和
热重启的 A0/B0 与 JC42 走热速度不同，可读传感器不能代表所有 DIMM
内部 TSOD，也不能代表 UMC/Fabric 内部遥测。

### 为什么不是 CPU 热降频

降速前后 CPU 平均频率基本保持 2.75-2.77 GHz。若 CCLK 从 3.45 GHz
热降到约 1 GHz，`cpu_freq_mhz.avg` 会同步出现明显下降；数据没有这种
变化。

### 为什么更像离散 PState/UMC 保护

- 带宽不是平滑下降，而是从高平台经很短的过渡落到稳定地板。
- 冷、热和不重启三轮地板几乎相同。
- 降速后继续升温也不恢复，说明存在迟滞或锁存状态。
- 固件中同时存在 DF/FCLK DPM 和 ODTS/Mem Bus Freq Limit 两类可直接
  产生低吞吐状态的控制面。

## 追加运行期时钟与全通道实验

为区分 DF/FCLK PState、MCLK 降频和 UMC 命令节流，临时把
`CbsCmnGnbSMUHsmpSupport` 从 `Auto` 改为 `Enabled`，通过 HSMP
协议 v2 读取运行期时钟，实验后恢复 `Auto`。未更换 BIOS 镜像；
最终回读确认 `OBDEV5022=External`，活动视频仍为独显（E-014）。

### 小幅工作集（3 x 2 GiB）

| 指标 | 高带宽阶段 | 低带宽阶段 |
|---|---:|---:|
| 应用带宽中位数 | 23.504 GB/s | 6.934 GB/s |
| FCLK | 1200 MHz | 1200 MHz |
| MCLK | 1200 MHz | 1200 MHz |
| CCLK throttle limit | 3450 MHz | 3450 MHz |
| PROCHOT | 0 | 0 |
| HSMP DDR 利用率 | 33 Gbps / 44% | 10 Gbps / 13% |
| 封装功耗中位数 | 84.563 W | 79.557 W |

时钟、PROCHOT 和 CCLK 上限均未变化，而 HSMP 自己报告的内存吞吐
下降约 3.3 倍。这说明限流发生在内存命令/调度层，不是 DF/FCLK
降 PState，也不是 CPU CCLK 热降频。

### 72 GiB 全通道工作集

将三个数组扩展到每个 24 GiB，使 DF 通道 0、1、6、7 均进入高流量：

| 状态 | 应用带宽 | A0/B0 | E0/F0 | FCLK/MCLK | PROCHOT |
|---|---:|---:|---:|---:|---:|
| 高平台 | 24.562 GB/s | 62/60°C | 53/52°C | 1200/1200 MHz | 0 |
| 过渡点 | 15.129 GB/s | 68/66°C | 55/55°C | 1200/1200 MHz | 0 |
| 低平台 | 8.712 GB/s | 73.5/71.0°C | 58.5/58.0°C | 1200/1200 MHz | 0 |

DF 计数在高平台和过渡点均显示四条已装通道同时有主流量：

- 过渡点：ch0 `1.60e8`、ch1 `1.60e8`、ch6 `1.23e8`、
  ch7 `1.23e8` beats/s；
- 低平台：ch0/ch1 约 `7.40e7` beats/s，ch6/ch7 降到约
  `0.85e6` beats/s；
- ch2-ch5 对应空槽，全程为 0。

因此低带宽不是某一通道掉线或只有 A/B 被限速，而是四条已装通道
同步进入低吞吐状态。触发时 A/B 已到 68/66°C，而 E/F 只有
55/55°C。高置信度结论是：A/B 的热状态通过主机级 UMC 热控路径
拉低所有内存通道；E/F 不是本次触发的温度来源。

默认 6 GiB 测试只覆盖 A/B 所在的低地址交织区，因而会更快、更
集中地加热 A/B。这个测试方法放大了故障，但 72 GiB 全通道测试仍
复现了 A/B 先触发的统一降速，所以问题不只是在测试缓存大小。

HSMP 协议 v2 支持时钟、功耗、PROCHOT 和 DDR 利用率读取，但
`GET_TEMP_MONITOR` 返回 I/O error，DIMM 温区查询也未返回有效
地址，metric table 消息不支持。精确的 `Odts Cmd Throt Cycle`
和 `Mem Bus Freq Limit` 运行时值仍未取得。

## D0 损坏条件下的四通道解决方案

约束是 CPU D0 通道损坏并保持忽略。因此不能再按主板手册的四 DIMM
推荐槽 `C0/D0/G0/H0` 操作。当前 `A0/B0/E0/F0` 实测可以同时驱动
DF 通道 0/1/6/7，是可用的四健康通道拓扑（E-015）。

### 关键设置差异

| 项目 | 原状态 | 可脱离约 23.5 GB/s 限制的配置 |
|---|---|---|
| `NUMA nodes per socket` | `NPS4` | `NPS2` |
| `Memory interleaving` | `Auto` | `Auto` |
| `Memory interleaving size` | `Auto` | `Auto` |
| `ACPI SRAT L3 Cache As NUMA Domain` | `Auto` | `Auto` |
| `Fan Speed Control` | `Manual` | `Full Speed` |
| 工作负载放置 | 单节点/默认首触 | 跨两个 NUMA 节点 |
| D0 | 损坏，忽略 | 继续忽略 |

`NPS1` 和手动 `256 Bytes` 交织在 D0 缺失拓扑下仍只走 A/B，
带宽维持约 `23.3 GB/s`。真正改变的是 `NPS4 -> NPS2`，它使 Linux
暴露两个约 64 GB 的内存域，跨域分配后四条健康通道同时工作。

### 实测结果

| 线程数 | 四通道高平台 | 首次掉档时间 | 热保护后平台 |
|---:|---:|---:|---:|
| 2 | 40.657 GB/s | 93.47 s | 17.154 GB/s |
| 4 | 48.066 GB/s | 58.74 s | 16.792 GB/s |
| 8 | 47.911 GB/s | 51.14 s | 15.971 GB/s |
| 12 | 47.450 GB/s | 46.07 s | 15.130 GB/s |

所有高平台样本中 ch0/ch1/ch6/ch7 都有约 `2.2e8-2.6e8`
beats/s 的主流量。说明 NPS2 方案确实让设备脱离“只走 A/B”的
约 23.5 GB/s 限制，并达到约两倍聚合带宽。

### 为什么仍不能称“稳定跑满”

即使 `Fan Speed Control=Full Speed`，所有线程数最终仍在
A0/B0 `67-68/64-65°C` 时掉档；当时 CPU Tctl 只有 `58-59°C`，
E0/F0 为 `59-60°C`。降低线程数只延后掉档，没有改变触发温度或
低平台，因此剩余问题明确是 A0/B0 DIMM 风冷能力，不是 NPS、交织、
CCLK、FCLK/MCLK 或线程调度。

### 需要改善的散热部位

1. 优先改善 A0/B0 两条 DIMM 的前后向气流，其次覆盖 E0/F0。当前
   CPU Tctl 明显低于 DIMM，CPU 散热器不是第一瓶颈。
2. BMC 只显示 `SYS_FAN_1` 为 Present，其他风扇/风扇位均为 Absent。
   满速时 `SYS_FAN_1` 约 `1794-1932 RPM`，仍不足。应补齐机箱风扇墙、
   确认方向正确，并使用适合高阻抗 DIMM 区的高静压风扇。
3. 检查导风罩、空 PCIe 挡板、机箱上盖和滤网，避免热风回流经过
   A/B DIMM 区。
4. 当前 `MB_Air_Inlet` 为 `41-43°C`，偏高。建议把进风降到约
   `35-38°C`，并在四通道满载时把 A0/B0 控制在 `64°C` 以下。
5. 在完成散热改善前，不应通过关闭 ODTS/热保护来追求满速，否则会
   用内存可靠性换短期吞吐。

### 系统侧放置方法

需要跨两个节点分配工作集，例如：

```bash
numactl --interleave=all <application>
```

或让两个工作进程分别绑定：

- node 0：`0-23,48-71`
- node 1：`24-47,72-95`

OpenMP 程序使用 `OMP_PROC_BIND=spread` 和
`OMP_PLACES=cores`。仅修改 NPS2 而不跨节点放置，仍可能只得到
单节点约 23 GB/s 的行为。

## 建议的判定实验

1. **锁定最高 DF PState（当前已由 HSMP 时钟证据降权）**
   - `DF PState Mode Select = Limit Highest`
   - `DF PState FClk Limit = 1600 MHz`
   - 使用同一 RAM benchmark 和同一环境重复。
   - 若 7 GB/s 地板消失，优先判定 DF/FCLK 动态 PState。
   - 若仍出现，转查 UMC/ODTS/隐藏 TSOD。

2. **读取只读内存状态页**
   - 记录 `AMD Mem Configuration Status` 中的：
     - `Dimm Sensor Fine Grain Mode`
     - `Dram Temp Controlled Refresh Enable`
     - `Mem Bus Freq Limit`
     - `Dram Double Refresh Rate`
     - `Odts Cmd Throt Enable`
     - `Odts Cmd Throt Cycle`
   - 这些值能区分 APCB 是否启用了命令节流或内存总线限频。

3. **读取 Fabric/UMC 遥测**
   - 优先通过 HSMP、SMU mailbox 或 BMC 专用遥测取得 MCLK/UCLK/FCLK、
     PState、UMC 温度和 ODTS 状态。
   - 仅有 JC42 和 Tctl 无法完成根因闭环。

4. **保持 CPU 负载与频率不变**
   - 固定 governor、禁用 Boost，再比较降速是否仍发生。
   - 若固定 2.65 GHz 后仍有同样阶跃，可进一步排除 CCLK 侧。

## 限制与置信度

- HSMP 已直接排除 FCLK/MCLK PState 降频、CPU PROCHOT 和 CCLK 热降频；
  剩余不确定性集中在 UMC 内部究竟使用 ODTS 命令占空比还是另一总线限频字段。
- HSMP 协议 v2 不支持本平台的温度监控和 metric table 查询，因此无法直接
  读取 `Odts Cmd Throt Enable/Cycle` 的运行时值或内部 TSOD 温度。
- 72 GiB 测试已证明四条已装通道同时受限，但未能从寄存器层面区分
  “全局命令节流”与“同一控制广播到四个 UMC”的实现细节。

- 已确认模块、GUID、HII 选项、SMU feature mask 和 APCB/SMU 镜像结构。
- 未对 ARM SMU 固件完成全量函数级反编译，因此无法直接从代码给出
  66/67°C 的内部常数。
- 当前 BIOS Setup varstore 的运行时值未从远端 EFI 变量中读取，因此
  `DF PState Mode Select`、`Odts Cmd Throt` 的当前最终值仍未知。
- 三轮实测一致性很高，但温度与降速属于相关关系；把“66-68°C”
  直接认定为唯一阈值仍证据不足。
