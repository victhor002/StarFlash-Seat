# 实验 099 · 用户下载 098 SF-D5-HH-CLIENT-02

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。HiHope HH-D01，小熊派运行 092，用户确认已断电隔离 EXB 和 FSR，双板各接独立 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，PowerShell 5.1.26100.10248、Python 3.10.12。

用户在 BurnTool 5.0.39 写入 [098 两项包](../098_sle_client_read/EXPERIMENT.md)，HH-D01_098_SF-D5-HH-CLIENT-02_load_only.fwpkg，1386900 B，SHA-256 `47f07169e23b5ac773ffe389f17c6e78e2ee20319cce15bde377ec85d3181e0b`。19:50:35–19:51:07，COM6、921600、normal，ChipTypeId 13。Loader 加载 0x7AC0，应用 0x230000、长度 0x14AE40，预计 4 KiB 对齐物理 [0x030000,0x17B000)。无独立启动区或 NV 写入项，实际扇区未回读。下载成功。

同编号私有目录保存窗口与工具原件，按 command.txt 使用 PowerShell -NoProfile -NonInteractive 载入 window.txt，只读采样。执行 bash verify.sh，按完整路径、端口及两镜像名检查 optLog，核对主日志与配置。与 090 同一 optLog 追加成功，窗口一次 StartBurn、Ready for download、All images burn successfully、Disconnect、Execution Successful，三条 secure verify disable。gui.txt 1085 B，SHA-256 `1f20a91eec2f89f7c0ff4c01f4cc39863d6b8c9a0b841c5097acbd796e487b20`，optLog 1850 B，SHA-256 `760150d452a785c8a00d9a2800515e33fcc8b722d5b72105f837cec495102bcd`。Auto burn 要求关闭，实际勾选状态未单独取证。启动单独记录。
