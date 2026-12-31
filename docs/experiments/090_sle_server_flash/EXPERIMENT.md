# 实验 090 · 用户下载 088 SF-D5-BEARPI-SERVER-01

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。BearPi-Pico H3863 RevA01，HH-D01 保持 069，用户确认已断电隔离 EXB 和 FSR，双板各接独立 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，PowerShell 5.1.26100.10248、Python 3.10.12。

用户在 BurnTool 5.0.39 写入 [088 两项包](../088_sle_server/EXPERIMENT.md)，BearPi-H3863_088_SF-D5-BEARPI-SERVER-01_load_only.fwpkg，1315156 B，SHA-256 `40b757a50115372b66537d30871a8b4c6cb92a79c089103e4bac06d0059ee46f`。19:31:47–19:32:12，COM7、921600、normal，ChipTypeId 13。Loader 加载 0x7AC0，应用 0x230000、长度 0x139600，预计 4 KiB 对齐物理 [0x030000,0x16A000)。无独立启动区或 NV 写入项，实际扇区未回读。下载成功，应用问题见 [091](../091_sle_server_boot/EXPERIMENT.md)。

同编号私有目录保存窗口与工具原件，按 command.txt 使用 PowerShell -NoProfile -NonInteractive 载入 window.txt，只读采样。执行 bash verify.sh，按完整路径、端口及两镜像名检查 optLog，核对主日志与配置。窗口一次 StartBurn、Ready for download、All images burn successfully、Disconnect、Execution Successful，三条 secure verify disable。gui.txt 1088 B，SHA-256 `f99e66e532a7bbf0d56be112f7b29d2f07c76fa378ce5986de8564107b3aa489`，optLog 532 B，SHA-256 `221f83cd146a1d7f9474384c50745c7b5d03ff08b7e8ca665cdc2e78c5d7d00e`。Auto burn 要求关闭，实际勾选状态未单独取证。启动单独记录。
