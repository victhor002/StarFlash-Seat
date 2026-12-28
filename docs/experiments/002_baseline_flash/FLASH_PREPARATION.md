# Phase 3.2 基线固件烧录准备

日期为 2026-12-28

状态为准备审查完成。烧录、复位和串口启动验证均未执行。本文不是实验成功记录。

## 结论

目前不具备无条件安全烧录条件。SDK target、FWPkg 格式、包内地址和 BurnTool 参数已有本地证据，候选文件为 `ws63-liteos-app_all.fwpkg`。仍需现场确认开发板准确型号与修订、Flash 芯片丝印，并确认覆盖当前 demo 和 NV 内容是可接受的。

用户报告的 Windows 端口为 COM6。当前 WSL2 中没有可见的 `/dev/ttyS*`、`/dev/ttyUSB*` 或 `/dev/ttyACM*`，后续使用 Windows 原生 BurnTool 和 Windows 串口监视器。

## 已从 SDK 与工具资料确认

### SDK target 与固件格式

- Phase 3.1 使用 WS63 SDK V1.0.2，SDK 版本宏为 `1.10.102`，构建 target 为 `ws63-liteos-app`。
- `build/config/target_config/ws63/ws63.json` 将上传文件设为 `output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg`，串口上传默认速率为 921600，上传协议包含 `serial`。`deveco_config.json` 指向同一个 FWPkg。
- SDK `packet_allinone.py` 定义 `.fwpkg` 内容为 WS63 多镜像封包。BurnTool 5.0.39 的本地操作日志也记录了直接选择 `.fwpkg` 并展开镜像列表。ELF 和 MAP 是分析产物，不是本次推荐的烧录输入。
- BurnTool 配置将芯片 ID 13 映射到 WS63，WS63 配置的 `BAUD` 为 921600，`isErase` 为 1。该配置表示擦除选项已开启，但仅凭 INI 不能确认擦除范围。

### FWPkg 实际检查

文件路径为 `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg`。大小为 1,508,264 bytes，SHA-256 为 `da0d5ea4d5d9b9caa6e8bb7779d2d9f072fa38c3062f3a45b248421e3fa5c714`。

SDK 封包脚本定义了 12-byte header 和每项 52-byte image metadata。本次解析到 magic `0xEFBEADDF`、7 项、header CRC16 `0xC600`。按 SDK 的 CRC16 算法重算结果也是 `0xC600`，声明长度与实际文件长度一致。

| 包内镜像 | 地址字段 | 镜像大小 | burn size | 类型字段 |
| --- | ---: | ---: | ---: | ---: |
| `root_loaderboot_sign.bin` | `0x000000` | `0x7AC0` | `0x200000` | 0 |
| `root_params_sign.bin` | `0x200000` | `0x0780` | `0x0780` | 1 |
| `ssb_sign.bin` | `0x202000` | `0x5480` | `0x5480` | 1 |
| `flashboot_sign.bin` | `0x220000` | `0xC1C0` | `0xC1C0` | 1 |
| `flashboot_backup_sign.bin` | `0x210000` | `0xC1C0` | `0xC1C0` | 1 |
| `ws63_all_nv.bin` | `0x5FC000` | `0x1000` | `0x4000` | 1 |
| `ws63-liteos-app-sign.bin` | `0x230000` | `0x149780` | `0x149780` | 1 |

这些是 FWPkg metadata 中的地址字段，由 SDK 封包脚本生成。BurnTool 操作时选择完整 FWPkg，不在界面另填地址。SDK 脚本用类型 3 表示 eFuse payload，本次 7 项中没有类型 3，也没有 `efuse_cfg.bin`。因此本 FWPkg 本身没有 eFuse 写入项。

签名工具日志报告 loaderboot、参数区、SSB、flashboot 和应用签名镜像生成成功。FWPkg 中相应文件名带 `_sign`。本次没有使用独立密码学验证器重新验证每个镜像签名，因此结论是“由 SDK 签名流程生成并打入 FWPkg”，不是独立验证了签名与当前板上安全根密钥匹配。

