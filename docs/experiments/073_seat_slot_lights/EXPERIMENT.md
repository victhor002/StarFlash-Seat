# 实验 073 · SSL 整插逐灯与复位观察

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393556 B，SHA-256 58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c，real_slot，SF-D4-SLOT-01 FSR。

Windows PowerShell 5.1.26100.10248 使用 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 加载 wire.txt 再加载 capture.txt。CH340K COM6 只读，115200、8N1、无流控，DTR/RTS 关。按弹窗短按一次 RST，执行 python3 .local/experiments/073_seat_slot_lights/verify.py .local/experiments/073_seat_slot_lights。15:47:03–15:47:26，140 块、17 个标记。

[072](../072_seat_slot_serial/EXPERIMENT.md) 确认版本后，用户按提示断电，EXB_3863_V0 左座 HH-D01、中槽 OLED、右槽 SSL VER.A 整插，移除原 SSL 五线，FSR 接 P02 和 GND，点击就绪。检查空载、预约、签到、入座、直接离座、确认恢复。P10 和 P11 应用入口均下拉读低，11/07/08 接管前均为 GPIO 输入。管理摘要 23 条、OLED 12 帧、灯路 12 条。Q-013 持续。

| 板端 ms | 输出回读与现场确认 |
| ---: | --- |
| 291 / 479 | 启动 OFF，空载仅绿 |
| 5971 | 预约仅黄，签到保持黄 |
| 10501 | 按住 FSR 入座仅红 |
| 13621 起 | 释放后红与灭交替，红起点间隔 1000、990、990 ms |
| 17072 | USER 解除，恢复仅绿 |

用户确认三色互斥、上电、复位及运行无蜂鸣，另确认复位时红灯短亮。SDK 启动阶段先设置 GPIO11 上拉，应用入口才下拉。瞬态发生时点、时长和因果关系未用仪表测量。实灯支持红 11、黄 07、绿 08 的业务分配。未测 BEEP 的物理通断。

## 证据

工作树 .local/experiments/073_seat_slot_lights/ 与主工作树 .local/backups/20261231-seat-led/073_seat_slot_lights/ 各校验 13 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-154703-166.raw | 13947 | 422a7f3176819d16743a242ed8168cd286a5cc1d36e0856863dd7839059e73c8 |
| 20261231-154703-166.visual.txt | 437 | bd303e50df8f68ea4c96c022fcf220fc77caa37e46bc328afda8d5277cd7114e |
| verification.txt | 1494 | 6666966b19ab23441ffc18a57a62501313b3613d5a8b8b51e971a17f34e8919e |
| wiring.txt | 42 | ac0c3853cc368fd5b946643bf04f6d98a25ccb66b5004ebb9b2bc0d43f56d867 |
