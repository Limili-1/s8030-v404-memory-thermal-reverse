# 2026-12-17 CC Switch Crimson Qwen4 在最新 Codex TEST 对话错误修复

## 根因

故障由 Codex、CC Switch、Crimson 三者的协议格式不一致造成：

1. 最新 Codex 自定义 provider 使用 Responses API。
2. Crimson 只实现 `/v1/chat/completions`，没有 `/v1/responses`。
3. CC Switch 中 `7900XTX Crimson Qwen4 Q4` provider 被配置成：

```text
apiFormat = openai_responses
```

CC Switch 因此原样把 Codex 的 `POST /v1/responses` 转发给 Crimson，
远端 Nginx 返回 `404`。远端日志已多次记录：

```text
POST /v1/responses -> 404
```

后来手动把上游地址改成 `/v1/chat/completions` 时，Codex 发送的仍是
Responses 结构，缺少 Chat Completions 所需的 `messages`，因此又得到：

```text
400 "messages" must be a non-empty array
```

同类 CC Switch provider 中，可正常工作的 OpenCode provider 使用：

```text
apiFormat = openai_chat
```

由 CC Switch 本地代理把 Codex Responses 请求转换成上游 Chat Completions。

## 已修改配置

CC Switch provider：

- 名称：`7900XTX Crimson Qwen4 Q4`
- ID：`2e860d13-fb2b-446e-9407-d2aca4824022`

修改：

```text
meta.apiFormat:
  openai_responses -> openai_chat

base_url:
  http://192.168.1.11:8090/v1/
  -> http://192.168.1.11:8090/v1

provider_endpoints.url:
  http://192.168.1.11:8090/v1/
  -> http://192.168.1.11:8090/v1
```

provider 的 Codex 配置新增：

```toml
model_context_window = 262144
model_auto_compact_token_limit = 245000
```

`wire_api = "responses"` 保持不变，这是 Codex 连接 CC Switch 本地代理的正确
配置。由 CC Switch 代理负责把 Responses 转换为 Crimson 的 Chat Completions。

数据库备份：

```text
C:\Users\Administrator\.cc-switch\cc-switch.db.bak-crimson-apiformat-20261217_125254
```

## 验证结果

未切换当前正在使用的 Codex provider，直接通过 CC Switch 本地代理
`127.0.0.1:15721` 测试 Crimson 路由模型：

```text
model = ccs-crimson-qwen4-q4/amd-engine
```

测试结果：

- 非流式 `POST /v1/responses`：`200`
- 返回包含 `reasoning` 和 `message` 的 Responses 对象
- 回复内容：`READY`
- 流式 `POST /v1/responses`：`200`
- 收到 45 行 Responses SSE 事件
- 包含：
  - `response.created`
  - `response.reasoning_summary_text.delta`
  - `response.output_text.delta`
  - `response.completed`
- `response.output_text.delta` 内容为 `READY`

远端 Nginx 访问日志确认 CC Switch 代理已改为调用 Crimson Chat API：

```text
POST /v1/chat/completions HTTP/1.1" 200
```

修复后不再出现 `/v1/responses` 的 `404`。

## 使用说明

在 CC Switch 中重新选择 `7900XTX Crimson Qwen4 Q4` 后即可执行 TEST。

- 上游 Base URL 保持 `http://192.168.1.11:8090/v1`
- 不要填写 `/v1/chat/completions`
- API Format 必须是 OpenAI Chat / `openai_chat`
- Codex 侧由 CC Switch 自动维持 Responses API
- 若 CC Switch 界面仍显示旧的 `OpenAI Responses` 选项，重新打开 provider
  编辑页或重启 CC Switch UI 以刷新数据库状态

参考官方文档：
[Codex config reference](https://developers.openai.com/codex/config-reference/)