本仓库提供的 `01_oled_demo-2026-2-4.fwpkg` 在 BurnTool 历史日志中于 COM6 记录为烧写成功。候选 FWPkg 与该包的 loaderboot、params、SSB、flashboot、flashboot backup 和 NV 六项内容逐字节相同，应用镜像不同。这支持二者属于同一套烧录格式和引导链，但不能单独证明当前 COM6 对应的仍是同一块板。

### `new failed1.`

该字面量存在于 SDK 附带的 stripped `sign_tool_pltuni` 二进制中，SDK 可读源码中没有对应实现或说明。Phase 3.1 日志在多次 `type: 0` 签名配置后输出该行，随后继续出现 `read file`、`Final.` 和对应镜像生成成功记录。现有证据无法确定该字符串的内部语义，也不能仅凭它判定签名失败或无害。

### Flash 与分区证据

- 本次构建使用 SDK 的 `ws63` board target。项目产品目录为 `vendor/hihope/nearlink_dk_3863`。用户提供的套件说明书把主板描述为 WS63 Wi-Fi 主板，但当前照片和说明书未能确认实物板卡修订或 Flash 芯片丝印。
- SDK `flash_config_info.c` 列出的具体 Flash profile 是 GigaDevice GD25Q32、4 MiB，另有 unknown profile、512 KiB。`memory_config_common.h` 同时定义了从 `0x200000` 开始、长度 8 MiB 的映射区域。它们是 SDK 配置证据，不是当前实物 Flash 的识别结果。
- FWPkg 中最高的 NV 地址字段为 `0x5FC000`。SDK 的 `FLASH_START` 为 `0x200000`，按该映射换算偏移为 `0x3FC000`。实际兼容性仍取决于板上 Flash 型号及启动配置。
- `middleware/chips/ws63/partition/partition_porting.c` 的 `g_image_path` 为空数组。本次可确认的是生成包内的镜像地址 metadata，不能从该文件确认完整的实物产品分区布局。

## 从 Phase 3.1 构建日志确认

- 构建命令退出码为 0，日志含 `Build target:ws63_liteos_app success` 和 `packet success!`。
- FWPkg SHA-256 与 Phase 3.1 记录一致。构建日志报告多个签名镜像生成成功。
- `new failed1.` 出现在签名工具输出中，但没有 SDK 源码注释给出含义。
- BurnTool 的既有日志记录了 2026-12-20 对其他 `.fwpkg` 的操作，其中一笔 COM6 结果为成功。BurnTool 主日志显示该笔使用 921600。它不是本次候选包的烧录结果。

## BurnTool 操作准备

