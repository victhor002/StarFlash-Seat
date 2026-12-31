# 实验 105 · 用户下载 104 SF-D5-HH-CLIENT-03

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。HiHope HH-D01，小熊派运行 092，用户确认已断电隔离 EXB 和 FSR，双板各接独立 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，PowerShell 5.1.26100.10248、Python 3.10.12。

用户在 BurnTool 5.0.39 写入 [104 两项包](../104_sle_client_recover/EXPERIMENT.md)，HH-D01_104_SF-D5-HH-CLIENT-03_load_only.fwpkg，1387348 B，SHA-256 `cb1431b806433bfd2feec2cf490f35cec98e41ab7e56c518a585b7e17af24ead`。20:02:00–20:02:38，COM6、921600、normal，ChipTypeId 13。Loader 加载 0x7AC0，应用 0x230000、长度 0x14B000，预计 4 KiB 对齐物理 [0x030000,0x17B000)。无独立启动区或 NV 写入项，实际扇区未回读。下载成功。

同编号私有目录保存窗口与工具原件，按 command.txt 使用 PowerShell -NoProfile -NonInteractive 载入 window.txt，只读采样。执行 bash verify.sh，按完整路径、端口及两镜像名检查 optLog，核对主日志与配置。原 optLog 追加一条成功，窗口 StartBurn、Ready for download、All images burn successfully、Disconnect、Execution Successful 各一次，secure verify disable 三次。gui.txt 1090 B，SHA-256 `f7e7555dd65d7282a057f7f273e0dc3ebe2e2e3545fb0179c8f06d3adfaca5fe`，optLog 2291 B，SHA-256 `5bba9290d5cfaf457c5352fbaec2aef4968e0036e5325de8301bf0da3cfe8b9f`。Auto burn 要求关闭，实际勾选状态未单独取证。启动单独记录。
