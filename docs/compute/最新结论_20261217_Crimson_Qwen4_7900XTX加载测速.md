# 2026-12-17 Crimson + Qwen4-35B-A3B + RX 7900 XTX 加载测速

## 环境

- GPU：AMD Radeon RX 7900 XTX，RDNA3 `gfx1100`，24 GiB
- 系统：Ubuntu 24.04.5，kernel `7.0.0-44-generic`
- Vulkan：RADV，Mesa `25.2.8-0ubuntu0.24.04.5`
- Crimson commit：`b8fb92a5542d576e01bdf9485f153032ede7207a`
- Rust：`1.99.1`
- glslang：`16.7.0`
- 模型：
  `/home/sliver/文档/Strata/Models/Qwen4-35B-A3B-UD-IQ4_XS/`
- 模型两片 SHA-256 与 Crimson 文档完全一致：
  - `9ac1d6d207656af457571f7acd06896f0af1a71c40cd14ea1c99d2c1d2bd1832`
  - `419b93856e79a6f2338160d98d3b6b75042c57786af92c3010405b7b808dc4b4`
- `quant-check`：912 个张量，0 个布局不匹配
- Vulkan 扩展：`VK_KHR_cooperative_matrix` 已暴露
- Rust/glslang 已安装，`vulkan-tools` 已安装
- 7900 XTX 未锁高频，未升级 Mesa

## 加载

### 131K 上下文，首次请求加载

- 服务进入 `/health`：`1.577 s`
- 首次 27-token 聊天请求总墙钟：`5.722 s`
- 响应 `timings.load_ms`：`4987.9 ms`
- server log：`model loaded in 4.99 s`
- 加载后 VRAM 使用：`22,825,123,840 bytes`，约 `21.26 GiB`
- 总 VRAM：`25,753,026,560 bytes`，约 `23.98 GiB`
- Crimson server log：设备使用约 `21,737 MiB`，余约 `2,793 MiB`
- 服务进程 RSS：约 `11.0 GiB`
- bundled IQ4_NL n-gram 表：`10.73 GiB`，在 `0.4 s` 内锁入 host RAM

### 262K 上下文，预加载

- 从启动到 `/health loaded=true`：`5.329 s`
- server log：`model loaded in 3.77 s`
- 加载后 VRAM 使用：`22,822,289,408 bytes`，约 `21.26 GiB`
- 262K 配置额外分配 host K/V history：约 `2992 MiB`

## 131K 官方基准

配置：`ctx=131072`、KV `q8`、spec depth `2`、prefill `f16`、2048-token
chunk、1 sequence。每项 5 个种子，512 output tokens。

### 冷提示词

| Prompt | Decode 中位 | Prefill 中位 | TTFT 中位 |
|---|---:|---:|---:|
| copy | `273.8 tok/s` | `4248.7 tok/s` | `314.7 ms` |
| long | `287.6 tok/s` | `3985.6 tok/s` | `4901.8 ms` |
| reason | `243.8 tok/s` | `2939.5 tok/s` | `146.2 ms` |

### 提示词缓存热态

同一服务随后运行 `--warm`，后 4 个种子只处理最后 1 个提示词 token：

| Prompt | Decode 中位 | 缓存命中 | TTFT 中位 |
|---|---:|---:|---:|
| copy | `269.8 tok/s` | 1306/1307 | `13.8 ms` |
| long | `285.4 tok/s` | 19504/19505 | `15.1 ms` |
| reason | `243.4 tok/s` | 406/407 | `14.8 ms` |

热态报告里的“prefill tok/s”只是 1 个 token 除 TTFT，不应当与完整 prompt prefill 混比。

## 250K 长上下文基准

配置：`ctx=262144`、`long250k`、249,978 token、5 个种子、512 output tokens。

- 冷态 seed 1：
  - TTFT：`70.234 s`
  - Prefill：`3559.7 tok/s`
  - Decode：`274.8 tok/s`
  - 总墙钟：`72.17 s`
  - MTP drafts：`321/360` 接受
- 后 4 个种子缓存约 249,977 token：
  - 热态 TTFT：约 `16.9-17.0 ms`
  - 5 个种子 decode 中位：`261.3 tok/s`
  - decode 范围：`247.7-274.8 tok/s`

## 稳定性

- 131K、262K、250K 长上下文测试期间没有任何 `amdgpu` reset、ring timeout、
  GPU recovery 或 VM fault。
- 所有服务均在测试后优雅停止。
- 停止后 VRAM 使用降至约 `85-88 MB`。

## 与 Crimson README 对照

Crimson 公开结果在锁高频、Mesa 26.3.1 下约：

- copy `298.6 tok/s`
- long `331.9 tok/s`
- reason `311.5 tok/s`
- 250K `267.6 tok/s`

本机未锁高频且 Mesa 为 25.2.8，得到 copy `273.8`、long `287.6`、
reason `243.8`、250K 中位 `261.3 tok/s`。Crimson 在当前机器可直接运行，
性能接近公开结果，长上下文和加载行为稳定。

## 本地结果文件

- `Crimson_results_20261217/crimson-131k-cold.jsonl`
- `Crimson_results_20261217/crimson-131k-warm.jsonl`
- `Crimson_results_20261217/crimson-250k-warm.jsonl`
- `Crimson_results_20261217/crimson-131k-server.log`
- `Crimson_results_20261217/crimson-262k-server.log`
