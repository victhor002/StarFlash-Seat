# 实验 095 · 用户下载 089 SF-D5-HH-CLIENT-01

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。HiHope HH-D01，小熊派已断开 USB，用户确认已断电隔离 EXB 和 FSR，双板各接独立 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，PowerShell 5.1.26100.10248、Python 3.10.12。

用户在 BurnTool 5.0.39 写入 [089 两项包](../089_sle_client/EXPERIMENT.md)，HH-D01_089_SF-D5-HH-CLIENT-01_load_only.fwpkg，1386708 B，SHA-256 `df1e8890391ef74ab7454a1b7e2fc490faafe3a758c0c6a9b353f163dd8d1695`。19:42:15–19:42:47，COM6、921600、normal，ChipTypeId 13。Loader 加载 0x7AC0，应用 0x230000、长度 0x14AD80，预计 4 KiB 对齐物理 [0x030000,0x17B000)。无独立启动区或 NV 写入项，实际扇区未回读。19:40:31 用户确认断开小熊派，19:40:46 复查仅 CH340K COM6。

同编号私有目录保存窗口与工具原件，按 command.txt 使用 PowerShell -NoProfile -NonInteractive 载入 window.txt，只读采样。执行 bash verify.sh，按完整路径、端口及两镜像名检查 optLog，核对主日志与配置。与 090 同一 optLog 追加 089 成功，窗口一次 StartBurn、Ready for download、All images burn successfully、Disconnect、Execution Successful，三条 secure verify disable。gui.txt 1080 B，SHA-256 `05fa93e80d9b89469804ff517e424d68e7e2ec7f457f5332599b04f87e34ceac`，optLog 1412 B，SHA-256 `a1a52fd5e91ad80ef7f49a6449a4981d05afffcc1bba5d23bd1b1e00dc84e3c9`。Auto burn 要求关闭，实际勾选状态未单独取证。启动单独记录。
