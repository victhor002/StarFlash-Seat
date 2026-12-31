# 实验 061 · 只移除右槽 SSL 的空载对照

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 commands.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。沿用 060 的主控、OLED 整插与 FSR P10/GND，断电仅拔下 SSL。用户确认两轮均接 FSR。先执行 isolate.txt，首次未枚举到 CH340K，未打开串口。再用 resume.txt 等待 COM6，加载 capture.txt。执行 python3 .local/experiments/061_seat_led_isolate/verify.py .local/experiments/061_seat_led_isolate。

15:00:21–15:00:31，复位后 284 ms 锁存全低，444 ms GPIO10 高，464 ms 进入 FREE，473 ms 绿路高，497 ms OLED 首帧 FREE / EMPTY。五条采集摘要均为高，用户确认 SSL 拔下和实屏 FREE。Q-013 持续。相同固件下移除 SSL 后恢复，支持右槽整插引入干扰，未测具体走线、输入电压或导通。

## 证据

工作树 .local/experiments/061_seat_led_isolate/ 与主工作树 .local/backups/20261231-seat-led/061_seat_led_isolate/ 各校验 14 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-150021-906.raw | 5964 | 0b8c7823e90f9a021c959fe6c91a22293204b56ccb97514b5aa76cfe799ec447 |
| 20261231-150021-906.visual.txt | 82 | 1df312fb73289fc6fe676be8602192c3878371f2ccce8cdba32fd5e480730c30 |
| wiring.txt | 41 | 00d1aef259cf19065670ff04c21e131c3b5d9ac3ca2b3afe1bd952d2c08bcde0 |
| verification.txt | 711 | d578befa796da85f2c8653a857f573e467f1d9c60cb9fe4390ddf383bf19d963 |
