# 最新结论：Intel Gaudi2 的 Pearl 理论算力预估（2026-12-03）

## 结论

如果“理论算力”只看大型矩阵单元：

- Gaudi2 原始 BF16 峰值：约 `432 TFLOPS`
- Gaudi2 原始 FP8 峰值：约 `865 TFLOPS`
- 明显高于 2080 Ti 和 7900 XTX 的消费级矩阵规格

但对于当前 Pearl 主网：

- Gaudi2 **不能直接使用其高吞吐 MME 执行 INT8 PearlHash**。
- 当前没有 Gaudi2 Pearl 矿工。
- 没有经过 Pear 网络接受的设备/证明路径。
- 因此当前可提交有效 share 的算力是 `0 TH/s`，不是“低一点”而已。

如果把“Gaudi2 MME 跑 BF16/FP8”作为研究性路径，并在相同归一化效率下
与 2080 Ti 的 `102.1 TH/s` 对比，则大致预估为：

| 假设路径 | 相对 2080 Ti 矩阵吞吐 | Pearl 等效预估 |
|---|---:|---:|
| BF16 精确模拟 INT8 | 432 / 227.7 = 1.90x | 约 `194 TH/s` |
| FP8 原生路径 | 865 / 227.7 = 3.80x | 约 `388 TH/s` |

这些是“理想同效率”的等效估算，不是现有 Gaudi2 实机成绩。

## Gaudi2 架构

公开架构参数：

- 7 nm。
- 24 个 Tensor Processor Cores（TPC）。
- 2 个 Matrix Multiplication Engines（MME）。
- 96 GB HBM2E。
- 约 2.45 TB/s HBM 带宽。
- 24 个集成 100 GbE 端口。
- 板卡功耗约 600 W。
- BF16 矩阵峰值约 `432 TFLOPS`。
- FP8 矩阵峰值约 `865 TFLOPS`。
- TPC 另提供约 `11 TFLOPS` BF16 向量算力。

高吞吐几乎全部来自 2 个 MME，而不是 24 个 TPC。

## 最关键的精度问题

当前 PearlHash 主要使用 INT8 小矩阵：

`2 x 64 = 128 cells`

然后进行 transcript fold、BLAKE3 和 STARK 证明。

Gaudi2 MME 的公开数据类型是：

- FP32
- TF32
- FP16
- BF16
- FP8

它没有公开的 INT8 MME 峰值。INT8 可以由 TPC 执行，但 24 个 TPC
的总 BF16 吞吐只有约 11 TFLOPS，不能把 432/865 TFLOPS 直接套到
TPC INT8 路径上。

因此当前 INT8 PearlHash 只有三种可能实现：

1. 在 24 个 TPC 上做 INT8：没有 MME 优势，且无公开基准。
2. 将 INT8 值无损映射为 BF16，再交给 MME；需要验证乘法、FP32 累加、
   reduction 顺序及证明接受性。
3. 等待网络正式接受 FP8 certificate-v4；但这不是当前公开主网通用路径。

## BF16 等效估算

2080 Ti 的公开 INT8 Matrix 峰值为 `227.7 TOPS`。

若把 TOPS 和 TFLOPS 都按一次乘加包含两次操作来比较：

`432 / 227.7 = 1.897`

以 2080 Ti 实测 `102.1 TH/s` 为效率基准：

`102.1 × 1.897 = 193.7 TH/s`

所以 Gaudi2 如果能把 BF16 MME 路径做到与 2080 Ti Pearl 内核相同的
归一化利用效率，可预期约 `180-200 TH/s`。

但这是乐观条件，因为它假设：

- 2x64 小矩阵能高效打包进 MME。
- INT8→BF16 的转换不进入关键路径。
- MME 输出能直接喂给 fold/BLAKE3。
- 证明和 share 编码不会成为新瓶颈。
- verifier 接受这条计算路径。

MME 对大矩阵更高效。Pearl 的大量小 tile、结果归并和 transcript 操作
可能让 Gaudi2 很难达到 2080 Ti 那种归一化有效利用率。

## FP8 等效估算

若未来 Pearl 正式支持 FP8，并且 Gaudi2 被加入证明设备路径：

`865 / 227.7 = 3.799`

以 2080 Ti 为效率基准：

`102.1 × 3.799 = 387.9 TH/s`

因此 FP8 路径的乐观等效预估约为 `350-400 TH/s`。

但当前状态不支持直接这样部署：

- Pearl 的 FP8 certificate-v4 是独立 fork。
- 当前公开 job 只发给白名单 H100/B200 设备。
- 当前 Spark 主网不向该路径生成常规 jobs。
- Gaudi2 不在公开白名单中。
- 没有现成 Gaudi2 Pearl kernel 或矿工。

所以不能把 `388 TH/s` 当作当前可挖算力。

## TPC-only 路径

如果只能在 TPC 上执行 INT8：

- 无法调用 Gaudi2 最主要的双 MME 峰值。
- 24 个 TPC 的 BF16 总峰值只有约 11 TFLOPS。
- INT8 峰值没有公开规格。
- Gaudi2 TPC 使用 VLIW、专用指令和 SynapseAI/TPC-C 编程模型，
  不是 CUDA/OpenCL。
- Pearl 的 BLAKE3、fold、证明和结果布局还需要另行移植。

这条路径很可能达不到 2080 Ti 的 102.1 TH/s，也不适合作为第一实现方案。

## 软件生态限制

现有 Pearl 矿工支持：

- CUDA
- AMD OpenCL/ROCm
- 少量 CPU

Gaudi2 需要：

- SynapseAI graph compiler。
- TPC-C 自定义 kernel。
- MME 大矩阵批次布局。
- HBM 与 host 之间的输入/输出搬运。
- Pearl transcript、BLAKE3、STARK 证明实现。
- 自定义 stratum 客户端和 share verifier。

这不是把 CUDA kernel“重编译”一次就能完成的工作。

## 现实预估

按当前情况分三层：

| 场景 | 预估 Pearl 算力 |
|---|---:|
| 当前主网、现成软件 | `0 accepted TH/s` |
| 仅 TPC INT8 实验性移植 | 很可能低于 2080 Ti；无可靠数值 |
| BF16 MME、同效率模拟 INT8 | 约 `180-200 TH/s` |
| 网络正式接受 FP8、成熟 MME 内核 | 约 `350-400 TH/s` |

因此：

- 纯矩阵算力：Gaudi2 理论上远高。
- 当前 Pearl 可挖算力：Gaudi2 暂为 0。
- 现实可研究的 BF16 路线：约 `190 TH/s`。
- 协议与软件都开放后的 FP8 上限预估：约 `390 TH/s`。

## 最终判断

Gaudi2 有潜力在 Pearl 上超过 2080 Ti 和 7900 XTX，但前提不是“把现有
INT8 代码跑起来”，而是“把 Pearl 工作负载重构为能在 MME 上高效执行，
并且网络 verifier 接受该路径”。

当前最可信的工程预估是：

- **BF16 精确模拟：约 190 TH/s**
- **未来 FP8 路径：约 390 TH/s**
- **当前现成可用：0 TH/s**

## 来源

- Intel Gaudi2 产品页：
  <https://habana.ai/products/gaudi2/>
- Gaudi2 微架构论文：
  <https://arxiv.org/abs/2307.04622>
- Pearl FP8 fork：
  <https://github.com/naver/pearl-fp8-fork>
- Pearl FP8 主网限制与技术分析：
  <https://docs.pearlresearch.ai/blog/pearl-v4-fork>
- PearlHash 技术说明：
  <https://pearlcodex.com/technical/mining/>

