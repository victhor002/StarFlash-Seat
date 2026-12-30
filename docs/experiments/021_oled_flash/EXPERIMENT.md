# 实验 021 · HH-D01 单次手动下载 SF-020-01

2026-12-30（UTC+8）。在已完成 USER 验证的同一块 HH-D01 上下载[实验 020](../020_oled_build/EXPERIMENT.md)的独立 OLED 应用。**BurnTool 报告两项下载成功，D-021 单次授权已使用。** 由 SF-014-01 切换到 SF-020-01，实板启动与画面见[实验 022](../022_oled_serial/EXPERIMENT.md)。

## 范围

- HiHope HH-D01，WS63 系列，标称 4 MB Flash。用户已现场确认[四线连接](../../HARDWARE_BUDGET.md#oled-独立显示)。沿用 sdkv102 1.10.102、nearlink_dk_3863、liteos_m、RISC-V GCC 7.3.0 ver105.010、ohos-build 1.0.0、ws63-liteos-app 的 020 产物。
- 仅 SDK 工作副本下 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1,381,012 字节，SHA-256 da5cbb73c05fb58eaf76289996cee86b31a5ac42f1a75d5e1b42ac7da033b4e5。Type 0 Loader 长 0x7AC0，Type 1 应用地址 0x230000、长 0x149740。按 4 KiB 估算映射 [0x230000, 0x37A000)，物理 [0x030000, 0x17A000)。包内无启动区、NV、eFuse 写入镜像。未回读板上分区或独立验签，运行期 NV 行为待核。
- BurnTool 5.0.39、WS63、CH340K COM6、921600、normal、Auto burn 关、Auto disconnect 开。只限一次手动下载。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停并保存回显与日志，重试或恢复均需另行授权。首选恢复包为归档的 014 两项包。

## 下载前核验

1. 16:29:11 在 feat/oled-display 工作树执行 git rev-parse HEAD、git status --short --branch -uall、git diff --stat 和 git diff --cached --stat。HEAD 为 fbce86b4990b255e728d05222e8f1affaf2f64a6，12 份文档修改，020 的两份记录和两份应用文件未跟踪，暂存区为空。
2. sha256sum -c 核对 020 原件 60/60，副本与归档各 9/9，previous-014 为 9/9。执行 python3 .local/experiments/020_oled_build/verify-package.py，输出与 020 相同，含 014、011、007 恢复包。Windows 工具目录的配置文件中芯片 ID 13，波特率 921600。
3. 16:29:38 用 powershell.exe -NoProfile -NonInteractive -Command 执行本地 windows-command.txt。Get-FileHash 核对五份包。Get-CimInstance 确认 USB-SERIAL CH340K (COM6) 状态 OK。Get-Process 返回一个 BurnTool，16:27:20 启动，EXE 哈希与 002 记录一致。16:30:08 只读查询窗口，见 COM6 和 normal，尚无法确认装包路径、两行镜像及勾选状态。

本地原件在 .local/experiments/021_oled_flash/before-burn/，另存于私有备份目录。下载前两份清单各通过 10/10。首次窗口查询另存 ui-163008/。公开记录省略原始日志和个人路径。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| initial-state.txt | 2059 | `9801f0a4628945099c9b156013ecc804b0cc31d54259810df566031b50cf107b` |
| package-check.txt | 3980 | `6c7debc24bdb51de3361bd0e60335331f9bab266b27716c2f5f6b5a1b5584604` |
| windows-check.txt | 660 | `0396eedeca662ceedcf19d0cccd3df3b50b56c4a9f44f11ceb9bd897d349c1e1` |
| checksums.sha256 | 845 | `17ebe463a95c7442b2b1b5849d2ebf0259758088d16906d9b5ca38547c09f25a` |

## 装包核对

16:35:44–50（UTC+8）复用上述 PowerShell 命令及只读 UI Automation 查询。COM6 正常，唯一 BurnTool 进程的启动时间、程序哈希、五份包大小与哈希匹配。窗口完整路径指向 SDK 副本的 020 两项包。用户截图中 COM6、normal、Auto burn 关、Auto disconnect 开，eFuse 栏空白。仅两行勾选，索引 0x74、0x7B44，大小、烧录地址、烧录长度与类型均符合 [020 镜像表](../020_oled_build/EXPERIMENT.md#烧录前复核与恢复)。按钮为 Connect，进度 0%，回显区空白。两份配置、主日志与本次操作日志均与下载前快照一致。此时未见本次写入记录。

本地 loaded/ 的装包原件和备份各 7/7 通过。截图仅本地留存。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| loaded.png | 80319 | `7bccebb8e4e2096f4fab4a18f2487fd136436409c14562052df7c416ea793965` |
| windows-gui.txt | 892 | `32ecf424be66e15f707bf682fad580238c7da9a495bb0f86bcb8e0e17cebbefb` |
| checksums.sha256 | 582 | `f4f9171b2b2202daaeebd80d3d0bc7e0c27ab8bc05cbaf6396df681f66d18bca` |

## 下载与退出

1. 用户确认授权实验 021 后，按装包界面手动 Connect、短按 RST、Send file 一次。装包核对与结果读取之间，主日志 16:38:24.273 新增一条 921600 记录。工具日志缺少精确的传输起止时间。
2. 16:44:48–54 用 `powershell.exe -NoProfile -NonInteractive -Command` 运行 after-burn/gui-query.txt。进程、EXE 哈希、COM6、normal、完整包路径和五份文件哈希匹配。用户截图与窗口文本对应。Auto burn 关闭、Auto disconnect 开启，镜像表仍为装包时两行。进度回到 0%，按钮恢复 Connect。
3. 窗口只有一段 `StartBurn`，Loader 长 0x7AC0，报告加载成功。其后有三条 `secure verify disable!`、`Flash Init Succ!`、`Ready for download`，应用长 0x149740。随后为 `Execution Successful`、`All images burn successfully`、Disconnect、Reset device 和 `update_reset_count 0x1`。未见失败或重试回显。成功判据来自窗口和截图。Loader 的 Flash 初始化成功与 022 早期启动告警属于不同阶段。
4. 重跑 `python3 .local/experiments/020_oled_build/verify-package.py`，与下载前逐字节一致。16:46:21 主日志记录退出值 0，optLog 仅记工具启停。配置与装包时相同。没有独立 Flash 回读、实际擦写边界或运行期 NV 差分证据。后续写入、重试与恢复需新授权。

同一私有目录 after-burn/、exit/ 分别保存成功时与退出后的快照，另存于主目录 `.local/backups/20261230-oled/021_oled_flash/`。两处 `sha256sum -c checksums.sha256` 分别通过 8/8、4/4。

| 本地原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| after-burn/success.png | 92409 | `c4b7f521a4746d39f0ad7ef2ea80062406dbaf10c6a580973adf4b31950f7d4c` |
| after-burn/windows-gui.txt | 1577 | `5af7b83591650263276a9a2b25342863d4cff6fd00fab543704adf634752fe33` |
| after-burn/log.txt | 1971 | `f4af65c169144ad903a1176df86841ccdc3b068406b8236a8d20b6b868e86a9d` |
| after-burn/optLog_20261230162720.txt | 89 | `bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28` |
| after-burn/package-check.txt | 3980 | `6c7debc24bdb51de3361bd0e60335331f9bab266b27716c2f5f6b5a1b5584604` |
| after-burn/checksums.sha256 | 667 | `3b17124bfa3679b6630aaeedceaae38411571e0456101cde48b2d2b333a710b9` |
| exit/log.txt | 2047 | `8e5e901fa7819efa6e04c8b26947011b6d9b0a3554375d2d1b5f0b723838f608` |
| exit/optLog_20261230162720.txt | 178 | `1d2010049c2ddb41a0d485d60df35731cdb9c450ff34761dae135b3d80849dd5` |
| exit/checksums.sha256 | 343 | `df59079f082c348c00e0f6d020ba5bc1a6a472291248bf965dc9c7a6c3ae45af` |
