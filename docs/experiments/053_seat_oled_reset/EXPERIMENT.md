# 实验 053 · 049 固件 OLED 连续三次 RST 复测

2026-12-31（UTC+8），WSL2，feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，暂存区空。目标 HH-D01，WS63，标称 4 MB Flash。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。采集时工作树干净。Windows PowerShell 5.1.26100.10248，CH340K COM6，Python 3.10.12。

复测 [051](../051_seat_oled_serial/EXPERIMENT.md) 的 I²C ACK 错误。沿用 [050](../050_seat_oled_flash/EXPERIMENT.md) 已写入的 [049](../049_seat_oled_build/EXPERIMENT.md) real_oled，SF-D4-OLED-01 FSR。复核副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1391572 B，SHA-256 53591033ac77438f88ccbe7560f5a503fbd76634bef8d801baee64684e512ca9。按 [052](../052_seat_oled_live/EXPERIMENT.md) 条件提示保持 OLED GPIO15/16、FSR GPIO10 和 USER GPIO13，空载复位。

Windows 执行 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 设置私有目录并用 ReadAllText 和 ScriptBlock 加载 capture.txt。115200、8N1、无流控、DTR/RTS 关闭，仅读取。14:24:11 打开，每次按一次 RST，检出 boot. 后再采约 6.5 s，目视弹窗逐轮记录，14:25:40 完成最后一次确认，脚本退出释放端口。在工作树根执行 python3 -u .local/experiments/053_seat_oled_reset/verify.py，结果见 verification.txt。

| 轮次 | 收到启动标记 | 跳过复位前字节 | OFFLINE / FREE / 首帧（板端 ms） | 实屏 FREE |
| --- | --- | ---: | --- | --- |
| 1 | 14:25:04.861 | 17908 | 198 / 456 / 470 | Yes |
| 2 | 14:25:19.421 | 1860 | 198 / 456 / 470 | Yes |
| 3 | 14:25:33.291 | 1561 | 198 / 456 / 470 | Yes |

三次各有一次启动、五项任务成功、首帧 seq=2 FREE / EMPTY DATA_READY，0x80001314 复现 0/3。复位前的旧业务输出单独排除。Q-013 的早期 Flash 0x80001341、IRQ 53/46、LittleFS 和优先级参数告警持续。未冷启动、测波形或确定 051 根因。

## 证据

工作树 .local/experiments/053_seat_oled_reset/ 与主工作树 .local/backups/20261231-seat-led/053_seat_oled_reset/ 均通过 sha256sum -c checksums.sha256（各 10 项）。绝对路径和完整清单见 manifest.txt，原始文件和脚本仅留本地。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| boot1.raw | 22766 | 8a831f7c075beb4065afd46223a1afc0f5c320b46b81f1215317dbd74e6fe617 |
| boot2.raw | 6718 | 544478b7b0ec3a79e5ceac6bb4fc45b35b797cfa36a295cafcd3e938fe7a8f73 |
| boot3.raw | 6419 | 0876a033229f3412892abdae9e4042482a5cc4d4155dc7a361cb112685bffcae |
| events.txt | 635 | 51688dcfe3716ea447024696dfbff7cdf142c9dde4689b02d8cd40f89025917f |
| verification.txt | 3113 | 55310da091eea0540a562c09e9736d761c8f21fdd2f50872d0bcbda90104e1d8 |
