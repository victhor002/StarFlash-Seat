# 实验 066 · 连续轻点与恢复补测

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。沿用 [062 接线](../062_seat_led_polarity/EXPERIMENT.md)。尝试延长运行期离线显示。15:11:43–15:12:17，192 块、9 个标记。空载后提示连续轻点，24 秒提示窗口到时松开。执行 python3 .local/experiments/066_seat_led_recovery/verify.py。

复位后 42 条管理摘要、18 条灯色回读、3 帧 OLED。8 次 LOAD_PENDING，8 条 FREE / UNKNOWN 回读 OFF。15615 ms 回读 GREEN，15655 ms OLED 第 3 帧 FREE / EMPTY，之后保持空载。Q-013 持续。用户反馈未看到 OFFLINE，看到熄灭及松开后的空闲绿灯。本轮运行中未出现 DATA_STALE，目视全灭只支持等待稳定阶段。过期与恢复实测见 [065](../065_seat_led_stale/EXPERIMENT.md)。

## 证据

工作树 .local/experiments/066_seat_led_recovery/ 与主工作树 .local/backups/20261231-seat-led/066_seat_led_recovery/ 各校验 12 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-151143-036.raw | 19853 | 43839b3934b8585b3e4938fc5a69ab27316c2e9ed4ec0534a24be2592ce99bfc |
| 20261231-151143-036.visual.txt | 231 | 1f6d1e63584e595d3286e67f772c22b6f768b632630f8c37735a5fd151039436 |
| verification.txt | 1604 | 7a5a67766e5091db33109ea44365b41f1236675071c81b6d82a211912472de2e |
