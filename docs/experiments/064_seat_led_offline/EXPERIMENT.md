# 实验 064 · 带载复位与恢复

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示先按住 FSR，检出载荷后保持按住、短按一次 RST。沿用 062 接线。15:09:02–15:09:29，173 块、10 个标记。执行 python3 .local/experiments/064_seat_led_offline/verify.py .local/experiments/064_seat_led_offline。

复位后 284 ms 读回 OFF，497 ms OLED 写入 OFFLINE。704 ms 进入未预约异常、713 ms 红路高，744 ms OLED 写入 ABNORMAL。松开后 4394 ms 稳定空载，10374 ms USER 解除，10394 ms 绿灯，10445 ms 第 5 帧 FREE。共 14 条管理摘要、22 条 LED，异常相位通过。目视确认启动等待三灯灭、随后红慢闪和恢复绿灯。用户未看到实屏 OFFLINE，前两帧取时相差 247 ms，未测实际可见时长。Q-013 持续。

## 证据

工作树 .local/experiments/064_seat_led_offline/ 与主工作树 .local/backups/20261231-seat-led/064_seat_led_offline/ 各校验 12 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-150901-981.raw | 15887 | e9f842af26c13f05e01f94eafc06ab77c879d21f6f5d0d5ce59f2edc211e2062 |
| 20261231-150901-981.visual.txt | 238 | 12fff06106a6765803c43f75b3bb7d38db8969ce07a4b90428a62e071d1165a6 |
| verification.txt | 1708 | 1a4e451a447cb681d228a3e904071d73b8bbff82da7b0b9a85945a1a11bd7333 |
