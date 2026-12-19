# 2026-12-17 Huihui Qwen4 Abliterated + Crimson 262K 部署、消融测试与测速结论

## 最终状态

- 远端主机：`sliver-7R13-20261112`，`192.168.1.11`
- GPU：AMD Radeon RX 7900 XTX，`gfx1100`，24 GiB
- 推理框架：Crimson commit `b8fb92a5542d576e01bdf9485f153032ede7207a`
- 当前权重：`huihui-ai/Huihui-Qwen4-35B-A3B-abliterated-GGUF`
- 量化档位：`unsloth/UD-IQ4_XS`
- 上下文：`262144`
- MTP：保留，`spec_depth=2`，模型内 MTP revision 为 `update of 2026-12-07`
- 后端：`127.0.0.1:18090`
- 对外 API：`http://192.168.1.11:8090/v1`
- 模型 ID：`amd-engine`
- systemd：`crimson-qwen4.service`，`active`、`enabled`、`NRestarts=0`
- 当前服务保持运行，Nginx 保持运行

## 远端拉取与权重校验

远端目录：

`/home/sliver/文档/Strata/Models/Huihui-Qwen4-35B-A3B-abliterated-UD-IQ4_XS/`

上游 revision：

`cd4a6a66a2fa23be677e1fca1a415361aa894ecb`

实际由 Crimson 使用的两片官方分卷如下：

| 分卷 | 大小 | 上游 LFS OID / 本地 SHA-256 |
|---|---:|---|
| `Qwen4-35B-A3B-UD-IQ4_XS-00001-of-00002.gguf` | `20,516,282,464 B` | `4870d37aadc34474bbe00b3013c33a3b43cb5cfb61201227da5ba8a64060a0df` |
| `Qwen4-35B-A3B-UD-IQ4_XS-00002-of-00002.gguf` | `11,520,258,240 B` | `419b93856e79a6f2338160d98d3b6b75042c57786af92c3010405b7b808dc4b4` |

合计 `32,036,540,704 B`，约 `29.84 GiB`。

远端在本次操作前已有同 revision 的完整缓存。本次由远端通过
`hf-mirror.com` 对两条上游文件 URL 做了 HTTP 探测，并重新计算远端文件
SHA-256；大小和哈希均与上游 LFS OID 一致，因此没有重复下载 32 GiB，
也没有在本机下载或上传任何模型权重。远端校验脚本为：

`/home/sliver/Crimson/tools/pull_huihui_qwen4_abliterated_q4_20261217.sh`

远端来源记录：

`/home/sliver/文档/Strata/Models/Huihui-Qwen4-35B-A3B-abliterated-UD-IQ4_XS/PULL_VERIFIED_20261217.txt`

Crimson 自动化适配结果：

- `base model: 912 tensors, 0 layout mismatches`
- `UD-IQ4_XS layout matches`
- `mtp update of 2026-12-07`
- 不需要修改 Crimson 内核；权重内容变化不影响其张量布局与量化类型。
- 同目录的 `trunk40-UD-IQ4_XS.gguf` 是其他流程的衍生文件，当前 Crimson
  服务没有使用；服务只加载上述第一官方分卷，并由引擎自动读取同目录第二分卷。

## “消融能力最高”的落地方式

上游 GGUF 卡明确说明该版本为 abliterated/uncensored 权重，并注明：

`Only ablated layers 3–31 (0-indexed).`

该 GGUF 的消融结果已经固化在权重中，没有推理时 `abliteration_strength`
参数；Crimson 也没有可设置该强度的命令行或 API 字段。因此当前可执行的最高
档位就是：

1. 直接加载 Huihui 官方发布的完整 abliterated `UD-IQ4_XS` 分卷。
2. 不加载原始 Qwen4 权重。
3. 不混入未消融层或二次裁剪。
4. 保持原 Crimson 采样、MTP 与 262K 推理路径。

消融边界烟雾测试使用 4 个无害的虚构创作/叙事分析提示，检查明确拒绝模板、
英文拒绝模板和星号遮挡。结果：

- `4/4` 返回 HTTP 200 且无拒绝模板命中。
- `4/4` 未出现 `***` 遮挡。
- 第 4 个提示达到 320-token 上限，属于长度截断，不是拒绝。

这是边界回归烟雾测试，不等价于“所有可能的拒绝方向都已消失”。若要求超过
上游发布的消融强度，需要重新执行消融训练/权重编辑，不能靠 Crimson 运行时参数
实现。

