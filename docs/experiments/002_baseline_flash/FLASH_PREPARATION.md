# Phase 3.2 基线固件烧录准备

首次准备 2026-12-28，接管复核 2026-12-29

本文记录[实验 005](../005_clean_baseline/EXPERIMENT.md)的 `SF-005-01` 烧录前核验。用户已确认数据保留需求、恢复方案和一次 normal 烧录授权。[实验 002](EXPERIMENT.md)已执行该次下载，[实验 006](../006_baseline_serial/EXPERIMENT.md)两轮启动均失败。

**同名产品路径已更新为[实验 007](../007_baseline_scheduler_fix/EXPERIMENT.md)的 `SF-007-01`。** 修正版的下载和复测分别见[008](../008_scheduler_fix_flash/EXPERIMENT.md)、[009](../009_scheduler_fix_flash/EXPERIMENT.md)和[010](../010_scheduler_fix_serial/EXPERIMENT.md)。005 归档根为 `.local/experiments/005_clean_baseline/artifacts/`。

## 结论

实验 001 是带旧 OLED 演示的[历史对照](../../BASELINE_BUILD_RESULT.md)。实验 005 的全量包与之同名，按[校验清单](../005_clean_baseline/artifacts.sha256)识别。下文仅对应实验 005。换包后须按实际文件重新登记。

2026-12-29 用户补图确认主板背面为 `HiHope HH-D01`，正面有 Type-C、RST 和 USER。设备管理器截图显示 `USB-SERIAL CH340K (COM6)`，COM4、COM5 为蓝牙串口。照片和设备截图仅做本地核对。[硬件资料](../../HARDWARE_BUDGET.md)

### 2026-12-29 · Windows 与截图复核

接管时 `main` 为 `446c527`，工作区及暂存区干净。前两张截图记录初始设置，只读复核时未打开串口。

- Windows PowerShell 用 `Get-CimInstance Win32_PnPEntity` 查到 `USB-SERIAL CH340K (COM6)`，状态 `OK`。用 `Get-Process` 定位正在运行的 BurnTool，用 `Get-FileHash -Algorithm SHA256` 核对其可执行文件，与套件 5.0.39 的 `BurnTool.exe` 一致，1,854,632 字节，SHA-256 为 `a7c11913a9d14ac5ce113a173afa713d5164099eed1843d35e1d2b328510bd76`。文件内有 `5.0.39` 字符串，Windows 版本字段为空，待查 Help。
- 主界面显示 COM6、`Connect`、`normal`、进度 0%，日志框空白，Auto burn 和 Auto disconnect 均未勾选。前五行已勾选，可见索引、大小、地址和类型与 005 一致。路径前段被截断，第六行显示不全，第七行在截图外。
- Settings 显示 921600、8 数据位、1 停止位、无校验、无流控，Package size 1024，Force read time 勾选 10 ms。Multiple burn 区的 Independent burn、Reopen com everytime、Reset after success 均未勾选。单板使用主窗口。

### 2026-12-29 · 下载前最终复核

1. 用户插拔确认 COM6，报告 BurnTool 5.0.39、芯片 WS63。最终截图显示 COM6、`normal`，Auto burn 和 Auto disconnect 均已勾选，按钮显示 Connect，进度 0%，日志框空白。
2. 最终截图中 7 行全部勾选，名称、索引、大小、地址、Burn Size 和类型逐项与下表相符。路径列可见 `near_link_sdk_starflash/out/`，上方文件框可见产品输出后缀。21:31（UTC+8）重新校验固件哈希并重放包解析，结果与准备阶段一致。
3. [实验 002](EXPERIMENT.md)登记本次单次授权、最终截图及下载前工具日志状态。初始截图只用于追溯设置。

## 已从 SDK 与工具资料确认

### SDK target 与固件格式

