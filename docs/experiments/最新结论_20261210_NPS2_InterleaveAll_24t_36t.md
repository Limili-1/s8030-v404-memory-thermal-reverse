# NPS2 强制跨节点交织内存测速

## 测试条件

- 内存：`6 × 32GB` ECC RDIMM，2400 MT/s
- 插槽：`A0/B0/E0/F0/G0/H0`
- BIOS：`NPS2`
- Linux NUMA：2 节点
- Node 0：`64253 MB`
- Node 1：`128987 MB`
- 命令策略：`numactl --interleave=all`
- OpenMP：`spread`
- 每档只运行 15 秒

## 结果

| 配置 | 峰值总带宽 | 峰值 Copy | 峰值 Triad | 中位数 |
|---|---:|---:|---:|---:|
| 12 threads，不加 numactl | **47.266 GB/s** | 18.906 GB/s | 28.360 GB/s | 47.230 GB/s |
| 24 threads，interleave=all | 44.490 GB/s | 17.796 GB/s | 26.694 GB/s | 44.354 GB/s |
| 36 threads，interleave=all | 44.704 GB/s | 17.881 GB/s | 26.822 GB/s | 44.457 GB/s |

相对 12 线程基线：

```text
24 threads: 44.490 / 47.266 - 1 = -5.87%
36 threads: 44.704 / 47.266 - 1 = -5.42%
```

## 100GB/s 验证

- 目标：超过 `100 GB/s`
- 实测最高：`44.704 GB/s`
- 差距：未达到目标，只有约目标的 `44.7%`

当前理论峰值为：

```text
6 × 2400 MT/s × 8 Byte = 115.2 GB/s
```

实测最高效率：

```text
44.704 / 115.2 ≈ 38.8%
```

## 分析

`numactl --interleave=all` 是等权跨节点交织，不会增加物理内存通道。
当前节点容量约为：

```text
Node 0 : Node 1 = 64GB : 129GB ≈ 1 : 2
```

等权交织会让两个节点各承担约 50% 的页，与容量比例不匹配，
并增加跨节点访问。在当前 6 条 DIMM 的 `2:4` 通道布局下，
这没有带来带宽提升。

结果说明：图中“使用 interleave=all 后 Triad 必然超过 100GB/s”
不是当前硬件配置的已验证事实，也没有在本次实测中复现。

## ECC

两档测试均为：

```text
ce_count=0
ue_count=0
ce_noinfo_count=0
ue_noinfo_count=0
```

## 原始数据

- `NPS2_6x32_ABEFGH_InterleaveAll_24t_15s_peak_20261209.json`
- `NPS2_6x32_ABEFGH_InterleaveAll_24t_15s_peak_20261209.csv`
- `NPS2_6x32_ABEFGH_InterleaveAll_36t_15s_peak_20261209.json`
- `NPS2_6x32_ABEFGH_InterleaveAll_36t_15s_peak_20261209.csv`
