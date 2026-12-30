# 实验 026 · HH-D01 单次手动下载 SF-025-01

2026-12-30（UTC+8）。**BurnTool 报告一次下载成功，D-022 已使用。** 应用启动和红灯响应见[实验 027](../027_led_serial/EXPERIMENT.md)。

## 授权与目标

- 用户已确认[三线连接](../../HARDWARE_BUDGET.md#gpio07-与红绿灯板)，RST 空、3V3 红线、VIN 空、GND 棕线、GPIO07 接 SSL VER.A 的 RED。目标为当前 HiHope HH-D01，WS63 系列，厂商标称 4 MB Flash。下载前实板为 [SF-020-01](../022_oled_serial/EXPERIMENT.md)。D-022 仅限本次一次手动 normal 下载。失败立即停止，重试或恢复另行授权。成功后已获准开展实验 027。
- BurnTool 5.0.39、WS63、CH340K COM6、921600。Auto burn 关、Auto disconnect 开。仅加载 Loader、覆盖应用。禁止全片擦除、额外 NV 写入和 eFuse 操作。
- [025 构建](../025_led_build/EXPERIMENT.md) 使用 sdkv102 1.10.102、ws63-liteos-app、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。副本根下 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,644 字节，SHA-256 `534fc2fc083ef9511b109cf8f8aae0e39a8e4a8488892b48ff2216dfda2bb64f`。023、024 的同名包和全包均排除。

| 镜像 | File Index | File Size | Burn Addr | Burn Size | Type |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0x74 | 0x7AC0 | 0 | 0x200000 | 0 |
| ws63-liteos-app-sign.bin | 0x7B44 | 0x148E00 | 0x230000 | 0x148E00 | 1 |

按 4 KiB 估算应用覆盖映射 `[0x230000, 0x379000)`、物理 `[0x030000, 0x179000)`。两项包不含根参数、分区表、SSB、主备 flashboot、NV 或 eFuse 镜像。沿用既有启动链。实际扇区、运行时 NV 行为未回读，未独立验签。首选恢复为 023 私有目录 previous-020/ 下同产品路径的 020 两项包，1,381,012 字节，SHA-256 `da5cbb73c05fb58eaf76289996cee86b31a5ac42f1a75d5e1b42ac7da033b4e5`。恢复未实测，个性化 NV 无法通过应用包恢复。[分区和恢复依据](../025_led_build/EXPERIMENT.md#烧录前核对与恢复)

## 下载前记录

1. 17:42:33 在 feat/gpio-led 工作树执行 `git rev-parse HEAD`、`git status --short --branch -uall`、`git diff --stat`、`git diff --cached --stat`。HEAD `9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2`。11 份文档修改，023–025 的六份记录与 LED 两份应用文件未跟踪，暂存区为空。
2. `sha256sum -c` 核验 025 构建证据 64/64，SDK 副本与 025 归档各 9/9，previous-020 为 9/9，板照和接线照分别 2/2、3/3。`python3 .local/experiments/025_led_build/verify-package.py` 输出与 025 一致，包头 CRC16 0xEBEA，载荷与全包对应项一致。工具目录 config_chip_type_ws63.ini 芯片 ID 13，config_setting.ini 的 BAUD 为 921600。
3. 17:44:30–36 以 `powershell.exe -NoProfile -NonInteractive -Command` 加载 before-burn/gui-query.txt。Get-FileHash 核对 025 产品、归档和 020、014、011、007 恢复包。Get-CimInstance 见唯一 CH340K COM6 状态 OK。Get-Process 返回一个 BurnTool，17:40:18 启动，EXE 为 1,854,632 字节，SHA-256 `a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76`。只读窗口查询显示 COM6 和 normal，未读到固件路径、镜像行和自动选项。主日志最新一条为 16:46:21 的上次退出记录。

原件在 `.local/experiments/026_led_flash/before-burn/`，备份在 `.local/backups/20261230-led/026_led_flash/before-burn/`，两份清单均通过 10/10。公开记录使用相对路径和脱敏摘要。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 837 | `9b31e7bc25424acd26ff1c06a717ab356b9f826440b60c4906bf99dc93207d70` |
| config_chip_type_ws63.ini | 32 | `609adc21fb2445fae003e9c46e1f6940a7dd809f0c70f2f6d3b00c02ef0dc238` |
| config_setting.ini | 95 | `765bf3f8d56fa40ee7db047d6a8ae268bd414194430a8ebbee6327cda3f293be` |
| gui-query.txt | 3300 | `91589c90c9f23e1c6f1fc0052ea66b34442060ea97c81643efc4f4e61986ff25` |
| initial-state.txt | 8185 | `7b3d39c7240ce4cbf06bf9a4c9028933061ed07ee5d146a53a69fa5b6bbb4d4f` |
| log.txt | 2047 | `8e5e901fa7819efa6e04c8b26947011b6d9b0a3554375d2d1b5f0b723838f608` |
| optLog_20261230174018.txt | 89 | `bf07689ccddc5e224c440d3c8b80671e97f54ecff32696800a7410db8dce5e28` |
| package-check.txt | 4544 | `1f2bcdb16002c0f76e93932911ab7cef0e1c4200cf4c2a801551638ce3b000c1` |
| prior-logs.txt | 1045 | `c6b6015beb2ac9e7489250c989c0066c040f8b0c1b804424656fe6ab1021e52d` |
| source-paths.txt | 809 | `bb1a366bb1751d95b761148cfbe66f2c95fec3060e63da67b5d4ab9451e7e6de` |
| windows-gui.txt | 816 | `7004ba5fc02b927492362fd549d78e5d5fcbc6bef8fc0f8a51afb3dc889a6a5e` |

## 手动 normal 下载结果

1. 17:54:20–25 再用同一只读命令核对装包窗口。路径为副本产品目录的两项包，COM6、normal、进程启动时间和六份文件校验值匹配。用户提供的装包图显示进度 0%，Auto burn 关，Auto disconnect 开，eFuse 栏空，两项均勾选，字段与上表一致。按[工具指南](../002_baseline_flash/FLASH_PREPARATION.md)以界面为准，配置文件 `isErase=1` 的枚举含义未独立确认。
2. 现场操作步骤为 Connect、短按 RST、打断后 Send file。主日志 17:55:23.020 新增一次 921600 记录。17:56:59–17:57:04 查询同一窗口，`after-burn/windows-gui.txt` 第 27–40 行包含产品路径、normal、两个镜像名、唯一一段 `StartBurn` 和 Loader 0x7AC0 加载成功。第 41–61 行含三条 `secure verify disable!`、`Flash Init Succ!`、应用 0x148E00、`Execution Successful`、`All images burn successfully`、Disconnect、Reset device、`update_reset_count 0x1`。未见失败、超时或第二次下载。Loader 的 Flash 初始化成功与 027 启动阶段 Q-013 告警分属不同阶段。
3. Windows 端六项大小与哈希和装包时一致。复跑 025 的 verify-package.py，结果与下载前逐字节一致。主日志 17:57:57.994 记录工具退出。optLog 仅记软件启停，窗口提供下载结果，未获得按键及写入起止的精确时间。无额外写入操作。未回读扇区或 NV，无法从回显判定板上安全配置。

本地同编号目录另存 loaded、after-burn 和 exit，原件和备份分别通过 7/7、7/7、4/4 的 `sha256sum -c`。下表列出主要文件和各阶段完整清单的校验值。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| loaded/loaded.png | 80252 | `fae2151eb342f5493ffdcfdfabea7cb3d6ed05940e75e7718e2eeaae8f4c970c` |
| loaded/windows-gui.txt | 967 | `493dc47757e4116bbfc15b2d816fcdedf2f0c8a442dd2b74c7fa8993aad0fcb8` |
| loaded/checksums.sha256 | 582 | `a24ca4910d6e8921d2cc787404d8cbabf1ca414c2864edda0cddb6e31f4a3b1e` |
| after-burn/windows-gui.txt | 1660 | `cc3bba5ee2fd243649beca8a18ded9c66fc56204a7b181a48f1ec79214cbf2fa` |
| after-burn/log.txt | 2164 | `dbbbc98e7eb5ffc37bd3a584b88db477e14aab70a1a06e6346610798a0103701` |
| after-burn/checksums.sha256 | 589 | `d75cea74cec2b0da5ee26c794982862bd05efd2364bd65854e4095fbf5a467ef` |
| exit/log.txt | 2240 | `da3c1b27ec7dd102b0f410034607ab4300cbe1a97f72e920931a17afd83d8045` |
| exit/optLog_20261230174018.txt | 178 | `1d2010049c2ddb41a0d485d60df35731cdb9c450ff34761dae135b3d80849dd5` |
| exit/checksums.sha256 | 343 | `96a39daa48baf4bd429505229cf1b6d0ec8573b3ba6fc04b9e281861ad304db2` |
