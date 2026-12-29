# Phase 3.2 基线固件烧录准备

首次准备 2026-12-28，接管复核 2026-12-29

候选为[实验 005](../005_clean_baseline/EXPERIMENT.md)的 `SF-005-01`。已核对包内容，板型、Flash、恢复方案及具体写入授权待确认。烧录、复位、串口启动和恢复操作均未执行。实际实验另记。

## 结论

实验 001 是带旧 OLED 演示的[历史对照](../../BASELINE_BUILD_RESULT.md)。实验 005 的全量包与之同名，按[校验清单](../005_clean_baseline/artifacts.sha256)识别。下文仅对应实验 005。换包后须按实际文件重新登记。

用户曾在 Windows 识别到 COM6。端口可能变化，现场通过设备管理器核对插拔前后变化，使用实际对应端口。先确认主板、Flash、恢复方案和允许覆盖的范围，再由用户授权。

## 已从 SDK 与工具资料确认

### SDK target 与固件格式

- Phase 3.1 使用 WS63 sdkv102，SDK 版本宏为 `1.10.102`，构建 target 为 `ws63-liteos-app`。
- `build/config/target_config/ws63/ws63.json` 将上传文件设为 `output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，串口上传默认速率为 921600，上传协议包含 `serial`。`deveco_config.json` 指向同一个 FWPkg。
- 实验 005 的 `sdk-build.log` 第 2035 行调用 `tools/pkg/packet.py`，由 `tools/pkg/chip_packet/ws63/packet.py` 和 `tools/pkg/packet_create.py` 定义多镜像封包。BurnTool 历史日志显示曾直接加载 .fwpkg。ELF、MAP 用于分析。
- `configure/config_all_chip_type.ini` 第 40–42 行把 ID 13 映射到 WS63，`BAUND_RATE10=115200`。`config_chip_type_ws63.ini` 只有芯片 ID。`config_setting.ini` 保存 `BAUD=921600`、`isErase=1`。现场以界面显示的擦除模式为准，无法从该 INI 数值推定对应的 CLI 枚举。

### FWPkg 实际检查

文件路径为 `~/near_link_sdk_starflash/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg`。大小为 1,505,192 字节，SHA-256 为 `6a31f46d632b917e5032bbc456162653e60f674df61fc8b52aae8d6579fd7b94`。产品输出与本地实验备份均已按同一清单校验。选取 Windows 端文件后须再次核对。

SDK 封包脚本定义了 12 字节包头和每项 52 字节镜像元数据。本次解析到 magic `0xEFBEADDF`、7 项、header CRC16 `0x6A24`。重算结果一致，声明长度与实际长度一致，各项边界及 16 字节填充通过检查。

| 包内镜像 | 地址字段 | 镜像大小 | burn size | 类型字段 |
| --- | ---: | ---: | ---: | ---: |
| `root_loaderboot_sign.bin` | `0x000000` | `0x7AC0` | `0x200000` | 0 |
| `root_params_sign.bin` | `0x200000` | `0x0780` | `0x0780` | 1 |
| `ssb_sign.bin` | `0x202000` | `0x5480` | `0x5480` | 1 |
| `flashboot_sign.bin` | `0x220000` | `0xC1C0` | `0xC1C0` | 1 |
| `flashboot_backup_sign.bin` | `0x210000` | `0xC1C0` | `0xC1C0` | 1 |
| `ws63_all_nv.bin` | `0x5FC000` | `0x1000` | `0x4000` | 1 |
| `ws63-liteos-app-sign.bin` | `0x230000` | `0x148B80` | `0x148B80` | 1 |

这些是 FWPkg metadata 中的地址字段，由 SDK 封包脚本生成。BurnTool 操作时选择完整 FWPkg，不在界面另填地址。SDK 脚本用类型 3 表示 eFuse payload，本次 7 项中没有类型 3，也没有 `efuse_cfg.bin`。因此本 FWPkg 本身没有 eFuse 写入项。

SDK 签名流程生成镜像并打入 FWPkg。签名未独立验证，与实物板上安全配置的匹配情况待查。

实验 005 与实验 001 的 loaderboot、params、SSB、flashboot、flashboot backup 和 NV 六项内容逐字节相同。新的应用镜像与实验 005 签名 BIN 一致，含 `SF-005-01`，未检出旧 OLED 演示的 768 字节位图。当前板上固件、NV 和端口仍待现场确认。

### `new failed1.`

该字面量存在于 SDK 附带的 stripped `sign_tool_pltuni` 二进制中，SDK 可读源码中没有对应实现或说明。Phase 3.1 日志在多次 `type: 0` 签名配置后输出该行，随后继续出现 `read file`、`Final.` 和对应镜像生成成功记录。现有证据无法确定该字符串的内部语义，也不能仅凭它判定签名失败或无害。

### Flash 与分区证据

- 本次构建使用 SDK 的 `ws63` board target。项目产品目录为 `vendor/hihope/nearlink_dk_3863`。用户补图可确认[扩展底板](../../HARDWARE_BUDGET.md)丝印 `HiSpark_WiFi_IoT_EXB_3863_V0`。还需核对带 Type-C 接口的独立主控正反面、修订和 Flash 容量依据。
- SDK `flash_config_info.c` 列出的具体 Flash profile 是 GigaDevice GD25Q32、4 MiB，另有 unknown profile、512 KiB。`memory_config_common.h` 同时定义了从 `0x200000` 开始、长度 8 MiB 的映射区域。它们是 SDK 配置证据，不是当前实物 Flash 的识别结果。
- FWPkg 中最高的 NV 地址字段为 `0x5FC000`。SDK 的 `FLASH_START` 为 `0x200000`，按该映射换算偏移为 `0x3FC000`。实际兼容性仍取决于板上 Flash 型号及启动配置。
- `middleware/chips/ws63/partition/partition_porting.c` 的 `g_image_path` 为空数组。本次可确认的是生成包内的镜像地址 metadata，不能从该文件确认完整的实物产品分区布局。

## 实验 005 日志与历史对照

- 构建命令退出码为 0，日志含 `Build target:ws63_liteos_app success` 和 `packet success!`。
- FWPkg SHA-256 与实验 005 清单一致。构建日志报告多个签名镜像生成成功。
- `new failed1.` 在本次签名工具输出中出现 18 次，含义待确认。
- BurnTool 的既有日志记录了 2026-12-20 对其他 `.fwpkg` 的操作，其中一笔 COM6 结果为成功。BurnTool 主日志显示该笔使用 921600。它不是本次候选包的烧录结果。

## 恢复准备与授权范围

1. 记录主板正反面、模组、修订和 Flash 容量来源。内嵌或屏蔽罩下的 Flash 可用对应厂商规格交叉确认。套件目录下 HH-D02_V03 参考图标有 WS63E，实物匹配前不能据此套用引脚或容量。
2. 确认需要保留的板级参数与 NV。定位同板可用的恢复包，保存路径、大小、SHA-256 和来源。普通演示包无法恢复板上个性化 NV。需要导出时先核对板型、分区范围和工具支持，另行授权后才加载 loader，关闭 Auto burn，按手册 `Export` 导出并核对长度和校验值。备份仅存本地，恢复能力须单独验证。
3. 对照清单确认覆盖启动镜像、应用和 NV 的影响。NV 项的文件大小为 `0x1000`，Burn Size 为 `0x4000`。即使采用 normal 也需按包内擦除范围评估。若必须保留的数据没有可行恢复路径，暂停写入。

## BurnTool 操作准备（授权后执行）

工具位于本地 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/BurnTool.exe`。2026-12-29 从随附 `00-芯片手册/01.software/tools/WS63V100 BurnTool工具 使用指南_01.pdf` 读取第 1.1、1.3、2.3 节。该指南为 2024-04-10 的 01 版，实际软件版本通过 Help 核对。

