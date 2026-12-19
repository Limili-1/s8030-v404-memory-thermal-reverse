# 最新结论：Strata API 已暴露并启用单 Key（2026-12-03）

## 当前状态

Strata API 已成功从 loopback 切换为局域网监听，并启用单 API Key。

- API 地址：`http://192.168.1.11:8080/v1`
- 模型：`qwen3.8-flash-next-unsloth-ud-q4_k_xl`
- Context：`32768`
- 监听：`0.0.0.0:8080`
- API Key：已启用
- 视觉输入：未启用
- 图片生成：未启用
- Serving slots：`1`

Windows 已直接通过 `192.168.1.11:8080` 完成连接和推理测试，
不需要 SSH 隧道。

## 单一密钥

本次只创建一个 256-bit 随机 API Key，编码后为 43 字符。

保存位置：

- Windows：
  `G:\7R13UbuntuSSH\.secrets\strata_api_key.txt`
- 远端：
  `/home/sliver/.config/strata/api_key`

权限：

- Windows 文件 ACL 已限制为当前用户
- 远端文件权限为 `600`
- 远端所有者为 `sliver:sliver`
- Key 未放入进程命令行
- Key 未写入本次服务日志

客户端支持以下任一请求头：

```http
Authorization: Bearer <key>
```

或：

```http
x-api-key: <key>
```

## 鉴权验证

通过局域网地址 `http://192.168.1.11:8080` 实际验证：

| 请求 | 结果 |
|---|---:|
| `GET /health`，无 Key | 200 |
| `GET /v1/models`，无 Key | 401 |
| `GET /v1/models`，错误 Key | 401 |
| `GET /v1/models`，正确 Bearer Key | 200 |
| `GET /v1/models`，正确 x-api-key | 200 |
| `POST /v1/chat/completions`，正确 Key | 200 |

聊天验证返回：

- `content=OK`
- `finish_reason=stop`

## 当前进程

- API 父进程 PID：`21539`
- 引擎子进程 PID：`21550`
- API 父进程：

```text
./.venv/bin/python ./strata.py serve
  --profile /home/sliver/文档/Strata-rdna3/strata-amd-q4-mtp-on-32k.json
  --host 0.0.0.0 --port 8080
```

进程命令行中没有 API Key；Key 从环境变量 `STRATA_API_KEY` 注入。

## 启动脚本

远端启动脚本已更新：

`/home/sliver/文档/Strata-rdna3/run-unsloth-ud-q4_k_xl.sh`

更新内容：

- 从 `/home/sliver/.config/strata/api_key` 读取 Key
- 允许用 `STRATA_API_KEY_FILE` 指定其他 Key 文件
- 导出 `STRATA_API_KEY`
- 绑定 `0.0.0.0`
- 保留 `--port 8080`
- Key 文件缺失或不可读时拒绝启动

脚本已通过 `sh -n` 语法检查，权限为 `755`。

修改前文件和原服务状态已备份：

`/home/sliver/文档/Strata-rdna3/.runtime/api-expose-backup-20261203`

## 客户端配置

OpenAI-compatible：

- Base URL：`http://192.168.1.11:8080/v1`
- API Key：读取上述本地 Key 文件
- Model：`qwen3.8-flash-next-unsloth-ud-q4_k_xl`

Windows PowerShell 读取 Key 的方式：

```powershell
$key = (Get-Content 'G:\7R13UbuntuSSH\.secrets\strata_api_key.txt' -Raw).Trim()
$headers = @{ Authorization = "Bearer $key" }
```

## 网络与安全

- UFW 当前为 active。
- Windows 直接连接远端 8080 已成功，说明现有防火墙路径允许该端口。
- 本次没有修改防火墙规则。
- API Key 保护 `/v1/*`。
- `/health` 仍然无 Key 可读。
- 当前只有 1 个 serving slot，未配置多槽位 batch。
- 当前显存余量很小，不适宜未经控制的并发或公开到公网。
- 公网使用应放在 TLS 反向代理之后。

## 证据

- 远端服务日志：
  `/home/sliver/文档/Strata-rdna3/strata_q4v2_mtp_api_20261203.log`
- 本地日志副本：
  `strata_q4v2_mtp_api_20261203.log`
- 修改后的启动脚本：
  `tmp/run-unsloth-ud-q4_k_xl.sh.api-expose`
- 修改前备份：
  `/home/sliver/文档/Strata-rdna3/.runtime/api-expose-backup-20261203/`