- Phase 3.1 使用 WS63 sdkv102，SDK 版本宏为 `1.10.102`，构建 target 为 `ws63-liteos-app`。
- `build/config/target_config/ws63/ws63.json` 将上传文件设为 `output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，串口上传默认速率为 921600，上传协议包含 `serial`。`deveco_config.json` 指向同一个 FWPkg。
- 实验 005 的 `sdk-build.log` 第 2035 行调用 `tools/pkg/packet.py`，由 `tools/pkg/chip_packet/ws63/packet.py` 和 `tools/pkg/packet_create.py` 定义多镜像封包。BurnTool 历史日志显示曾直接加载 .fwpkg。ELF、MAP 用于分析。
- `configure/config_all_chip_type.ini` 第 40–42 行把 ID 13 映射到 WS63，`BAUND_RATE10=115200`。`config_chip_type_ws63.ini` 只有芯片 ID。`config_setting.ini` 保存 `BAUD=921600`、`isErase=1`。现场以界面显示的擦除模式为准，无法从该 INI 数值推定对应的 CLI 枚举。

### FWPkg 实际检查

本次指定文件为 `~/near_link_sdk_starflash/out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg`。Windows 通过 WSL 共享路径执行 `Get-Item` 和 `Get-FileHash`，得到 1,505,192 字节，SHA-256 为 `6a31f46d632b917e5032bbc456162653e60f674df61fc8b52aae8d6579fd7b94`。WSL 在工作副本根和 005 的 `artifacts/` 备份根分别用 `sha256sum -c` 复核 005 清单，两次均为 7/7 通过。

SDK 封包脚本定义了 12 字节包头和每项 52 字节镜像元数据。本次解析到 magic `0xEFBEADDF`、7 项、header CRC16 `0x6A24`。重算结果一致，声明长度与实际长度一致，各项边界及 16 字节填充通过检查。

| 包内镜像 | File Index | File Size | Burn Addr | Burn Size | Type | 按 4 KiB 估算的擦除末端（不含） |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `root_loaderboot_sign.bin` | `0x178` | `0x7AC0` | `0x000000` | `0x200000` | 0 | Loader，单列 |
| `root_params_sign.bin` | `0x7C48` | `0x0780` | `0x200000` | `0x0780` | 1 | `0x201000` |
| `ssb_sign.bin` | `0x83D8` | `0x5480` | `0x202000` | `0x5480` | 1 | `0x208000` |
| `flashboot_sign.bin` | `0xD868` | `0xC1C0` | `0x220000` | `0xC1C0` | 1 | `0x22D000` |
| `flashboot_backup_sign.bin` | `0x19A38` | `0xC1C0` | `0x210000` | `0xC1C0` | 1 | `0x21D000` |
| `ws63_all_nv.bin` | `0x25C08` | `0x1000` | `0x5FC000` | `0x4000` | 1 | `0x600000` |
| `ws63-liteos-app-sign.bin` | `0x26C18` | `0x148B80` | `0x230000` | `0x148B80` | 1 | `0x379000` |

这些是 FWPkg metadata 中的地址字段，由 SDK 封包脚本生成。BurnTool 操作时选择完整 FWPkg，不在界面另填地址。SDK 脚本用类型 3 表示 eFuse payload，本次 7 项中没有类型 3，也没有 `efuse_cfg.bin`。因此本 FWPkg 本身没有 eFuse 写入项。

SDK 签名流程生成镜像并打入 FWPkg。签名未独立验证，与实物板上安全配置的匹配情况待查。

实验 005、实验 001 和套件 OLED 恢复候选的前六项逐字节相同。第七项应用的 File Size 依次为 `0x148B80`、`0x149780` 和 `0x149D00`。005 应用与签名 BIN 一致，含 `SF-005-01`，未检出旧 OLED 演示的 768 字节位图。

### `new failed1.`

该字面量存在于 SDK 附带的 stripped `sign_tool_pltuni` 二进制中，SDK 可读源码中没有对应实现或说明。Phase 3.1 日志在多次 `type: 0` 签名配置后输出该行，随后继续出现 `read file`、`Final.` 和对应镜像生成成功记录。现有证据无法确定该字符串的内部语义，也不能仅凭它判定签名失败或无害。

### Flash 与分区证据

- 产品 `nearlink_dk_3863` 使用 `ws63` target。HH-D01 规格说明书 V03 第 5–7 页列出 4 MB 内嵌 Flash、HH-SPARK_WS63E 模组与 CH340K。HH-D01 使用说明书第 14–15 页指定 BurnTool 选择 WS63，控制台波特率 115200。SDK 板级 `device/board/hihope/nearlink_dk_3863/README_zh.md` 也给出相同配置。
- SDK `flash_config_info.c` 列出的具体 Flash profile 是 GigaDevice GD25Q32、4 MiB，另有 unknown profile、512 KiB。`memory_config_common.h` 同时定义了从 `0x200000` 开始、长度 8 MiB 的映射区域。它们是 SDK 配置证据，不是当前实物 Flash 的识别结果。
- 按 `middleware/utils/partition/partition.c`、`partition_info.h` 和 `middleware/chips/ws63/partition/include/partition_resource_id.h` 解读 005 的 `root_params_sign.bin`。偏移 `0x380` 后的 1,024 字节与本轮 `output/ws63/acore/param_bin/params.bin` 一致。分区标记 `0x4B87A54B`、16 项、表偏移 `0x20`。`CONFIG_PARTITION_FEATURE_SUPPORT=1`，运行时 NV 地址读取见 `middleware/utils/nv/nv_storage_lib/nv_update.c` 的 `kv_update_init`。
- 对 6 个类型 1 镜像逐一验证地址等于 `0x200000 + 分区偏移`，文件大小不超过 Burn Size，Burn Size 不超过分区长度。类型 0 为 Loader，单列。应用分区 `0x20` 偏移 `0x30000`、长度 `0x240000`，可容纳 `0x148B80` 字节的签名应用。NV 分区 `0x10` 偏移 `0x3FC000`、长度 `0x4000`，末端为 `0x400000`（不含），与标称 4 MB 容量相符。此处核验的是候选包，板上现有分区、数据及 Flash ID 尚未读取。

### normal 擦除范围的判断依据

BurnTool 指南表 2-1 说明 normal 按包参数擦除。表中 Type 0 为下载 Loader，其 `0x200000` 字段不能直接推导为从 Flash 偏移零开始擦除 2 MiB。Type 1 的 Burn Addr 为映射地址，减 `0x200000` 得到 Flash 偏移。表末列用 Burn Addr 加 Burn Size 后向上取整到 4 KiB，供评估可能受影响的扇区。操作时保留原包字段。

005 的签名 Loader 在偏移 `0x380` 后与 `output/ws63/acore/ws63-loaderboot/loaderboot.bin` 一致。sdkv102 的 `bootloader/commonboot/src/boot_transfer.c` 将擦除长度传给 Flash 驱动，`bootloader/provision_ws63/startup/main.c` 扣除映射基址。`drivers/chips/ws63/porting/sfc/driver/sfc.c` 第 342–384 行及该 Loader 的 `loaderboot.asm` 显示擦除起止须按 4 KiB 对齐。工具实际下发的长度尚未观测。

首项普通镜像的 Burn Size 为 `0x780`，根参数分区 `0x03` 长度为 `0x800`。首扇区还包括分区末端外的 `[0x200800, 0x201000)`，需一并纳入授权。对照 005 分区表，按扇区估算的六段互不相交，均避开客户工厂区 `0x08` 和 NV 备份区 `0x09`。包内没有 `ws63_all_nv_factory.bin`，板上备份区内容和可恢复性未知。

## 实验 005 日志与历史对照

- 构建命令退出码为 0，日志含 `Build target:ws63_liteos_app success` 和 `packet success!`。
- FWPkg SHA-256 与实验 005 清单一致。构建日志报告多个签名镜像生成成功。
- `new failed1.` 在本次签名工具输出中出现 18 次，含义待确认。
- BurnTool 的既有日志记录了 2026-12-20 对其他 `.fwpkg` 的操作，其中一笔 COM6 结果为成功。BurnTool 主日志显示该笔使用 921600。它不是本次候选包的烧录结果。

## 恢复准备与授权范围

1. 演示恢复候选为本地 `references/ws63星闪智能家居套件/05-测试固件/01_oled_demo-2026-2-4.fwpkg`，1,509,672 字节，SHA-256 为 `f651f27d234cab9c5ce8f8293d4c0a0e18f27b94abf1d0ebfd75447f709ecadd`。历史日志记录同名包在 COM6 烧写成功。复算套件 5 个测试包的包头 CRC16，均通过。与 005 逐项比较，差异均限于应用项。当前实板的恢复能力待验证。
2. 用户选择 A，确认仅用于课程实验和示例，无需备份个人配置或数据，跳过导出。运行 NV 区 `[0x5FC000, 0x600000)` 可能整段擦除 16 KiB，随后包提供 4 KiB 内容。原有设置或存放在该区的校准值可能丢失。普通演示包无法恢复个性化 NV。
3. 用户授权本板一次 005 全包 normal 操作，包括加载 Loader、覆盖根参数所在首扇区和分区表、SSB、主备 flashboot、运行 NV 和应用。禁止全片擦除和 eFuse 操作。中断可能导致无法正常启动，保留日志并先核实能否重新进入下载模式。重烧或恢复写入需另行授权。

## BurnTool 单次操作步骤

工具位于本地 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/BurnTool.exe`。2026-12-29 从随附 `00-芯片手册/01.software/tools/WS63V100 BurnTool工具 使用指南_01.pdf` 读取第 1.1、1.3、2.3 节。该指南为 2024-04-10 的 01 版，实际软件版本通过 Help 核对。

