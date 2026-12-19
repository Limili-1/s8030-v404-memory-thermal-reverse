# Strata-rdna3 覆盖更新记录（2026-12-02）

## 1. 更新结果

- 原提交：`6c2cd28b96c36b9acba87b4a54829ac5562d1a7c`
- 新提交：`7684e9da35c84b93781c3b1c6c8c0e111b1c2e00`
- 分支：`main`
- GitHub 提交日期：2026-12-02
- Git 跟踪文件已覆盖到最新 `main`，工作树对跟踪文件干净。
- 未执行 `git clean`，模型、packs、MTP、`.runtime`、`.config` 和启动配置均保留。

远端 Ubuntu 直连 GitHub 443 连续因 TLS/连接超时失败。最终在 Windows 侧浅克隆并验证目标提交，再补齐完整历史生成 Git bundle；远端通过 bundle 完成真实 Git 更新，而不是仅覆盖文件。

## 2. 备份

远端备份目录：

`/home/sliver/文档/Strata-rdna3/.runtime/update-backup-20261202`

包含：

- 原 `megakernel_gdn.cu`
- 原跟踪文件完整差异 `tracked-local.diff`
- 原 Git 状态和提交号
- 原 Q4_V2 MTP 配置
- 原启动脚本
- 原 `engine/strata` 二进制

## 3. HIP 重建

- 构建目录：`build-hip`
- 配置：Release、HIP、`gfx1100`
- `STRATA_PREFILL_MMQ=ON`
- `STRATA_MMQ_KQUANTS=ON`
- 构建结果：`330/330` target 成功
- 新二进制已部署到 `engine/strata`
- `build-hip/strata` 与 `engine/strata` SHA-256 一致：
  `6ea9822e20b171a1c7f7a7ac45f9d5aae4a6fb7001961de937fb763aa9157bcb`
- 二进制内确认包含构建提交：`7684e9da`
- 版本号仍为 `strata 0.1.49.1`，但代码提交已更新。

## 4. 启动与功能验证

使用原配置：

- Q4_V2：`Huihui-Qwen3.8-Flash-Next-abliterated-v2-Q4_K_XL-V2`
- AMD/HIP：`gfx1100`
- MTP：开启
- MTP draft layer：`839 MiB`
- MTP draft head：`275.7 MiB / 106299 tokens`
- 新引擎默认开启 38 个 gfx1100 调优开关
- Expert cache：5710 slots，`16.66 GiB`
- READY 时日志报告 VRAM 余量：`668 MiB`
- 服务：`http://127.0.0.1:8080/v1`，仅绑定 loopback

升级后同一科幻小说提示词请求：

| 指标 | 升级后 |
|---|---:|
| Prompt | 85 tokens |
| Prompt speed | 73.5 tok/s |
| Completion | 1584 tokens |
| Decode speed | 46.1 tok/s |
| HTTP wall time | 35.511 s |
| MTP drafts | 646 / 1208，53.5% |
| 输出字符数 | 2600 |

升级前同一提示词为 Prompt `64.2 tok/s`、Decode `48.8 tok/s`、1461 tokens。两次输出长度和采样内容不同，因此本次只确认新二进制兼容 Q4_V2 与 MTP，不能把单次 decode 差异判定为升级回退或提升。

## 5. 健康状态

- GPU：RX 7900 XTX，`gfx1100`
- GPU 温度：edge `43 C`、junction `48 C`、memory `55 C`
- GPU 使用率：测试结束后 `0%`
- EDAC：`CE=0 / UE=0`
- 服务在测试后继续运行
- ROCm-SMI 实测 VRAM 已用约 `25.736 / 25.753 GB`，请求后余量约 `16 MiB`；仍应保持单请求，避免并发 OOM

## 6. 证据

- `q4v2_mtp_novel_benchmark_20261202_updated.json`
- 远端升级后服务日志：
  `/home/sliver/文档/Strata-rdna3/strata_q4v2_mtp_20261202_updated.log`
- 远端引擎日志：
  `/home/sliver/文档/Strata-rdna3/strata-amd-q4-mtp-on.log`
- 升级前结果：
  `/home/sliver/文档/Strata-rdna3/q4v2_mtp_novel_benchmark_20261202_preupdate.json`
