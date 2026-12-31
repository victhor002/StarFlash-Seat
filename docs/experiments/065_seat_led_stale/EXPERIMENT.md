# 实验 065 · 运行中样本过期与灯路独立熄灭

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。沿用 [062 接线](../062_seat_led_polarity/EXPERIMENT.md)。15:10:18–15:10:55，295 块、11 个标记。空载进入 FREE 后按提示连续轻点 FSR，尝试使载荷持续不稳定，随后完全松开。执行 python3 .local/experiments/065_seat_led_stale/verify.py。按复位后板端毫秒及最近稳定样本时间核对。

| 最后稳定样本 | LED 离线取时 / 年龄 | 管理任务 DATA_STALE | OLED OFFLINE 帧 | 恢复 FREE |
| ---: | ---: | ---: | --- | ---: |
| 19245 | 20255 / 1010 | 20285 | 17，20295 ms | 20385 |
| 21245 | 22245 / 1000 | 22285 | 21，22315 ms | 22445 |

两次 LED 根据已发布快照自行判过期，分别早于管理任务 30 和 40 ms，记录 OFF。第一次在 19288 ms 载荷待定时已关绿，恢复后很快又待定，20426 ms 仍全灭。第二次 22455 ms 回读 GREEN。共 58 条管理摘要、41 条灯色记录、28 帧，21 次 LOAD_PENDING。输出任务按周期采样，待定期间可能保持先前的熄灭值。未见锁存读回不符或误报有载。Q-013 持续。

目视反馈为未看到 OFFLINE 文字、看到全灭、松开后 FREE 与绿灯。两次离线帧至下一次写屏取时各 150 ms。目视无法定位毫秒级边沿。

## 证据

工作树 .local/experiments/065_seat_led_stale/ 与主工作树 .local/backups/20261231-seat-led/065_seat_led_stale/ 各校验 12 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-151018-967.raw | 31408 | 58713b9bf502c8118e26e7b12072a69e1ee7a440113fc4c147e21bdbd183341d |
| 20261231-151018-967.visual.txt | 231 | e98c8d61d14c1ef82d0f03194e9e29c148abd2c458de54f4f4b99d0c8447354e |
| verification.txt | 2582 | c9f47fcbb9fbe4d3fbe3aacde521937104edca963fbb4d953db22f3d1abb8996 |