指南的 GUI 示例为 1000000，CLI 表列 RomBoot 默认 115200，硬件支持时可用 921600 或更高。结合本机 SDK 上传配置、工具保存设置及历史日志，优先核对下载速率 921600。控制台和下载分别记录。

1. 关闭占用目标端口的串口监视器。记录 Help 版本，核对 Option → Change chip → WS63、实际 COM、Settings 下载速率、数据位、校验、停止位与流控。核对期间关闭 Auto burn。
2. 用 Select file 选择最终批准的完整 FWPkg 对应的 Windows 可访问文件。对照该次构建记录核对 SHA-256、镜像数量、各项地址和 Burn Size。地址由包提供，禁止另填统一偏移。若包、板、端口或清单不符，停止。
3. 核对 Erase Mode 为 normal（按包擦除），确认无额外镜像或 eFuse 操作。指南区分 normal、erase all 和 no erase，前述授权仅适用于核对过的选项。
4. 确认恢复方案和覆盖授权后，按指南 1.1 启用 Auto burn 与 Auto disconnect，点 Connect，按板卡说明复位。等待完成，记录 `All images burn successfully` 或实际错误码及每项结果。
5. 保存本次日志并释放端口，再打开串口监视器，开始原始录制后复位。记录两次启动及其时间。

## 串口与启动验证