指南的 GUI 示例为 1000000，CLI 表列 RomBoot 默认 115200，硬件支持时可用 921600 或更高。结合本机 SDK 上传配置、工具保存设置及历史日志，优先核对下载速率 921600。控制台和下载分别记录。

1. 关闭占用目标端口的串口监视器。记录 Help 版本，核对 Option → Change chip → WS63、实际 COM、Settings 下载速率、数据位、校验、停止位与流控。核对期间关闭 Auto burn。
2. 用 Select file 选择最终批准的完整 FWPkg 对应的 Windows 可访问文件。对照该次构建记录核对 SHA-256、镜像数量、各项地址和 Burn Size。地址由包提供，禁止另填统一偏移。若包、板、端口或清单不符，停止。
3. 核对 Erase Mode 为 normal（按包擦除），确认无额外镜像或 eFuse 操作。指南区分 normal、erase all 和 no erase，前述授权仅适用于核对过的选项。
4. 确认恢复方案和覆盖授权后，按指南 1.1 启用 Auto burn 与 Auto disconnect，点 Connect，按板卡说明复位。等待完成，记录 `All images burn successfully` 或实际错误码及每项结果。
5. 保存本次日志并释放端口，再打开串口监视器，开始原始录制后复位。记录两次启动及其时间。

