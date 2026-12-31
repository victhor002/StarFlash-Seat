# 实验 060 · EXB 三板整插，空载进入异常

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。目标是逐灯核对。采集前按 wire.txt 引导接线，现场点击就绪。中止后用 askwire.txt 和聊天补核实际接法。主控、OLED、SSL 分别整插在 EXB_3863_V0 左、中、右，现场确认 FSR 松开，061 进一步确认两轮均接 FSR。按下第二次 RST 为用户手动操作。

14:54:15–14:54:24，执行 python3 .local/experiments/060_seat_led_lights/verify.py。按 boot. 排除前段，第 9 行开始，第 107 行第二次启动，捕获第二个 APP 标记后停止。GPIO07/02/08 模式 0，284 ms OFF，497 ms 写入 OFFLINE 帧。684–5724 ms 六次采集摘要 GPIO10 均为低。704 ms OFFLINE → ABNORMAL / UNAUTHORIZED_LOAD，714 ms 开始红路高，744 ms OLED 写入 ABNORMAL。GPIO07 的高沿间隔依次 1000、990、1030、990、990 ms。

用户明确观察到 OLED 显示 ABNORMAL、红灯常亮、黄灯闪。与预期灯色不符，未通过互斥验收。回读表示逻辑输出，不足以推定槽位的实际颜色或 GPIO10 的负载来源。Q-013 仍见早期告警。后续只移除右槽见 [061](../061_seat_led_isolate/EXPERIMENT.md)。

## 证据

工作树 .local/experiments/060_seat_led_lights/ 与主工作树 .local/backups/20261231-seat-led/060_seat_led_lights/ 各校验 15 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-145415-042.raw | 8364 | 0bdbdc885051756f9b5d7b52fcc4531585b944826253c147ca46aab9be4551b6 |
| feedback.txt | 908 | 3146d7f2687d493500b878babe7c10b76da44c73ce6197e65542c8cfb9fae791 |
| verification.txt | 351 | e25a5d5d1467a7d2a93c6b482f202a2d550133ab44aaf6d9afc77d4d87aab6c7 |
