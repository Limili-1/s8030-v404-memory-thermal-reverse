# 2026-12-18 Huihui Qwen4 图像支持启用结论

## 当前状态

- 服务：`crimson-qwen4.service`
- 状态：`active`、`enabled`、`NRestarts=0`
- 模型：Huihui Qwen4-35B-A3B abliterated `UD-IQ4_XS`
- 上下文：`262144`
- 图像投影器：已启用
- 后端：`127.0.0.1:18090`
- 对外 API：`http://192.168.1.11:8090/v1`
- 模型 ID：`amd-engine`
- 原 Nginx 配置与 API Key 未改动

当前 systemd 启动行已包含：

```text
--model /home/sliver/文档/Strata/Models/Huihui-Qwen4-35B-A3B-abliterated-UD-IQ4_XS/Qwen4-35B-A3B-UD-IQ4_XS-00001-of-00002.gguf \
--mmproj /home/sliver/文档/Strata/Models/Huihui-Qwen4-35B-A3B-abliterated-UD-IQ4_XS/Qwen4-35B-A3B-mmproj-BF16.gguf \
--host 127.0.0.1 --port 18090 --ctx 262144 --preload
```

Huihui 模型目录中的投影器是符号链接：

```text
/home/sliver/文档/Strata/Models/Huihui-Qwen4-35B-A3B-abliterated-UD-IQ4_XS/Qwen4-35B-A3B-mmproj-BF16.gguf
  -> /home/sliver/文档/Strata/Models/Qwen4-35B-A3B-Strata/mmproj-BF16.gguf
```

投影器大小 `902,822,144 B`，SHA-256：

`db3ccef727493272bd338ca87a3e186caaf5fe442118de1c561f7e07ac15a70e`

与 Huihui 上游 `unsloth/mmproj-BF16.gguf` 完全一致。

## 加载与资源

- 带图像投影器的重启到预加载 ready：`6.181 s`
- `/v1/models`：
  - `mmproj=true`
  - `image_tokens=[1024, 1024, 1152]`
  - `image_strict_max=false`
  - `ctx=262144`
  - `seq_ctx=262144`
  - `kv=q8_0`
  - `spec_depth=2`
  - `prefill_chunk_tokens=2048`
- 预加载后 VRAM：
  `23,720,574,976 / 25,753,026,560 B`
- 预加载后剩余 VRAM：
  `2,032,451,584 B`，约 `1.89 GiB`
- 进程 RSS：约 `11.6 GB`
- 未发现 `amdgpu` reset、ring timeout、GPU recovery 或 VM fault

图像投影器开启后仍保持原来的 `2048` text prefill chunk，没有降为 1024。

## 远端图像 API 实测

### 非流式

测试图为 768x768、左红右蓝。

- 首次请求：HTTP `200`
- 输出：`The left color is red and the right color is blue.`
- Prompt tokens：`1072`
- Image tokens：`1024`
- 图像处理时间：`2664.9 ms`
- TTFT：`312.4 ms`
- Decode：`245.5 tok/s`

### 相同图像重复请求

- HTTP `200`
- 输出颜色一致
- `cached_tokens=1071`
- `image_encoded_n=0`
- `image_ms=0.000491 ms`
- TTFT：`20.8 ms`
- 总墙钟：`0.095 s`

说明图像与文本联合缓存命中正常。

### 流式 SSE

测试图为 768x768、左绿右黄。

- HTTP `200`
- 输出：`Left: Green, Right: Yellow`
- 图像 token：`1024`
- 收到 5 条 `data:` SSE 事件，并以 `data: [DONE]` 正常结束

## CC Switch 检查

Provider ID：`2e860d13-fb2b-446e-9407-d2aca4824022`

现有设置无需修改：

- `apiFormat=openai_chat`
- `wire_api=responses`
- `base_url=http://192.168.1.11:8090/v1`
- `model=amd-engine`
- `model_context_window=262144`
- `model_auto_compact_token_limit=245000`

CC Switch 数据库中没有单独的“vision/image/multimodal”开关；实际生效路径是
Responses 到 Chat Completions 的协议转换。端到端测试结果：

### 非流式 Responses 图像

- HTTP `200`
- 测试图：左橙右紫
- 输出：`The left half is orange and the right half is purple.`
- Responses `input_tokens=1082`
- 其中约 1024 token 来自图像，证明 CC Switch 没有丢弃 `input_image`

### 流式 Responses 图像

- HTTP `200`
- 75 行 SSE，25 个 data 事件
- 输出：`The left color is orange and the right color is purple.`
- `response.completed` 中 `input_tokens=1082`
- `cached_tokens=1081`

远端 Nginx 在 `2026-12-18 00:18:23` 和 `00:18:24` 记录来自
`Go-http-client/1.1` 的两次上游 `POST /v1/chat/completions`，均为 `200`。
没有新增 `/v1/responses` 404。

## 自动化与启动文件

新的可复用启用脚本：

`/home/sliver/Crimson/tools/enable_huihui_qwen4_vision_20261218.sh`

旧 systemd unit 备份：

`/etc/systemd/system/crimson-qwen4.service.bak-prevision-20261218001620`

桌面启动文件已更新为视觉感知版本：

`/home/sliver/桌面/启动Crimson_Huihui_Qwen4_262K_API.sh`

实际执行输出：

```text
API ready: model=amd-engine context=262144 vision=ready
image_tokens=[1024, 1024, 1152] backend=127.0.0.1:18090
lan=http://192.168.1.11:8090/v1
```

## 结果文件

本地目录：

`G:\7R13UbuntuSSH\Huihui_Crimson_vision_results_20261218\`

- `vision-enable-meta.json`
- `vision-enable-service-journal.txt`
- `crimson-qwen4-vision.service`
- `vision-api-image-test.json`
- `ccswitch-vision-test-summary.json`

## 完成状态

| 要求 | 状态 |
|---|---|
| 永久启用图像支持 | 已完成 |
| 保持 262K 上下文 | 已完成 |
| 保持相同 API 与 Key | 已完成 |
| 远端图像非流式/流式验证 | 已完成 |
| 图像缓存验证 | 已完成 |
| 更新独立启动命令文件 | 已完成 |
| 检查 CC Switch 设置 | 无需修改，现有设置正确 |
| CC Switch 图像非流式/流式验证 | 已通过 |