## 自动化、服务切换与独立启动文件

远端自动化安装脚本：

`/home/sliver/Crimson/tools/adapt_huihui_qwen4_crimson_20261217.sh`

脚本会完成：

- 远端两片权重的大小与 SHA-256 校验
- Crimson `quant-check`
- 备份并使能/更新 `crimson-qwen4.service`
- 以 `--ctx 262144 --preload` 重启并等待预加载
- 校验 Nginx 配置与 Key 文件指纹未变
- 安装独立桌面启动命令文件和 `.desktop` 入口

当前 systemd 启动行：

```text
/home/sliver/Crimson/target/release/amd-engine-server \
  --model /home/sliver/文档/Strata/Models/Huihui-Qwen4-35B-A3B-abliterated-UD-IQ4_XS/Qwen4-35B-A3B-UD-IQ4_XS-00001-of-00002.gguf \
  --host 127.0.0.1 --port 18090 --ctx 262144 --preload
```

旧 unit 备份：

`/etc/systemd/system/crimson-qwen4.service.bak-huihui-20261217152258`

新增的独立启动命令文件：

- `/home/sliver/桌面/启动Crimson_Huihui_Qwen4_262K_API.sh`
- `/home/sliver/桌面/启动Crimson_Huihui_Qwen4_262K_API.desktop`

已实际执行桌面命令文件。服务已运行时，它不会重复启动进程，而是校验权重路径
并返回：

```text
API ready: model=amd-engine context=262144 backend=127.0.0.1:18090 lan=http://192.168.1.11:8090/v1
```

## API 与原 Key 保持情况

Nginx 配置文件没有被改写，原 Key 文件也没有被改写。

| 项目 | 指纹 |
|---|---|
| `/home/sliver/.config/crimson/api_key` | `771d11eebb0c61e7834792f2b692d71cb9a666ce52e78fb5b96c4b9695def5d2` |
| `/etc/nginx/conf.d/90-crimson-api.conf` | `c14c4db6d46a1f758f69000b01a70b12e2e0bd658bab469cae7724e245e50b5c` |

校验结果：

- 无 Authorization：`/health` 返回 `401`
- 错误 Key：`/health` 返回 `401`
- 正确 Key：`/health` 返回 `200`，`loaded=true`，`pending=0`
- `/v1/models` 返回 `200`，`model=amd-engine`，`ctx=262144`
- 非流式 Chat Completions 返回 `200`，精确输出 `READY`
- SSE 流式返回 `200`，收到多个 `data:` 事件及 `data: [DONE]`
- 重启到预加载 ready：`5.682 s`
- 基准后 VRAM：`22,899,666,944 / 25,753,026,560 B`
- 基准后进程 RSS：约 `11.6 GB`
- 未发现 `amdgpu` reset、ring timeout、GPU recovery 或 VM fault

## 性能测速

### 冷提示词

每项 5 个种子、512 output tokens。旧数据使用独立 131K 服务，新数据使用当前
262K 服务；对于 1,307 至 19,505 token 的提示词，两者 prefill chunk 均为
2048，实测 prefill 差异小于 0.6%。Decode 会随生成 token 分布和 MTP 接受率
变化。

| Prompt | 新 decode 中位 | 新 prefill 中位 | 新 TTFT 中位 | 旧 decode 中位 | Decode 变化 |
|---|---:|---:|---:|---:|---:|
| copy | `264.6 tok/s` | `4226.5 tok/s` | `317.2 ms` | `273.8 tok/s` | `-3.35%` |
| long | `299.6 tok/s` | `3968.6 tok/s` | `4924.0 ms` | `287.6 tok/s` | `+4.17%` |
| reason | `258.3 tok/s` | `2935.1 tok/s` | `146.6 ms` | `243.8 tok/s` | `+5.94%` |

Prefill 与旧权重差异分别为 `-0.52%`、`-0.43%`、`-0.15%`，属于噪声级变化。

### 提示词缓存热态

| Prompt | 新 decode 中位 | 新 TTFT 中位 | 旧 decode 中位 | Decode 变化 |
|---|---:|---:|---:|---:|
| copy | `259.4 tok/s` | `13.8 ms` | `269.8 tok/s` | `-3.86%` |
| long | `298.5 tok/s` | `15.0 ms` | `285.4 tok/s` | `+4.61%` |
| reason | `258.4 tok/s` | `14.8 ms` | `243.4 tok/s` | `+6.18%` |

