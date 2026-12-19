# Strata-rdna3 与 RX 7900 XTX 文件选择分析

日期：2026-11-28

## 结论

当前选择在**硬件架构**和**模型量化文件**上是正确的：

- RX 7900 XTX 属于 RDNA3 `gfx1100`，应使用 HIP/RDNA3 版本，不能使用 CUDA 版本。
- 当前运行的 `Strata-rdna3/engine/strata` 是 HIP 构建，目标架构为
  `gfx1100`，并启用了 Q4 必需的 `STRATA_MMQ_KQUANTS=ON`。
- 当前 Qwen3.8 四片 UD-Q4_K_XL GGUF 的 SHA-256 与项目
  `rdna3/SHA256SUMS` 完全一致。传入第一片作为 `--native` 是该引擎读取
  四片 GGUF 的正常方式。
- Q4_K_XL 是项目明确测试过的三种主要模型之一。它比 IQ3_S / UD-IQ4_XS
  更重但质量更高；当前 24GB VRAM + 128GB RAM 可以运行。

但当前不是**最新上游 main 的正式复现状态**：

- 本地 checkout：`6c2cd28b96c36b9acba87b4a54829ac5562d1a7c`
  （2026-11-20）
- GitHub 远端 main：`0c3df0ef9e9cee9031920c5ec4aa16e13e6fdbfd`
  （2026-11-26）
- 当前源码比远端 main 落后 22 个提交。
- 当前正在运行的源码构建为 engine `0.1.49.1`，因此不包含最新 main 中的
  planner/checkpoint/crash-fix 提交。

因此准确表述是：**文件类型选对了，但运行版本不是最新 main。**

## 项目介绍要点

该仓库是 `Niko1221/Strata` 的 RDNA3 分支，明确面向 RX 7900 XTX
`gfx1100`。README 说明该项目没有发布 tag，正确方式是构建 `main`，而不是
把某个 GitHub release 包视为这个 fork 的正式版本。

项目针对 gfx1100 增加或调优了：

- HIP WMMA prompt attention 和 QSA selection。
- Q4_K/Q5_K/Q6_K GEMV、K-quant MMQ prompt kernel。
- CPU + GPU expert 分配和 adaptive expert cache。
- MTP draft head、KV streaming 和长上下文图捕获。
- 单卡 UD-Q4_K_XL 配置。

项目给出的单卡 Q4_K_XL 参考数据为 32K prefill 约 `3,613 tok/s`，
English prose decode 约 `78.3 tok/s`，Python decode 约 `95.6 tok/s`。
这些数据使用 MTP、Lex 9950X3D2、DDR5-6000 和项目的标准基准 prompt，
不能直接与本机“MTP Off + 中文小说 + EPYC 7R13 + DDR4-2133”的
`43.2 tok/s` 对比。

## 当前运行文件核对

### GPU 与引擎

| 项目 | 当前值 | 判断 |
|---|---|---|
| GPU | AMD Radeon RX 7900 XTX | 正确 |
| 架构 | `gfx1100` | 正确 |
| 后端 | HIP | 正确 |
| 引擎 | `Strata-rdna3/engine/strata` | 正确框架 |
| CMake arch | `gfx1100` | 正确 |
| MMQ K-quants | `ON` | Q4 需要 |
| Engine | `0.1.49.1` | 可用，但不是最新 main |

仓库还安装了硬件匹配的预构建组件：

```text
0.1.66-linux-x86_64-hip-rx7900
```

其 `BUILD.json` 标明 `variant=rx7900`、架构
`gfx1100/gfx1101/gfx1102`，从硬件兼容性看也是正确的 RX7900 文件。
但 fork README 明确要求从 main 构建，因此不能仅因版本号 0.1.66 大于
0.1.49.1 就断定该预构建文件包含本 fork 的最新优化。当前服务继续使用
从 fork 源码构建的 `engine/strata` 是合理的。

### 模型文件

当前四片文件及仓库期望的 SHA-256：

```text
4448186216b3af4cc558bbce2c3213f01608f8f8b2e5267a9767971dd3ec8082  shard 1
3f342f1c1580473f1ee94ddd5b28206e8c07a70fa1a366f59d1d6c922919a6c9  shard 2
56758f40269cad5cd9b0d3d6fbae0f40f6d5be6de49e4ab392dbe83157d9cbd3  shard 3
753bda48b98ba4f1636134a90a967de1b2d3908a236c026e464777342e53510a  shard 4
```

四片全部匹配 `rdna3/SHA256SUMS`。外层目录带
`Huihui-Qwen3.8-Flash-Next-abliterated-v2` 名称，但文件内容确实与仓库
验证的标准 UD-Q4_K_XL 四片一致。

当前 pack 的 `index.txt` 和 `dense.bin` 在两份数据目录中哈希一致：

```text
index.txt  cfc07e91c4d9b8e8c999fd1f70fa364e584748e70fa377b30e0fc85426f52711
dense.bin  f53174059b262ed342b82e143af62056081948ef5e5f1903a1a70eeb73fa4a23
```

## 目录与启动方式差异

项目标准复现脚本 `rdna3/run.py` 期望如下布局：

```text
D/models/unsloth-UD-Q4_K_XL/
D/packs/unsloth-ud-q4_k_xl/
D/mtp/rt/
```

当前 `Strata-rdna3-data` 是空目录，实际配置手工指向：

```text
/home/sliver/文档/Strata/Models/...
/home/sliver/文档/Strata/packs/unsloth-ud-q4_k_xl
```

所以当前服务可以运行，但直接执行官方 `rdna3/run.py q4-1gpu` 会因标准
路径不存在而失败。这不是模型选错，而是**非标准数据目录布局**。

此外当前配置为：

```text
MTP Off
32K context
expert-cache auto
prefill auto
```

这是按当前需求做的自定义运行配置，并非项目 `rdna3/configs/q4-1gpu.json`
的完整生产配置。

## 建议

1. 如果目标是继续稳定运行当前模型，保留现有 Q4_K_XL 和 gfx1100 引擎文件，
   文件选择不需要更换。
2. 如果目标是使用项目当前最新功能和修复，先备份本地修改，再把仓库更新到
   `0c3df0e` 或之后的 main，并重新执行 gfx1100 HIP 构建。
3. 不要把 `0.1.66-linux-x86_64-hip-rx7900` 当作无条件升级；它是硬件匹配的
   预构建版本，但 fork README 推荐从 main 自行构建。
4. 当前 VRAM 余量多次低于 512MiB，建议在 MTP Off 配置加入
   `--vram-reserve-mib 768`，牺牲少量 expert slots 换取更稳定余量。
5. 若要用官方 `rdna3/run.py` 和 `rdna3/bench.py`，需要整理标准 data
   目录并提供对应的 `experts.bin` 或建立受支持的目录映射。

## 相关链接

- [项目 README](https://github.com/nicejunjie/Strata-rdna3#rdna3--rx-7900-xtx-fork)
- [RDNA3 复现说明](https://github.com/nicejunjie/Strata-rdna3/blob/main/rdna3/README.md)
- [AMD HIP 文档](https://github.com/nicejunjie/Strata-rdna3/blob/main/docs/AMD_HIP.md)
- [Q4 SHA256SUMS](https://github.com/nicejunjie/Strata-rdna3/blob/main/rdna3/SHA256SUMS)
