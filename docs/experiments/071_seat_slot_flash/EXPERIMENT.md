# 实验 071 · 用户单次下载整插版

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393556 B，SHA-256 58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c，real_slot，SF-D4-SLOT-01 FSR。

沿用 [070](../070_seat_slot_preflight/EXPERIMENT.md) 的断线条件和恢复方案。用户操作 Windows BurnTool 5.0.39，WS63、COM6、921600、normal，提示关闭 Auto burn、Connect 后复位再单次 Send file。Windows PowerShell 5.1.26100.10248 按 command.txt 载入 burn-window.txt 只读观察。工作树根执行 python3 .local/experiments/071_seat_slot_flash/verify.py .local/experiments/071_seat_slot_flash。

optLog 记录 15:39:15–15:39:50 成功，两个镜像，工具日志相对 070 新增一次 921600。15:40:05 初次窗口采样已见一次 StartBurn、Loader 0x7AC0、应用 0x14C840、All images burn successfully、Disconnect 和 Execution Successful。观察脚本只检测后续变化，复核首帧后启动 072。三条 secure verify disable!，Auto burn 值未独立取证。

Loader 仅加载，应用地址 0x230000，按 4 KiB 对齐估计物理 [0x030000, 0x17D000)。包不含启动区、分区表和 NV，实际擦除范围与 Flash 内容未读回。

## 证据

工作树 .local/experiments/071_seat_slot_flash/ 与主工作树 .local/backups/20261231-seat-led/071_seat_slot_flash/ 各校验 12 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| before.txt | 879 | f0f8e5716bbd8e924273bd7a92a13c2fd055ae24a2bf0faafc3f131669236855 |
| log.txt | 3515 | d62f240601a6aa0e5d88a96155dbcaafba11a32e4f4535817d25b89354a5a802 |
| optLog_20261231153848.txt | 468 | 769ce270b59d3c1d3dc014bc9c5e85fb5ec01ec9d15549713233a5825a807f46 |
| verification.txt | 71 | b01e434090ecbbfd443ba3eaa9bd06faec600cbb43645f33d49ca3794bf1d2d1 |
