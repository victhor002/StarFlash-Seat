# 实验 057 · 下载前串口版本不符

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 用 ReadAllText 和 ScriptBlock 加载 capture.txt。COM6 只读，115200、8N1、无流控、DTR/RTS 关。弹窗提示松开 USER 和 FSR、短按一次 RST。在 14:48 用户窗口反馈后核对实际版本。14:48:52.279–14:48:56.485，4206 ms。执行 python3 .local/experiments/057_seat_led_serial/verify.py，按第 9 行 boot. 分段。第 48 行 SeatManager、第 49 行 SeatUser 仍为 [049](../049_seat_oled_build/EXPERIMENT.md) SF-D4-OLED-01 FSR（同路径 1391572 B，SHA-256 53591033ac77438f88ccbe7560f5a503fbd76634bef8d801baee64684e512ca9）。遇版本不符中止，末行不完整，complete=false。早期 Flash、IRQ 53、LittleFS 和空任务告警可见。此时工具未见新成功记录，无法据此判定曾有下载失败。实际成功操作见 [058](../058_seat_led_flash/EXPERIMENT.md)。

## 证据

工作树 .local/experiments/057_seat_led_serial/ 与主工作树 .local/backups/20261231-seat-led/057_seat_led_serial/ 各校验 11 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-144852-257.raw | 2872 | 5793d4fbbbe3d30aaccde09aab4956868d5a401b920f1bcb0305aa611ae3185f |
| 20261231-144852-257.events.csv | 183 | 160c78b9056476fbc94885163afa33d4e0173d820227e6d8d24e40d6001a7c18 |
| verification.txt | 61 | 0df842bb1e0a2772bfc18e0abe95cbc818577137e24ed1a1fdd61f286ad38d24 |
