# 最新结论：Strata API 暴露能力（2026-12-03）

## 结论

Strata 具备完整的外向 API 服务能力，可以暴露给其他设备调用。

当前服务没有被直接暴露到局域网，原因不是 Strata 缺少能力，而是启动参数
明确绑定到回环地址：

`--host 127.0.0.1 --port 8080`

当前 API 可以通过 SSH 端口转发调用，也可在重启服务时通过 `--host 0.0.0.0`
和 API Key 正式开放到局域网。

## 当前进程结构

- API 父进程 PID 15643：
  `.venv/bin/python strata.py serve --profile strata-amd-q4-mtp-on-32k.json --host 127.0.0.1 --port 8080`
- 引擎子进程 PID 15662：
  `engine/strata --serve ...`
- Python `strata.py serve` 负责 HTTP API、鉴权、队列和协议转换。
- C++ `engine/strata --serve` 负责推理并作为父进程的子进程运行。

因此不是“引擎无法暴露”，而是外层 Strata API 当前只绑定了本机回环地址。

## 已验证的能力

2026-12-03 对当前运行实例进行了实际请求验证：

| 能力 | 路径 | 实测结果 |
|---|---|---|
| OpenAI Chat Completions | `POST /v1/chat/completions` | 200，非流式正常 |
| OpenAI Chat 流式 | `POST /v1/chat/completions` | 200，`text/event-stream`，包含 `[DONE]` |
| OpenAI Responses | `POST /v1/responses` | 200，正常返回文本 |
| Anthropic Messages | `POST /v1/messages` | 200，正常返回文本 |
| 模型列表 | `GET /v1/models`, `GET /models` | 200 |
| 健康检查 | `GET /health`, `GET /api/health` | 200 |
| 状态 | `GET /v1/status` | 200 |
| 参数/模板 | `GET /props` | 200 |
| Slots | `GET /slots` | 200 |
| JSON 指标 | `GET /metrics` | 200 |
| Prometheus 指标 | `GET /metrics/prometheus` | 200 |
| 遥测 | `GET /v1/telemetry` | 200 |
| OpenAPI 文档 | `GET /openapi.json` | 404，未提供 |

当前模型：

`qwen3.8-flash-next-unsloth-ud-q4_k_xl`

当前上下文：`32768`

当前 `/v1/status`：

- `service`: `strata`
- `loaded`: `true`
- `engine`: `0.1.49.1`
- `dialects`: `/v1/chat/completions`, `/v1/messages`, `/v1/responses`
- `vision.enabled`: `false`
- `image_generation.enabled`: `false`
- `concurrency.serving`: `1`
- `concurrency.requested`: `1`

当前 `/health` 同时报告 `api_key=false`，即当前 API 没有启用鉴权。

## 软件支持范围

根据当前 Strata 0.1.49.1 源码与帮助：

- 支持 OpenAI Chat Completions，包括流式和非流式。
- 支持 OpenAI Responses，用于 Codex CLI 等客户端。
- 支持 Anthropic Messages，包括流式和非流式。
- 支持停止序列、采样参数、结构化 JSON、工具调用和 MCP 工具配置。
- 支持视觉输入，但当前运行配置没有启用 vision。
- 支持图片生成，但当前运行配置没有启用。
- 支持 `/metrics` JSON、Prometheus 文本和 `/v1/telemetry`。
- 支持 API Key，可接受 `Authorization: Bearer <key>` 或
  `x-api-key: <key>`。
- 支持 CORS 白名单和 DNS rebinding Host 校验。
- 支持 `--parallel`、`--batch`、`--max-queue`、`--queue-timeout`。
- 支持 `--idle-unload` 和最小空闲显存检查。

## 当前暴露边界

- `ss` 显示只监听 `127.0.0.1:8080`。
- 从 Windows 直接连接 `192.168.1.11:8080` 实测失败。
- 通过 SSH 隧道 `18080 -> 127.0.0.1:8080` 实测成功。
- 当前没有配置 API Key。
- 当前没有配置视觉或图片生成。
- 当前只有一个 serving slot，之前的 3 并发测试实际是并发接入、串行执行。
- 当前显存只剩约 `14.7 MiB`，不适合直接承受多客户端并发。

## 安全暴露方式

### 推荐：保持本机绑定并使用 SSH 隧道

客户端建立：

```bash
ssh -N -L 18080:127.0.0.1:8080 sliver@192.168.1.11
```

客户端 API 基址：

`http://127.0.0.1:18080/v1`

这种方式不需要改 Strata 配置，不需要开放防火墙端口，并且继续使用 SSH
身份认证。

### 局域网直接暴露

需要重启当前服务，并将监听地址改为：

`--host 0.0.0.0`

同时必须配置强 API Key，例如：

`--api-key '<strong-secret>'`

可用的自动化入口：

`strata launch --access lan`

该入口会生成 API Key。不要使用 `--no-api-key` 直接将当前模型开放到
不受信任网络。

建议另外配置：

- `--max-queue` 限制排队请求数
- `--queue-timeout` 限制最长排队时间
- 防火墙只允许指定局域网网段
- 需要跨公网时放在 TLS 反向代理之后

## 当前建议

当前最安全的调用方式是 SSH 隧道。

在未释放显存、没有增加 serving slot 之前，不建议直接设置
`0.0.0.0` 给整个局域网使用。若正式开放 API，应至少同时调整：

1. API Key。
2. 防火墙来源限制。
3. 最大队列与排队超时。
4. 降低 expert cache 或 context，为多请求释放显存。
5. 在开放前重新进行并发和温度测试。

