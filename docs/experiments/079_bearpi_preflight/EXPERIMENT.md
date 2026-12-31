# 实验 079 · BearPi 首次应用下载前核对

> 后续结论　[080](../080_bearpi_flash/EXPERIMENT.md) 下载成功，[081](../081_bearpi_serial/EXPERIMENT.md) 确认循环异常复位。下文保留首次操作记录。停止使用 078，修正包见 [082](../082_bearpi_boot_fix/EXPERIMENT.md)。

2026-12-31，18:05–18:09，UTC+8。`feat/seat-sle-dual-board`，HEAD `0e3f327370ec25c2c1d2cba710caded887a22d71`，核对时工作树与暂存区干净。按 [D-048](../../DECISIONS_AND_OPEN_QUESTIONS.md#双板答辩决策) 优先推进课设。对象为独立 USB 供电的 BearPi-Pico H3863 RevA01。HH-D01 / COM6 继续使用 069 整插版。两板接线维持 D5.1 状态。

**结果**　[078](../078_bearpi_rebuild/EXPERIMENT.md) 两项包通过主机核对，列为 COM7 首次应用试写候选。实物 Flash ID、ROM 步进、现存分区、NV 页和校准状态未读回。此次仅核对文件与端口枚举，未打开串口、进入下载模式、写入或实测启动。是否接受下列条件并执行单次下载由用户决定。

## 候选及判据

- 仅选本树 `.local/experiments/079_bearpi_preflight/BearPi_COM7_078/BearPi-H3863_078_SF-D5-BEARPI-01_load_only.fwpkg`。来自 078 归档 `artifacts/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg` 的独立同内容副本。Windows 与 WSL 均为 1310740 B，SHA-256 `f1062ce351bf5ce84be4eb31bf287cb8d9bd9e274ab76ee4a58f73108bced53c`，头 CRC16 `0xB10D`。仅有以下两项。

| 镜像 | Type | File Index | File Size | Burn Addr | Burn Size |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0 | 0x74 | 0x7AC0 | 0 | 0x200000 |
| ws63-liteos-app-sign.bin | 1 | 0x7B44 | 0x1384C0 | 0x230000 | 0x1384C0 |

- Loader 在 RAM 运行。应用入口 0x230300，唯一 `bearpi_entry` 指针 0x34DA1E。按官方和本地一致的 4 MiB 默认表，应用物理分区 [0x030000,0x270000)，镜像止于 0x1684C0。normal 按 4 KiB 估算物理覆盖 [0x030000,0x169000)，映射 [0x230000,0x369000)。该范围内原应用会被覆盖，无法保证恢复出厂。包中无启动区、根参数、分区表、NV 或 eFuse 写入项。实际布局与擦除范围仍依赖板上配置和工具。
- [076](../076_bearpi_factory_serial/EXPERIMENT.md) 的早期 0x80001341 保留跟踪。Flashboot 1.10.102、`No need to fix SR!` 与官方 GD25Q32 分支相符，型号和 4 MiB 容量属间接判断。官方与本地 ROM 符号、默认表、Flashboot、校验和封包源码逐字节相同。官方与本地应用及 Loader 封装均为 `SignSuite=4`。078 已记录 Loader ECDSA 验签失败及镜像头摘要加零填充。
- 076 最后三行依次为 `flash_encrypt disable.`、`verify_image_key_area secure verify disable!`、`verify_image_code_info secure verify disable!`。官方及本地 `bootloader/commonboot/src/secure_verify_boot.c:464,530` 对应两个返回成功的分支，`flashboot_ws63/startup/main.c:366–375` 随后仍校验正文。重算 078 应用正文 SHA-256 `0c4ab62e53041d5ab4c8b4a9c3481d3b8f495d40465ea7d740e39c6901480e3e` 与镜像头一致。该证据支持按原配置试写，实际 ROM 接受 Loader 和应用启动均待实测。
- 载入 Loader 可能自动修复 Flash 状态寄存器，平台启动可能初始化缺失的 NV 页或恢复备份，详见[启动与存储证据](../../D5_SLE_COMPATIBILITY.md#首次写入核验)。用户可选择保留现状。若接受原应用被替换及上述未实测项，可执行下列步骤。失败即停，保留工具日志和界面。若应用无法启动，先依据日志判断是否仍可通过 ROM 下载通道重装同板项目应用，任何重试或恢复由用户另行决定。078 通过两次 RST 后再用作小熊派项目回退基线。答辩保底为独立 HH-D01 的 069。

## 用户单次操作

1. 保持两板原接线，关闭 COM7 串口助手。打开已有 BurnTool，Help 核对 5.0.39，保持断开，先取消 Auto burn。选择 WS63、CH340 **COM7**、921600、Erase Mode **normal**。COM6 属于 HH-D01。界面与枚举有出入即停。
2. Select file 仅选上方专用目录中的 078 两项包。逐行核对镜像名、类型、大小、地址和 Burn Size。保留包中参数，排除全包、额外镜像、全片擦除、NV 和 eFuse 操作。若显示其他芯片、容量或不符项，停止并留图。
3. 决定执行时点 Connect，仅按小熊派 RST 一次。连接成功后确认仍为上述两项、normal 和 Auto burn 关闭，点一次 Send file。出现报错立即停止，保存首个错误及日志。
4. 见 `All images burn successfully` 后保存日志，点 Disconnect 或确认已自动断开，释放 COM7，告知完成。等待采集提示再按两次 RST，逐轮记录日志。

下载和串口启动各用届时下一个实验号。串口使用 115200、8N1、无流控、DTR/RTS 关闭。计划每轮至少观察 60 s，核对唯一 `SF-D5-BEARPI-01 start sdk=1.10.102 boot=…`、seq 从 1 递增、uptime_s、复位计数保留、早期告警、断流和异常重启。通过后确认 D5.3 范围。

## 私有证据

WSL2 Python 3.10.12，Windows PowerShell 5.1.26100.10248。沿用 sdkv102 1.10.102、ws63-liteos-app、GCC 7.3.0 ver105.010 的 078 产物。工作树根运行 `python3 -u .local/experiments/079_bearpi_preflight/preflight.py > .local/experiments/079_bearpi_preflight/preflight.txt`。沙箱首次 Windows 互操作报 vsock 错误，经授权执行以下脱敏命令，`$base` 为私有目录 UNC 路径。

~~~bash
powershell.exe -NoProfile -NonInteractive -Command '$base="<079 私有目录>"; [Console]::OutputEncoding=[Text.Encoding]::UTF8; & ([scriptblock]::Create([IO.File]::ReadAllText($base+"\windows.txt")))' > .local/experiments/079_bearpi_preflight/windows-result.txt
~~~

Get-PnpDevice 枚举 CH340 COM7、CH340K COM6 均 OK，未探测占用。Get-FileHash 与 WSL 一致。现有工具路径 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/BurnTool.exe`，1854632 B，SHA-256 `a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76`。Windows 版本字段空，5.0.39 据目录和 [071 历史记录](../071_seat_slot_flash/EXPERIMENT.md)，Help 待用户确认。工具配置 WS63 ID 13。参考[小熊派下载教程](https://www.bearpi.cn/core_board/bearpi/pico/h3863/software/下载烧录.html)速率与[单次操作边界](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)。

078 原件和备份各 1317/1317，39 项产物在 SDK 和双份归档均通过。069 归档各 109/109、现用 96/96、产物 9/9 通过。本树 `.local/experiments/079_bearpi_preflight/` 与主树 `.local/backups/20261231-seat-sle/079_bearpi_preflight/` 各校验 9/9。命令和绝对路径见 commands.txt、manifest.txt。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| preflight.txt | 4197 | `158f0d3bd7a8a80b9e39ef5893dc4eb36c0f85646d4ebfa665917676e8dc88a7` |
| package-check.txt | 2632 | `4c7df3ebe5de78af7e438ead1f8fd0b0e17bda13c8d44e70f983ab00385d6789` |
| windows-result.txt | 703 | `1ccb502a653d78fa305ff78e7fe7b8e54b4230be619fa3ad6df949c04977a4d4` |
| checksums.sha256 | 762 | `6d942c952b1fe9d1a9bcd978838fbc8c4a11dd627e38d518ccc6e6da4f266c24` |