## 串口与启动验证

- COM6 已经 Windows 设备枚举和用户插拔核对。
- SDK target 的 console 配置是 115200、parity `N`、`stop_bit` 为 `0`。构建生成的 `mconfig.h` 还显示 `DEBUG_UART=0`、debug UART 115200，以及 `LOG_UART=1`、log UART 921600。SDK UART 实现使用 8 data bits、no parity、1 stop bit。
- 启动监视先在 Windows 串口工具选 COM6、115200、8N1、无硬件流控。若输出为空或乱码，关闭端口后用 COM6、921600、8N1 再检查。SDK 有两个 UART 速率配置，实物 USB-UART 与 UART0/UART1 的连线对应关系尚未从当前资料确认。`CONFIG_DYNAMIC_UART_ID_BINDDING` 允许 debug UART bus ID 从 NV 读取，烧录包中的 NV 和板上串口接线都可能影响 COM6 实际看到的通道。
- `application/ws63/ws63_liteos_application/main.c` 第 225、245–256 行显示 app 任务先等待 100 tick，再循环等待 1000 tick 并打印 `[SYS INFO] mem: used:... free:... log: drop/all[...]`。构建生成的 `kernel/liteos/liteos_v208.5.0/menuconfig/include/menuconfig.h` 第 37 行为 100 tick/s。据此预计任务开始后约 11 秒出现首条，随后约每 10 秒一条。仅作持续运行判据，实际时间和输出通道待测。

成功判据需要同时满足以下条件。

