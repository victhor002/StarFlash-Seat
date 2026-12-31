# 实验 075 · 整插版快点过期与恢复

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393556 B，SHA-256 58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c，real_slot，SF-D4-SLOT-01 FSR。

Windows PowerShell 5.1.26100.10248 使用 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 加载 capture.txt。CH340K COM6 只读，115200、8N1、无流控，DTR/RTS 关。按弹窗短按一次 RST，执行 python3 .local/experiments/075_seat_slot_offline/verify.py .local/experiments/075_seat_slot_offline。15:51:13–15:51:52，557 块、11 个标记。

按 [073](../073_seat_slot_lights/EXPERIMENT.md) 整插，空闲后连续轻点 FSR，再完全松手。管理摘要 98 条，OLED 90 帧，LED 90 条。43 次待定均有 FREE / UNKNOWN / OFF 记录。Q-013 持续。

| 最后有效样本 ms | LED 离线全灭 ms | 管理转离线 ms | 采集 LOST ms | 恢复 FREE / 绿灯 ms |
| ---: | ---: | --- | ---: | --- |
| 27091 | 28091 | 28312 DATA_STALE | 28391 | 28632 / 28652 |
| 29332 | 30332 | 30352 DATA_LOST | 30352 | 31032 / 31041 |

两次 LED 依据快照自行判过期，分别早于管理任务 221 和 20 ms，待定期间已经熄灯。首次沿用 065 的检查要求 losses 为零，遇到本轮两次 LOST 后停止。复查 [FSR 判定](../../../src/common/sf_fsr_load.c)，待定分别从 27391 和 29352 ms 连续达到 1000 ms。逐条核对采集编号 830 和 869、losses 计数与管理 DATA_LOST 事件，drops 全为 0，恢复均确认两次采样。保留初检并以新的断言复核通过。

用户看到全灭及松手后 FREE 仅绿。未看到 OLED 的 OFFLINE 字样。第 85、86 帧和第 89 帧记录离线写入，首次离线帧到下一次 FREE 取时分别相隔 588 和 695 ms。未独立测量实屏驻留时间。COM6 已释放。

## 证据

工作树 .local/experiments/075_seat_slot_offline/ 与主工作树 .local/backups/20261231-seat-led/075_seat_slot_offline/ 各校验 13 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-155113-818.raw | 53689 | 60905a0b9708be956ccbb387045ca4096c6b135f0360d8053272b95a371409ea |
| 20261231-155113-818.visual.txt | 231 | 0772dabf0b334693a5ba22a9c1e1e82d440559effbc2d073d67a0652a325336f |
| verification.txt | 4616 | 5bd05b3abc0cb248d4f57b0a253faf52258da85a80feeb85234b9868c9d3655e |