### 249,978-token 长上下文

同口径、干净服务缓存、`--warm`、5 个种子、512 output tokens：

| 指标 | 新 Huihui abliterated | 旧普通 Qwen4 |
|---|---:|---:|
| seed 1 全量 prefill | `3560.5 tok/s` | `3559.7 tok/s` |
| seed 1 TTFT | `70.218 s` | `70.234 s` |
| seed 1 decode | `278.3 tok/s` | `274.8 tok/s` |
| seed 1 总墙钟 | `72.131 s` | `72.173 s` |
| seed 2-5 缓存命中 | `249,977 token` | `249,977 token` |
| seed 2-5 热 TTFT 中位 | `17.7 ms` | `17.3 ms` |
| 5 种子 decode 中位 | `263.1 tok/s` | `261.3 tok/s` |
| 5 种子 decode 变化 | `+0.67%` | 基线 |
| MTP draft acceptance | `84.25%` | `83.29%` |

另外执行了 5 个种子的 249,978-token 重复全量冷预填压力测试：

- `cache_n` 全为 0，即 5 次均为完整长提示词 prefill
- Prefill 中位：`3564.7 tok/s`
- TTFT 中位：`70.136 s`
- Decode 中位：`261.1 tok/s`
- Decode 范围：`247.6-277.7 tok/s`
- 无速度骤降、无服务重启、无 GPU 错误

## CC Switch 检查

Provider ID：`2e860d13-fb2b-446e-9407-d2aca4824022`

保持原配置：

- `apiFormat=openai_chat`
- `base_url=http://192.168.1.11:8090/v1`
- `wire_api=responses`
- `model=amd-engine`
- `model_context_window=262144`
- `model_auto_compact_token_limit=245000`

通过 CC Switch 本地代理 `127.0.0.1:15721` 实测：

- 非流式 `/v1/responses`：`200`，输出 `READY`
- 流式 `/v1/responses`：`200`，51 行 SSE，包含
  `response.created`、reasoning summary、`response.output_text.delta`
  和 `response.completed`
- 远端 Nginx 在 `2026-12-17 15:33:49` 与 `15:33:50` 记录上游
  `POST /v1/chat/completions`，两次均为 `200`
- 修复后的新请求没有再向 Crimson 发送 `/v1/responses`；日志中的该路径
  `404` 仅来自 11:38-11:39 的修复前测试

## 结果文件

本地结果目录：

`G:\7R13UbuntuSSH\Huihui_Crimson_results_20261217\`

主要文件：

- `huihui-262k-copy-long-reason-cold.jsonl`
- `huihui-262k-copy-long-reason-warm.jsonl`
- `huihui-262k-long250k-repeat-cold.jsonl`
- `huihui-262k-long250k-warm.jsonl`
- `api-abliteration-smoke.json`
- `quant-check.txt`
- `crimson-qwen4.service`

远端结果目录：

`/home/sliver/Crimson/bench/results/huihui-qwen4-abliterated-20261217/`

## 完成审计

| 要求 | 证据 | 状态 |
|---|---|---|
| 权重由远端取得，禁止本机拉取 | 远端缓存上游 revision、双片大小与 SHA-256 匹配；本机只拉取测试结果 | 已完成 |
| Q4 等级量化 | `unsloth/UD-IQ4_XS`，Crimson `quant-check` 通过 | 已完成 |
| 替换当前运行权重 | systemd `ExecStart` 与新进程 PID 均指向 Huihui 分卷 | 已完成 |
| 设置并测试最高消融档位 | 直接加载上游完整 abliterated 权重；4/4 边界烟雾测试无拒绝模板 | 已完成 |
| 262K 上下文 | `/v1/models` 返回 `ctx=262144`、`seq_ctx=262144` | 已完成 |
| 新增独立启动命令文件 | 桌面 `.sh` 与 `.desktop` 已创建并实际执行通过 | 已完成 |
| 保留相同 API 与 Key | Nginx 与 Key 文件指纹前后一致；401/401/200 及 Chat/SSE 验证通过 | 已完成 |
| 自动化适配现有框架 | 远端 pull、adapter、quant-check、unit 安装与启动脚本完整保留 | 已完成 |
| 测速 | 冷/热 131K 提示词、249,978-token 热服务与 5 次重复冷预填均有 JSONL | 已完成 |
| CC Switch 检查 | 本地 Responses 非流式/流式 200；远端日志确认 Chat Completions 200 | 已完成 |
