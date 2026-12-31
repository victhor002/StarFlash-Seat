# 实验 093 · 用户下载 092 SF-D5-BEARPI-SERVER-02

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。BearPi-Pico H3863 RevA01，HH-D01 保持 069，用户确认已断电隔离 EXB 和 FSR，双板各接独立 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，PowerShell 5.1.26100.10248、Python 3.10.12。

用户在 BurnTool 5.0.39 写入 [092 两项包](../092_sle_server_ops/EXPERIMENT.md)，BearPi-H3863_092_SF-D5-BEARPI-SERVER-02_load_only.fwpkg，1315156 B，SHA-256 `64fb11ab419e08d68b040f8fa93a825461683294e5a555b6f7d5a3867e3587b9`。19:37:40–19:38:11，COM7、921600、normal，ChipTypeId 13。Loader 加载 0x7AC0，应用 0x230000、长度 0x139600，预计 4 KiB 对齐物理 [0x030000,0x16A000)。无独立启动区或 NV 写入项，实际扇区未回读。下载成功。

同编号私有目录保存窗口与工具原件，按 command.txt 使用 PowerShell -NoProfile -NonInteractive 载入 window.txt，只读采样。执行 bash verify.sh，按完整路径、端口及两镜像名检查 optLog，核对主日志与配置。与 090 同一 optLog 追加 092 成功记录，当前窗口一次 StartBurn、Ready for download、All images burn successfully、Disconnect、Execution Successful，三条 secure verify disable。gui.txt 1094 B，SHA-256 `4b591be8fe21b242b1485686d034c4d3d992dde04408ef5471424ebf11037e83`。optLog 979 B，SHA-256 `45f0c0987aee47aba6b2d30e1f1ac0053fe4aa7db178c4483f6d70013a5ee0cf`。Auto burn 要求关闭，实际勾选状态未单独取证。启动单独记录。
