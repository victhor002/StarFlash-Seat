# 实验 058 · 用户手动下载 055 两项包

2026-12-31（UTC+8），WSL2、Windows PowerShell 5.1.26100.10248、Python 3.10.12，HH-D01，WS63，标称 4 MB Flash，CH340K COM6。feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，D4.2 源码、测试与记录整理中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。

本轮目标为 [055](../055_seat_led_build/EXPERIMENT.md) real_led，SF-D4-LED-01 FSR，副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393236 B，SHA-256 688344a26e3bc6b841b258aa24ded37bf76f473510e4a55d029078a8ad5c2b96。

用户亲自操作 BurnTool 5.0.39，提示 WS63、COM6、921600、normal、Auto burn 关闭、Connect 后复位再单次 Send file。按 [056](../056_seat_led_preflight/EXPERIMENT.md) 复核工具和产品。Windows 用 powershell.exe -NoProfile -NonInteractive -Command 加载 burn-window.txt，只读观察窗口。工作树根执行 python3 .local/experiments/058_seat_led_flash/verify.py。

- optLog 记录 14:50:18–14:50:48 成功，COM6、对应产品路径及两项镜像。工具主日志相对 056 新增一次 921600，芯片、WS63 与串口配置三文件逐字节相同。三次窗口采样重叠，末帧一次 StartBurn，normal、Loader 0x7AC0、load loaderboot succeed、Flash Init Succ!、Ready for download、All images burn successfully，日志出现三条 secure verify disable!。未独立取得 Auto burn 勾选状态或应用长度的 GUI 回显。
- 按包核对 root_loaderboot_sign.bin 类型 0，ws63-liteos-app-sign.bin 类型 1，应用 0x230000、0x14C700 B，4 KiB 对齐估计物理 [0x030000, 0x17D000)，不含启动分区和 NV。未测实际擦除范围、未回读 Flash。回退见 056，重试与恢复仍由用户执行。运行版本见 [059](../059_seat_led_serial/EXPERIMENT.md)。

## 证据

工作树 .local/experiments/058_seat_led_flash/ 与主工作树 .local/backups/20261231-seat-led/058_seat_led_flash/ 各校验 12 项。完整清单、绝对路径和命令见 manifest.txt、commands.txt。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| optLog_20261231144956.txt | 468 | cbe58f770fc0417a94fba63c836787f71c495f7eb22eee09c9025ae59269a516 |
| log.txt | 3322 | 4e6cb556afac5503fbf48288e7c887457989ad12b7904175a6c22c8e68a81d2d |
| burn-read.txt | 2104 | 6d3e7599ea2d2b003a9ec4894d9c9c71d6cfd38fb3e95943ec493a7a97b01730 |
| verification.txt | 71 | b01e434090ecbbfd443ba3eaa9bd06faec600cbb43645f33d49ca3794bf1d2d1 |
