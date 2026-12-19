# NPS1 下 2KB/4KB 内存交织粒度测速

## 当前配置

- CPU：AMD EPYC 7R13
- 内存：6 × 32GB DDR4 ECC RDIMM
- 已插槽：`A0/C0/D0/E0/G0/H0`
- 空槽：`B0/F0`
- 全部速率：2400 MT/s
- BIOS NPS：`NPS1`
- Linux NUMA 节点：`1`
- Node 0：`193048 MB`
- OpenMP：12 threads，spread，cores
- 每档只测试 15 秒

## 结果

| NPS | Memory Interleaving Size | 峰值总带宽 | 峰值 Copy | 峰值 Triad | 中位数 |
|---|---|---:|---:|---:|---:|
| NPS1 | Auto | 23.924 GB/s | 9.569 GB/s | 14.354 GB/s | 23.919 GB/s |
| NPS1 | **2 KB** | **63.587 GB/s** | 25.435 GB/s | 38.152 GB/s | 63.476 GB/s |
| NPS1 | 4 KB | 61.073 GB/s | 24.429 GB/s | 36.644 GB/s | 61.029 GB/s |

2KB 相对 4KB：

```text
63.587 / 61.073 - 1 = +4.12%
```

2KB 相对 NPS1/Auto：

```text
63.587 / 23.924 - 1 = +165.79%
```

理论六通道带宽：

```text
6 × 2400 MT/s × 8 Byte = 115.2 GB/s
```

2KB 实测效率：

```text
63.587 / 115.2 = 55.20%
```

## 结论

- NPS1 下交织粒度为 `Auto` 时性能明显偏低。
- 固定 `2 KB` 或 `4 KB` 后带宽提升超过一倍。
- `2 KB` 是两档中更优设置，峰值比 `4 KB` 高约 4.12%。
- 当前 BIOS 实际保持：`NPS1 + Memory Interleaving Size 4KB`。
- 实测最优：`NPS1 + Memory Interleaving Size 2KB`。

如需生产使用，建议将最终设置切换为实测最优的 `2 KB`。

## ECC

两档测试均为：

```text
ce_count=0
ue_count=0
ce_noinfo_count=0
ue_noinfo_count=0
```

## 原始数据

- `NPS1_6x32_ACDEGH_Interleave2KB_15s_peak_20261209.json`
- `NPS1_6x32_ACDEGH_Interleave2KB_15s_peak_20261209.csv`
- `NPS1_6x32_ACDEGH_Interleave4KB_15s_peak_20261209.json`
- `NPS1_6x32_ACDEGH_Interleave4KB_15s_peak_20261209.csv`
- `bios_NPS1_Interleave_2KB_20261210_203417.json`
- `bios_NPS1_Interleave_4KB_20261210_204207.json`
- `bmc_memory_6x32_ACDEGH_NPS1_4KB_20261210.json`