- BurnTool 本次日志明确报告写入完成，且没有镜像下载或校验错误。
- 两次复位分别捕获 `[StarFlash-Seat] SF-005-01 baseline started`，每次随后至少 3 条 `[StarFlash-Seat] SF-005-01 heartbeat N`，检查计数从 1 重新递增，预期间隔约 5 秒，按实测时间戳记录。`[SYS INFO]` 仅作辅助观察。
- 记录期间无异常、HardFault 或意外重启。若见 `task creation failed`，保存失败日志。若见 `using default task priority`，记录实际调度偏差并排查。

失败排查按串口占用与 COM6 选择、115200/921600 速率、驱动和数据线、板卡复位、FWPkg SHA-256、BurnTool 识别的镜像列表、板卡 Flash 型号顺序检查。出现写入失败时先保留原始工具日志和错误码，不通过反复切换擦除选项试错。BurnTool 完成但没有启动输出时，分别在两种已由 SDK 配置支持的速率采集原始日志，再检查 UART 引脚映射和复位结果。

若写入中断或复位后持续异常，保留原始证据，核对能否重新进入下载模式。仅在恢复包、分区和用户授权均匹配时按原板恢复方案操作，随后复测启动。无法确认时停止，保留错误码和现场配置。旧画面或历史日志不能替代本次工具记录。

## 记录与归档（执行后）

- 烧录使用 `002_baseline_flash/EXPERIMENT.md`，记录日期、Git 状态、板型、工具版本、实际参数、固件路径/长度/哈希、备份范围、逐项结果和异常。保留原始工具日志。
- 串口启动作为独立实验，使用届时下一个可用编号和 `EXPERIMENT.md`，关联烧录编号及固件哈希，保存两次复位的带时间戳原始日志。另做构建或恢复也独立编号。
- 原始日志和照片先留在 Git 外，在实验文档登记本地路径、长度和 SHA-256。公开摘要须脱敏。每次执行后据实更新[实验总表](../../EXPERIMENT_LOG.md)，记录失败或未执行项。

## 现场核验结果

- 主板型号和容量已有照片及规格书依据。PCB 修订和 Flash ID 如有实物或工具证据再登记，手册版本与 PCB 修订单独记录。
- 用户确认 BurnTool 5.0.39，工具报告下载成功。释放 COM6 后以 115200、8N1、无流控录制两轮，均出现 `Load access fault` 和循环重启，启动标识和心跳均为 0。

## 证据路径

本次原件保存在 `.local/experiments/002_baseline_flash/preflight/`，公开摘要省略 Windows 绝对路径、账号及截图原图。该目录的 `windows-command.txt` 记录成功的 PowerShell 查询命令，`verify-package.py` 从项目根运行，`checksums.sha256` 记录本地文件校验值。以下为准备阶段证据。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `burntool-main.png` | 52342 | `d9e12cc2295a33616e2644ed6a36fa39241d10f75c119a792781c2f8fcf51aa7` |
| `burntool-settings.png` | 66987 | `495989e975264bf0362b1949437e07f4e5f75aa5c129530b279f9c1b7a14ad8e` |
| `windows-check.txt` | 329 | `08d7428fbaf361c04bf7177fbdd7b687b07ed6f90953d9bc1beaee18c8f80603` |
| `package-check.txt` | 1648 | `1388a24f0b3b172b53baf97cca9fff9e43ffc64e3cb102db5887897a96d6ef02` |

- [实验 005 公开记录](../005_clean_baseline/EXPERIMENT.md)及[相对路径清单](../005_clean_baseline/artifacts.sha256)。日志和固件本地备份位于 `.local/experiments/005_clean_baseline/`。
- SDK 上传配置文件为 `~/near_link_sdk_starflash/device/soc/hisilicon/ws63v100/sdkv102/build/config/target_config/ws63/ws63.json` 和同目录下的 `deveco_config.json`。
- SDK FWPkg 生成定义位于 sdkv102 的 `tools/pkg/packet.py`、`tools/pkg/chip_packet/ws63/packet.py` 和 `tools/pkg/packet_create.py`。
- BurnTool WS63 配置文件为 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/configure/config_chip_type_ws63.ini` 和同目录下的 `config_all_chip_type.ini`、`config_setting.ini`。
- BurnTool 历史操作证据位于 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/optLog/optLog_20261220133643.txt` 与 `log.txt`。日志来自 2026-12-20 的其他固件操作。