BurnTool 可执行文件位于 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/BurnTool.exe`。本地目录标识为 5.0.39。随附的 `WS63V100 BurnTool工具 使用指南_01.pdf` 在当前环境缺少可用 PDF 文本提取器，因此具体 UI 控件名称不作断言。以下步骤依据 SDK 配置、BurnTool INI 和已有操作日志整理。

1. 在 Windows 原生环境启动 BurnTool 5.0.39，确认工具芯片类型为 WS63。关闭其他正在占用 COM6 的串口程序。
2. 串口选择 COM6，烧录波特率设为 921600。WS63 profile 的默认配置也是 921600。除工具已有设置外，不额外指定烧录地址。
3. 选择 `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg` 对应的 Windows 可访问路径。不要选择 ELF 或 MAP。
4. 检查工具识别出的 7 项是否与本文件的 FWPkg 表一致。配置文件中 `isErase=1`，擦除范围尚未从本地资料确认。若 UI 另有“全片擦除”一类选项，不要额外打开。
5. 只有完成板卡和 Flash 型号核对，并确认允许替换当前固件及 NV 后，才执行下载。保存该次 BurnTool 操作日志、工具版本、端口、波特率、FWPkg SHA-256 和最终结果。
6. BurnTool 释放 COM6 后，再启动串口监视器并复位开发板。不要让 BurnTool 和串口监视器同时占用 COM6。

## 串口与启动验证

- 下载链路使用 COM6、921600。BurnTool 配置文件未单独记录 data bits、parity 和 stop bits，不能把这些参数说成已由 BurnTool 配置确认。
- SDK target 的 console 配置是 115200、parity `N`、`stop_bit` 为 `0`。构建生成的 `mconfig.h` 还显示 `DEBUG_UART=0`、debug UART 115200，以及 `LOG_UART=1`、log UART 921600。SDK UART 实现使用 8 data bits、no parity、1 stop bit。
- 启动监视先在 Windows 串口工具选 COM6、115200、8N1、无硬件流控。若输出为空或乱码，关闭端口后用 COM6、921600、8N1 再检查。SDK 有两个 UART 速率配置，实物 USB-UART 与 UART0/UART1 的连线对应关系尚未从当前资料确认。`CONFIG_DYNAMIC_UART_ID_BINDDING` 允许 debug UART bus ID 从 NV 读取，烧录包中的 NV 和板上串口接线都可能影响 COM6 实际看到的通道。
- SDK `application/ws63/ws63_liteos_application/main.c` 的 app task 在启动后约 1 秒进入任务，随后每约 10 秒通过 `PRINT` 输出一条包含 `[SYS INFO] mem: used:... free:... log: drop/all[...]` 的行。`PRINT` 走 debug UART，默认配置是 UART0、115200。该周期输出可作为应用任务持续运行的判据。它不是座位业务功能验证。

成功判据需要同时满足以下条件。

- BurnTool 本次日志明确报告写入完成，且没有镜像下载或校验错误。
- 复位后能在对应 UART 速率下收到稳定启动输出。
- 约 10 秒周期的 `[SYS INFO]` 行可重复观察，期间没有反复异常、HardFault 或重启。
- 再次手动复位后能重复启动。构建成功或 BurnTool 显示完成都不能单独作为启动成功证据。

失败排查按串口占用与 COM6 选择、115200/921600 速率、驱动和数据线、板卡复位、FWPkg SHA-256、BurnTool 识别的镜像列表、板卡 Flash 型号顺序检查。出现写入失败时先保留原始工具日志和错误码，不通过反复切换擦除选项试错。BurnTool 完成但没有启动输出时，分别在两种已由 SDK 配置支持的速率采集原始日志，再检查 UART 引脚映射和复位结果。

## 仍需现场确认

- 开发板主板准确型号、PCB 修订和 WS63 芯片/模组标识，与 `ws63` SDK target 的对应关系。
- 板上 Flash 芯片丝印及容量，是否匹配 SDK 提供的 Flash profile。
- COM6 当前确实对应这块开发板，且 921600 下载链路可用。历史 COM6 成功记录只作参考。
- COM6 对应 UART0 还是 UART1，以确定启动日志的主监视速率。
- 接受全量基线包覆盖当前 demo、启动镜像和 NV 内容。
- Windows 上 BurnTool About/标题显示的实际版本，以及工具界面显示的 WS63 profile、擦除设置和镜像清单。

在上述板卡与 Flash 核对完成、覆盖范围确认之前，本阶段停留在烧录准备。烧录和串口启动实验将在用户确认后单独记录。

## 证据路径

- Phase 3.1 材料包括 `docs/BASELINE_BUILD_RESULT.md`、`docs/experiments/001_baseline_build/EXPERIMENT.md` 和 `docs/experiments/001_baseline_build/build.public.txt`。
- SDK 上传配置文件为 `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/build/config/target_config/ws63/ws63.json` 和同目录下的 `deveco_config.json`。
- SDK FWPkg 生成定义位于 `~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/build/config/target_config/ws63/sign_encry/packet_allinone.py` 和 `packet_create.py`。
- BurnTool WS63 配置文件为 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/configure/config_chip_type_ws63.ini` 和同目录下的 `config_all_chip_type.ini`。
- BurnTool 历史操作证据位于 `references/ws63星闪智能家居套件/06-工具包/BurnTool_5.0.39/BurnTool/optLog/optLog_20261220133643.txt` 与 `log.txt`。日志来自 2026-12-20 的其他固件操作。
