# 实验 015 · HH-D01 单次下载 SF-014-01

2026-12-30（UTC+8）。**BurnTool 报告 SF-014-01 两项包下载成功。** [D-020](../../DECISIONS_AND_OPEN_QUESTIONS.md) 单次授权已使用。主日志于 15:23:57.951 记录下载速率，15:29:24 已读到完成回显。准确完成时间未记录。应用启动和按键另见[实验 016](../016_button_serial/EXPERIMENT.md)。

## 固件与授权

- 润和 HiHope HH-D01，WS63 系列，规格书标称 4 MB Flash。实际 Flash ID、容量和 PCB 修订待核。沿用 [014](../014_button_build/EXPERIMENT.md) 的 OpenHarmony 5.1.0.108、nearlink_dk_3863、sdkv102 1.10.102、LiteOS 208.5.0、ohos-build 1.0.0、RISC-V GCC 7.3.0（ver105.010）、ws63-liteos-app。此次未重新构建。
- 仅限 SDK 副本下 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,836 字节，SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`。按 [014 镜像表](../014_button_build/EXPERIMENT.md#下载候选与恢复依据)，Type 0 Loader 大小 0x7AC0，Type 1 应用地址 0x230000、大小 0x148EC0。按 4 KiB 扇区估算覆盖映射 `[0x230000, 0x379000)`，物理 `[0x030000, 0x179000)`。可能留有 011 的末扇区。无启动区、NV 或 eFuse 写入镜像，实际擦写未回读，未独立验签。
- 限同板 BurnTool 5.0.39、WS63、CH340K COM6、921600、normal，Auto burn 关，Auto disconnect 开，单次手动。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停并保存窗口和日志，重试、恢复 011 或 007 均需另行授权。成功后另记实验 016。

## 下载前核验

1. 15:16:18 在按键工作树执行 `git rev-parse HEAD`、`git status --short --branch -uall`、`git diff --stat` 和 `git diff --cached --stat`。分支 feat/user-button，HEAD `a25e257dea2609ae69ebbf64d6b5f402c4b33241`，工作区与暂存区干净。
2. `sha256sum -c --quiet` 核对 014 原件 49 项及副本、归档各 9 项产物。在共享仓库根运行 `python3 .local/experiments/014_button_build/verify-package.py`，输出与 014 逐字节一致，含两版恢复包。上次使用的 Windows BurnTool.exe 哈希与 002 一致，配置文件记录 WS63（13）和 921600。
3. 15:16:38 用 `powershell.exe -NoProfile -NonInteractive -Command` 加载本地 windows-command.txt。Get-FileHash 复核 014 副本和归档及 011、007 恢复包均相符。Get-CimInstance 显示 USB-SERIAL CH340K (COM6) 状态 OK，Get-Process 检出 BurnTool 进程 0。
4. 15:22:13–19 再次运行上述命令和只读 UI Automation 查询。COM6 状态 OK，唯一 BurnTool 进程于 15:19:54.998 启动，程序哈希、固件路径、四份包哈希、COM6 和 normal 均匹配。配置文件仍为 WS63、921600。用户装包截图显示 Auto burn 关闭、Auto disconnect 开启，eFuse 框空白，两行均勾选，索引、大小、地址和类型与 014 两项表相符。按钮为 Connect，进度 0%，回显空白。此时主日志与启动前相同，新操作日志仅有启动信息。截图无法确认实物接线。

本地原件在 `.local/experiments/015_button_flash/before-burn/`，含配置、既有日志基线、命令和 checksums.sha256。公开摘要省略个人路径、设备标识及原始日志。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| initial-state.txt | 290 | `743a9c0901ca043e88ac5be44846f35e7243e920a424d1575a6e18424fc85639` |
| package-check.txt | 3416 | `1e7e01a910ad6ac02dab3a492b7509b5e6b48098d1d7081c75dd3fa62163e2fe` |
| windows-check.txt | 484 | `bc1efd0c2b3ac2401a8b4bb8ac77d208628ea7575fa9d430572798259683a2e6` |
| log.txt | 1661 | `2c2f518a0331f9a631001f96f25ac56cedefff0e45eb5c62e4bcc09be3165789` |

装包时的原件另存同级 `loaded/`，包含窗口查询、配置和日志快照，已核对独立校验清单。截图与完整路径仅在本地保留。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| loaded.png | 80262 | `3ecc1493ca62d901151ed3b68f74f2b8fbe3f9992d367dd31b298068a880655f` |
| windows-gui.txt | 813 | `f476e5b2c1838a5652542a59da5294d030059dd976852e0996381df98f1f6688` |
| optLog_20261230151955.txt | 89 | `bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28` |

## 下载结果

1. Windows BurnTool 5.0.39 单板 GUI。现场指导顺序为关闭 Auto burn，Connect、短按 RST、打断成功后手动 Send file 一次。结果截图中 Auto burn 仍关闭、Auto disconnect 开启，进度显示 0%，按钮已回到 Connect。用户提供的窗口截图与只读 UI Automation 提取的回显一致。物理按键及点击次数没有独立计时。
2. 15:29:18–24 重用下载前的 PowerShell 查询。进程启动时间和 EXE 哈希与装包时相同。Windows 确认 CH340K（COM6）状态 OK，下载前后四份包哈希一致。再次运行 014 的 verify-package.py，结果与下载前逐字节相同。
3. `after-burn/windows-gui.txt` 第 22–32 行匹配目标路径、COM6、normal、两个镜像名及唯一一条 StartBurn。第 33–40 行可见 Loader 大小 0x7AC0、加载成功、三条 secure verify disable 和 Flash Init Succ!。第 44–55 行显示 0x148EC0、Execution Successful、All images burn successfully、Disconnect、Reset device 和 update_reset_count 0x1。未见超时、Load Fail 或第二段写入。未独立验签或回读 Flash，复位回显无法证明新应用启动。
4. 对比装包快照，主日志第 18 行新增 921600，操作日志当时只有软件启动记录，无法单独据此统计下载次数。现场证据保存在同级 `after-burn/`，含命令输出、截图和两份原始工具日志。公开摘要省略完整路径和原图。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| config_chip_type_ws63.ini | 32 | `609adc21fb2445fae003e9c46e1f6940a7dd809f0c70f2f6d3b00c02ef0dc238` |
| config_setting.ini | 95 | `765bf3f8d56fa40ee7db047d6a8ae268bd414194430a8ebbee6327cda3f293be` |
| log.txt | 1778 | `50b2b61f9f9e16fdc97c9325e5604558a53c24ebcd632617745f8d92b1475724` |
| optLog_20261230151955.txt | 89 | `bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28` |
| package-check.txt | 3416 | `1e7e01a910ad6ac02dab3a492b7509b5e6b48098d1d7081c75dd3fa62163e2fe` |
| result.png | 92327 | `3866e3dcd198b93b61cdd9f9b5c4d3ef6e8f545588c47d4aad4bf3f3dc86c03a` |
| windows-gui.txt | 1507 | `daaf4831def74f3980736bee74237a821394cc0e048095fddfaaea7685d000d8` |

15:32:00.754 工具退出，最终日志归档于同级 `closed/`。两份原件均保留下载后快照的全部字节，仅追加软件关闭信息。GB18030 解码的 optLog 仅记启停。下载判定依据为窗口回显、镜像大小、包哈希与主日志速率。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| log.txt | 1854 | `8be74a6b870d8448cf9daadcd3d9f7261ad0cbdb7f342f47114af07383632a1b` |
| optLog_20261230151955.txt | 178 | `1d2010049c2ddb41a0d485d60df35731cdb9c450ff34761dae135b3d80849dd5` |
