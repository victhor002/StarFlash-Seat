# 实验 072 · 整插版空槽启动

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393556 B，SHA-256 58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c，real_slot，SF-D4-SLOT-01 FSR。

Windows PowerShell 5.1.26100.10248 使用 powershell.exe -NoProfile -NonInteractive -Command，按 command.txt 加载 capture.txt。CH340K COM6 只读，115200、8N1、无流控，DTR/RTS 关。按弹窗短按一次 RST，执行 python3 .local/experiments/072_seat_slot_serial/verify.py .local/experiments/072_seat_slot_serial。15:43:21–15:43:31，57 块、7 个标记。

核实 [071](../071_seat_slot_flash/EXPERIMENT.md) 的运行版本，右槽和 FSR 断开，中槽 OLED。六任务启动，BEEP10_low=1、RED11_low=1，11/07/08 均 mux=0 dir=0，GPIO02 pull=UP。291 ms OFF、471 ms FREE、479 ms GREEN、504 ms 首帧。用户确认实屏 FREE。P02 开路与空载都能读高。Q-013 的 IRQ 53、46 和 LittleFS 告警持续。

## 证据

工作树 .local/experiments/072_seat_slot_serial/ 与主工作树 .local/backups/20261231-seat-led/072_seat_slot_serial/ 各校验 11 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261231-154321-346.raw | 6399 | cefe0957957afc2bdcb4650ac8ab2b14aba26cbe1eabc0b647ba0fb8cdf93166 |
| 20261231-154321-346.visual.txt | 85 | c94a2e7e5bb086610448df26e92c8e84721b37c5d3d51ced88c7dcbd100652f3 |
| verification.txt | 716 | 8f8d01dbce23eea9d26f1c2bc832d0fac0d949819f3ded8dc72345fdde50250f |
