# 最新结论：Nace.AI Drex 仓库与权重大小（2026-12-03）

## 官方仓库

- 代码仓库：<https://github.com/nace-ai/drex-decision-models>
- 默认分支：`main`
- 最新提交：`112f75b54e3257ad38c0349274ca5fdb7408452b`
- 提交时间：`2026-11-16T14:16:20Z`
- 许可证：Apache-2.0（模型本身另按各自模型许可证发布）
- GitHub 仓库报告大小约为 `2.87 MB`；仓库只包含代码、文档、配置和加载逻辑，
  不包含大体积权重。

## 当前旗舰

当前旗舰是 Drex Max v1，dense 27B 多模态决策模型。

| 发布物 | 权重字节数 | GiB | 十进制 GB | Hugging Face |
|---|---:|---:|---:|---|
| BF16 完整权重 | 52,173,413,928 | 48.590 | 52.173 | <https://huggingface.co/nace-ai/drex-max-v1> |
| Q8_0 GGUF | 27,250,125,216 | 25.379 | 27.250 | <https://huggingface.co/nace-ai/drex-max-v1-Q8_0> |
| affine Q4 | 14,456,970,444 | 13.464 | 14.457 | <https://huggingface.co/nace-ai/drex-max-v1-affine-q4> |

完整 BF16 权重由 11 个 `safetensors` 分片和 `readout.safetensors` 组成。
Q8_0 是单文件 GGUF。Drex Max 的 Q8_0 README 建议准备约 `48 GB`
运行内存，这是运行需求，不是权重文件本身大小。

## 全部 Drex 权重

`GiB` 按 `1024^3` 字节计算，`GB` 按 `10^9` 字节计算。以下统计包含
`.safetensors`、`.gguf`、`.bin`、`.pt` 权重工件。

| 模型 | 版本 | 权重字节数 | GiB | 十进制 GB |
|---|---|---:|---:|---:|
| Drex Max | BF16 | 52,173,413,928 | 48.590 | 52.173 |
| Drex Max | Q8_0 | 27,250,125,216 | 25.379 | 27.250 |
| Drex Max | affine Q4 | 14,456,970,444 | 13.464 | 14.457 |
| Drex v2.0 | BF16 | 70,218,693,439 | 65.396 | 70.219 |
| Drex v2.0 | Q8_0 | 36,907,336,224 | 34.373 | 36.907 |
| Drex v2.0 | Q4_K_M | 21,170,954,464 | 19.717 | 21.171 |
| Drex v1.5 | BF16 | 17,916,055,559 | 16.686 | 17.916 |
| Drex v1.5 | Q8_0 | 9,531,694,816 | 8.877 | 9.532 |
| Drex DLM | BF16 | 16,389,909,735 | 15.264 | 16.390 |
| Drex DLM | Q8_0 | 8,713,715,232 | 8.115 | 8.714 |

全部 10 个公开发布物的权重合计：

- `274,728,869,057` 字节
- `255.861 GiB`
- `274.729 GB`

该合计包含同一模型的多个精度版本，正常部署只应选择其中一个，不需要全部下载。
例如 24 GB Apple silicon 可使用 Drex Max affine Q4；NVIDIA 部署 27B BF16
完整权重时，仅权重就需要超过 48 GiB 的可用显存或统一内存。

## 其他下载地址

- Drex v2.0 BF16：<https://huggingface.co/nace-ai/drex-v2.0>
- Drex v2.0 Q8_0：<https://huggingface.co/nace-ai/drex-v2.0-Q8_0>
- Drex v2.0 Q4_K_M：<https://huggingface.co/nace-ai/drex-v2.0-Q4_K_M>
- Drex v1.5 BF16：<https://huggingface.co/nace-ai/drex-v1.5>
- Drex v1.5 Q8_0：<https://huggingface.co/nace-ai/drex-v1.5-Q8_0>
- Drex DLM BF16：<https://huggingface.co/nace-ai/drex-dlm>
- Drex DLM Q8_0：<https://huggingface.co/nace-ai/drex-dlm-Q8_0>

## 数据来源

- GitHub API 仓库元数据与 `commits/main`
- GitHub `README.md` 模型表
- Hugging Face Models API，`blobs=true`
- 各 Hugging Face 模型仓库当前 `main` 修订的文件级字节数
