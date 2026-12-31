# 实验 110 · 用户下载 109 SF-D5-HH-CLIENT-04

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。HiHope HH-D01，小熊派运行 092，用户确认已断电隔离 EXB 和 FSR，双板各接独立 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，PowerShell 5.1.26100.10248、Python 3.10.12。

用户在 BurnTool 5.0.39 写入 [109 两项包](../109_sle_client_rebuild/EXPERIMENT.md)，HH-D01_109_SF-D5-HH-CLIENT-04_load_only.fwpkg，1387412 B，SHA-256 `7ca07bc7e1f1741c324747b34bee9b52aefd14445a4e9519d34a118a209ca388`。20:13:55–20:14:37，COM6、921600、normal，ChipTypeId 13。Loader 加载 0x7AC0，应用 0x230000、长度 0x14B040，预计 4 KiB 对齐物理 [0x030000,0x17C000)。无独立启动区或 NV 写入项，实际扇区未回读。下载成功。

同编号私有目录保存窗口与工具原件，按 command.txt 使用 PowerShell -NoProfile -NonInteractive 载入 window.txt，只读采样。执行 bash verify.sh，按完整路径、端口及两镜像名检查 optLog，核对主日志与配置。原 optLog 追加一条成功，窗口 StartBurn、Ready for download、All images burn successfully、Disconnect、Execution Successful 各一次，secure verify disable 三次。gui.txt 1091 B，SHA-256 `205ca434e5fe5dd24d7294fb432f350911f6092b4ccb06afe2d1fd0b567e1c0d`，optLog 2732 B，SHA-256 `46b724416cca12e999e211b8bbcdee58268b94bbcf7f60e68c0e36caad6320f8`。Auto burn 要求关闭，实际勾选状态未单独取证。启动单独记录。
