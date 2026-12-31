# 实验 070 · 整插版下载前核对

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393556 B，SHA-256 58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c，real_slot，SF-D4-SLOT-01 FSR。

工作树根执行 python3 -u .local/experiments/070_seat_slot_preflight/preflight.py，Windows PowerShell 5.1.26100.10248 用 powershell.exe -NoProfile -NonInteractive -Command 载入 prepare.txt。核对 069 原件及备份各 109 项、SDK 及归档各 9 项、当前输入输出 96 项和 067 同源 13 件。Windows Get-FileHash 与文件长度一致，用户弹窗确认断电移除 SSL 和 FSR 后保留主控、OLED，Get-CimInstance 核对 CH340K COM6 OK。

BurnTool 5.0.39、WS63 (13)、921600。按 D-039 提示 normal、Auto burn 关闭、仅两项包单次写入。Flash ID 和板上分区未读回。恢复选 068 私有 previous-055/ 下同相对路径的 [055](../055_seat_led_build/EXPERIMENT.md) 产品包，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。回退前断电移除 P02 上的 FSR 和右槽 SSL，用户恢复后核对版本再按 062 接线。

## 证据

工作树 .local/experiments/070_seat_slot_preflight/ 与主工作树 .local/backups/20261231-seat-led/070_seat_slot_preflight/ 各校验 13 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| preflight.txt | 3695 | 47dfe2bc91311220d760181c52faed339ba499d5329af2b33c5d32d1114b5eb3 |
| package-check.txt | 1932 | 7146d98cc8817bfb0795d0ec3b0a1c17eaca17b733cab32110acc670d0898102 |
| windows-result.txt | 318 | 836c9477a00b77fd9949c8212ebc35c8d26863a1b2b553e5a47e70450dcb94f7 |