- 以下 COM6 仅作历史端口示例，全部替换为现场已确认的实际端口。
- SDK target 的 console 配置是 115200、parity `N`、`stop_bit` 为 `0`。构建生成的 `mconfig.h` 还显示 `DEBUG_UART=0`、debug UART 115200，以及 `LOG_UART=1`、log UART 921600。SDK UART 实现使用 8 data bits、no parity、1 stop bit。
- 启动监视先在 Windows 串口工具选 COM6、115200、8N1、无硬件流控。若输出为空或乱码，关闭端口后用 COM6、921600、8N1 再检查。SDK 有两个 UART 速率配置，实物 USB-UART 与 UART0/UART1 的连线对应关系尚未从当前资料确认。`CONFIG_DYNAMIC_UART_ID_BINDDING` 允许 debug UART bus ID 从 NV 读取，烧录包中的 NV 和板上串口接线都可能影响 COM6 实际看到的通道。
- `application/ws63/ws63_liteos_application/main.c` 第 225、245–256 行显示 app 任务先等待 100 tick，再循环等待 1000 tick 并打印 `[SYS INFO] mem: used:... free:... log: drop/all[...]`。构建生成的 `kernel/liteos/liteos_v208.5.0/menuconfig/include/menuconfig.h` 第 37 行为 100 tick/s。据此预计任务开始后约 11 秒出现首条，随后约每 10 秒一条。仅作持续运行判据，实际时间和输出通道待测。

成功判据需要同时满足以下条件。

- BurnTool 本次日志明确报告写入完成，且没有镜像下载或校验错误。
- 两次复位分别捕获 `[StarFlash-Seat] SF-005-01 baseline started`，每次随后至少 3 条 `[StarFlash-Seat] SF-005-01 heartbeat N`，检查计数从 1 重新递增，预期间隔约 5 秒，按实测时间戳记录。`[SYS INFO]` 仅作辅助观察。
- 记录期间无异常、HardFault 或意外重启。若见 `task creation failed`，保存失败日志。若见 `using default task priority`，记录实际调度偏差并排查。以上均为预期判据，尚无实测串口输出。

失败排查按串口占用与 COM6 选择、115200/921600 速率、驱动和数据线、板卡复位、FWPkg SHA-256、BurnTool 识别的镜像列表、板卡 Flash 型号顺序检查。出现写入失败时先保留原始工具日志和错误码，不通过反复切换擦除选项试错。BurnTool 完成但没有启动输出时，分别在两种已由 SDK 配置支持的速率采集原始日志，再检查 UART 引脚映射和复位结果。

若写入中断或复位后持续异常，保留原始证据，核对能否重新进入下载模式。仅在恢复包、分区和用户授权均匹配时按原板恢复方案操作，随后复测启动。无法确认时停止，保留错误码和现场配置。旧画面或历史日志不能替代本次工具记录。

## 记录与归档（执行后）

- 烧录使用 `002_baseline_flash/EXPERIMENT.md`，记录日期、Git 状态、板型、工具版本、实际参数、固件路径/长度/哈希、备份范围、逐项结果和异常。保留原始工具日志。
- 串口启动作为独立实验，使用届时下一个可用编号和 `EXPERIMENT.md`，关联烧录编号及固件哈希，保存两次复位的带时间戳原始日志。另做构建或恢复也独立编号。
- 原始日志和照片先留在 Git 外，在实验文档登记本地路径、长度和 SHA-256。公开摘要须脱敏。每次执行后据实更新[实验总表](../../EXPERIMENT_LOG.md)，记录失败或未执行项。

## 仍需现场确认

- 开发板主板准确型号、PCB 修订和 WS63 芯片/模组标识，与 `ws63` SDK target 的对应关系。
- Flash 型号和容量证据，是否匹配 SDK 提供的 Flash profile。
- 当前 Windows 端口、921600 下载适用性以及 USB-UART 对应关系。
- 对照最终包逐项确认允许写入的应用、启动镜像、参数与 NV 范围，以及擦除模式。旧演示的保留决定仅涉及应用内容，硬件写入待授权。
- Windows 上 BurnTool About/标题显示的实际版本，以及工具界面显示的 WS63 profile、擦除设置和镜像清单。

在上述板卡与 Flash 核对完成、覆盖范围确认之前，本阶段停留在烧录准备。烧录和串口启动实验将在用户确认后单独记录。

## 证据路径

- [实验 005 公开记录](../005_clean_baseline/EXPERIMENT.md)及[相对路径清单](../005_clean_baseline/artifacts.sha256)。日志和固件本地备份位于 `.local/experiments/005_clean_baseline/`。
- SDK 上传配置文件为 `~/near_link_sdk_starflash/device/soc/hisilicon/ws63v100/sdkv102/build/config/target_config/ws63/ws63.json` 和同目录下的 `deveco_config.json`。
- SDK FWPkg 生成定义位于 sdkv102 的 `tools/pkg/packet.py`、`tools/pkg/chip_packet/ws63/packet.py` 和 `tools/pkg/packet_create.py`。
- BurnTool WS63 配置文件为 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/configure/config_chip_type_ws63.ini` 和同目录下的 `config_all_chip_type.ini`、`config_setting.ini`。
- BurnTool 历史操作证据位于 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/optLog/optLog_20261220133643.txt` 与 `log.txt`。日志来自 2026-12-20 的其他固件操作。
