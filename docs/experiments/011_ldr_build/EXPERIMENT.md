# 实验 011 · HH-D01 独立 LDR 自动扫描构建

2026-12-29 22:34:05–22:34:36（UTC+8）。**`SF-011-01` 的产品构建、打包和主机模拟检查通过。** 本实验目标是用独立的 HH-D01 应用验证 sdkv102 V154 单通道自动扫描的构建路径，保留 [007 基线](../007_baseline_scheduler_fix/EXPERIMENT.md)及调度保护。构建当日接线、电测、烧录、串口和光照试验均未执行。实板上次验证版本为 [SF-007-01](../010_scheduler_fix_serial/EXPERIMENT.md)。

## 最小方案与边界

- 目标硬件为 HiHope HH-D01（WS63，厂商标称 4 MB Flash）与智能炫彩灯板 DCL VER.A 的 R12。底板 EXB_3863_V0 原槽预计将 `PHO_RES` 引到 GPIO09 / ADC2。DCL 的 Q4 集电极有 10 kΩ 上拉，与芯片启动管脚限制冲突。选独立板脱离底板、同源 3V3 和 GND，信号候选改为 **GPIO10 / ADC3**。原计划核验接头方向、通断与输出极值。2026-12-30 补充原厂板同源供电下的无表相对响应方案，三线接线照片已核对，通断与电压极值未独立测量。图纸、复用和电压限制见[接线方案](../../HARDWARE_BUDGET.md)。
- [ldr.c](../../../src/platform/ws63v102/starflash_ldr/ldr.c) 沿用 007 的入口保护。`app_run` 先锁调度，创建栈 4096 字节的任务，成功后设置优先级 24、释放 OSAL 句柄、解锁，失败路径也解锁。所有 ADC 操作在任务中完成。先 `uapi_adc_init(ADC_CLOCK_NONE)`、检查占用，再用 `uapi_adc_open_channel` 检查引脚设置。
- 每轮清空应用结果，`uapi_adc_power_en(AFE_GADC_MODE, true)` 后读 TCXO 和 LSADC 响应计数，用零初始化配置开启自动扫描，等待 20 ms，复读计数，关闭通道触发回调，复核停扫并请求下电。轮后休眠 500 ms。启用或停扫失败时退出采集。V154 关通道时转换两个可能保留旧值的 RAM 槽，手动采样固定返回 0。详见[SDK 实现与限制](../../WS63V102_SDK_AUDIT.md)。
- `seq` 是尝试序号，`ms` 是关闭扫描后的 TCXO 毫秒低 32 位，`dt` 是启用前到关闭返回的毫秒差，`irq` 是窗口内 IRQ 72 的响应计数差。两次计数查询成功、增量非零、时钟推进、仅一次回调、通道 3、非空且 `n=2` 才打印两项 `mV`。任一项超出 300–3300 mV 标记 `range=OUT`。无效窗口打印 `INVALID` 和诊断字段，省略电压。实际间隔含调度和打印开销。IRQ 增量无法证明两个槽都来自本轮。

## 版本与构建

- 初始 `main` 工作区、暂存区干净，Phase 3.2 已入库。`git switch -c feat/ldr-adc-scan` 后 HEAD 为 `8ed70505f282ca6ccb7b4b6b795bfa8ef38dbb24`。构建快照仅有 011 记录草稿、`ldr.c` 和 [BUILD.gn](../../../src/platform/ws63v102/starflash_ldr/BUILD.gn) 三个未跟踪文件，暂存区为空。仓库 `starflash_baseline/` 保留 007 源码。
- WSL2 Ubuntu 22.04.5，OpenHarmony 5.1.0.108，`nearlink_dk_3863`、`mini`、`liteos_m`，LiteOS 208.5.0，sdkv102 `1.10.102`，目标 `ws63-liteos-app`。Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0（ver105.010）。
- 本地证据根为项目下 `.local/experiments/011_ldr_build/`。在项目根执行 `python3 .local/experiments/011_ldr_build/run.py`。该一次性脚本先核对 007 的 39 项输入和产物、两份七项产物清单，再按副本路径归档 14 份配置、基线源码及 GN、整个产品 `out/`、sdkv102 的 `output/` 和 `interim_binary/ws63/libs/ohos/` 至 `previous-007/`。
- 另建副本 `applications/sample/wifi-iot/app/starflash_ldr/`，比对仓库、副本和本地存档。`applications/sample/wifi-iot/app/BUILD.gn` 的 `features`、sdkv102 的 `build/config/target_config/ws63/config.py` 和 `libs_url/ws63/cmake/ohos.cmake` 各切换一个库名。`CONFIG_ADC_SUPPORT_AUTO_SCAN=1` 仅为产品 LDR 目标显式定义，与 SDK 生成配置一致。[工作副本切换步骤](../../BASELINE_BUILD_PLAN.md)
- 脚本按构建计划第 3.1 节设置进程环境，在 `~/near_link_sdk_starflash` 根执行 `hb set -p nearlink_dk_3863`、`hb build`，退出码均为 0。`args.gn` 对比 007 仅两个时间字段不同。`build.log` 第 93、133、241、590、614、617 行分别为 LDR 编译、应用库与文件系统库归档、`sdkv102:run_sdk_build`、547/547 和产品构建成功。`sdk-build.log` 第 2020、2036 行记录目标构建成功及 `packet success!`。

## 编译、链接和模拟检查

1. 项目根执行 `python3 .local/experiments/011_ldr_build/verify.py`。核查 59 份配置、日志、Ninja、MAP 和链接文件，排除原树、旧 SDK 目录、007 应用和旧 OLED 演示。619 个 SDK 应用编译单元均位于副本 sdkv102，含 `adc.c`、`adc_porting.c`、`hal_adc_v154.c` 和 `hal_adc_v154_regs_op.c`。全部 33 个产品静态库与 SDK 中间库逐字节一致，链接引用 32 个，余 `libmbedtls.a`。ELF、BIN、签名 BIN、全包均检出新标识和格式串，未检出旧应用标识及 OLED 位图。
2. `gn format --dry-run` 和交叉 GCC `-fsyntax-only` 通过。初查 `ninja -t deps` 因 cjson NOTICE 重复规则中止，按产品参数 `-w dupbuild=warn` 仍无该目标的依赖记录。改用 `ninja -w dupbuild=warn -t commands obj/applications/sample/wifi-iot/app/starflash_ldr/libstarflash_ldr.ldr.o` 获取实际编译参数，以同一交叉 GCC 加 `-M` 核对 ADC、porting、IRQ、LiteOS、TCXO、OSAL 和应用入口头文件，均指向 sdkv102。
3. MAP 第 38734–38738、79790–79799 行显示唯一 `app_run` 注册来自 `libstarflash_ldr.a`。`riscv32-linux-musl-objdump -s -j startup --start-address=0x2304a4 --stop-address=0x2304a8 ws63-liteos-app.elf` 得到 `aaf53600`，小端指向 `starflash_ldr_entry` 的 `0x36F5AA`。用 `-d --disassemble=函数名` 核对加锁、创建、失败解锁、设优先级、释放、成功解锁，依次位于 `0x36F5BE`、`0x36F5D6`、`0x36F5DC`、`0x36F5FE`、`0x36F606`、`0x36F60A`。`ldr_task` 位于 `0x36F79E`，`ldr_scan` 位于 `0x36F622`。通道 3、IRQ 72、20 和 500 ms 均与源码相符。
4. 项目根执行 `python3 .local/experiments/011_ldr_build/check-ldr.py`。主机 GCC 11.4.0、真实 ADC 头文件和模拟内核、ADC、时钟共 21 项通过。含入口三条路径、相同读数但有 IRQ、无中断旧槽重放、丢失或重复回调、错误通道、空指针、长度 0/1/128、两次计数查询分别失败、时钟停滞、32 位回绕、量程边界及越界、开启与停止失败。模拟仅覆盖应用判断，真实 ADC IRQ 频率、采样电压和任务调度待测。

## 产物与下载候选

项目根执行 `python3 .local/experiments/011_ldr_build/verify-package.py`，检查包头、CRC16、文件索引、长度、填充、类型、参数表和有效载荷。`sha256sum -c` 按[相对路径与 SHA-256](artifacts.sha256)在副本和本地 `artifacts/` 各通过 9/9。应用库 8,444 字节、ELF 17,438,800、MAP 7,968,442、BIN 1,348,928、签名 BIN 1,349,696。产品包相对目录为 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/`。同名 SDK 包位于 sdkv102 的 `output/ws63/fwpkg/ws63-liteos-app/`，各自与产品包逐字节一致。

**2026-12-30 补记：用户已授权电气核验通过后一次 normal 下载 `ws63-liteos-app_load_only.fwpkg`，见 [D-019](../../DECISIONS_AND_OPEN_QUESTIONS.md)。** 该包由 sdkv102 `tools/pkg/chip_packet/ws63/packet.py` 第 278–282 行生成，1,381,268 字节，包头 CRC16 `0x1863`，SHA-256 为 `f34a440b7d6af4e4f08209ad4a9eb90d2cef3940b0a3dcc3a84510ddaea8a0f5`。两个载荷及其烧录参数逐项匹配下方全包的第 1、7 项。

| 两项包镜像 | File Index | File Size | Burn Addr | Burn Size | Type |
| --- | ---: | ---: | ---: | ---: | ---: |
| `root_loaderboot_sign.bin` | `0x74` | `0x7AC0` | `0x0` | `0x200000` | 0 |
| `ws63-liteos-app-sign.bin` | `0x7B44` | `0x149840` | `0x230000` | `0x149840` | 1 |

依据 [BurnTool 指南与 Loader 擦除分析](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)，Type 0 为下载 Loader，`0x200000` 字段不能解释成 2 MiB Flash 擦除。Type 1 应用有效载荷止于 `0x379840`，按 4 KiB 扇区上取整估计覆盖映射地址 **`[0x230000, 0x37A000)`**，物理偏移 **`[0x030000, 0x17A000)`**，落在应用分区 `0x20` 的 `[0x030000, 0x270000)` 内，比 007 多一扇区。该包无根参数、分区表、SSB、主备 flashboot、NV 或 Type 3 项。板上分区、实际擦写和系统运行期写入均未回读。

### 全包对照（排除在本次申请外）

`ws63-liteos-app_all.fwpkg` 为 1,508,456 字节，包头 CRC16 `0x21E0`，SHA-256 为 `17b90677b93f8e1c369aaf2ca1e0852d7a8b8c829a38d69678b044c00010d942`。前六项与 007 的记录和载荷相同，第七项应用比 007 增加 3,200 字节。

| 全包镜像 | File Index | File Size | Burn Addr | Burn Size | Type | 4 KiB 估算的 normal 映射范围 |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| `root_loaderboot_sign.bin` | `0x178` | `0x7AC0` | `0x0` | `0x200000` | 0 | 下载 Loader |
| `root_params_sign.bin` | `0x7C48` | `0x780` | `0x200000` | `0x780` | 1 | `[0x200000, 0x201000)` |
| `ssb_sign.bin` | `0x83D8` | `0x5480` | `0x202000` | `0x5480` | 1 | `[0x202000, 0x208000)` |
| `flashboot_sign.bin` | `0xD868` | `0xC1C0` | `0x220000` | `0xC1C0` | 1 | `[0x220000, 0x22D000)` |
| `flashboot_backup_sign.bin` | `0x19A38` | `0xC1C0` | `0x210000` | `0xC1C0` | 1 | `[0x210000, 0x21D000)` |
| `ws63_all_nv.bin` | `0x25C08` | `0x1000` | `0x5FC000` | `0x4000` | 1 | `[0x5FC000, 0x600000)` |
| `ws63-liteos-app-sign.bin` | `0x26C18` | `0x149840` | `0x230000` | `0x149840` | 1 | `[0x230000, 0x37A000)` |

全包可能擦除根参数所在首扇区及完整 16 KiB 运行 NV，NV 文件仅 4 KiB。两项包可避开这些下载写入，前提是实板仍保留 009 写入的匹配启动链与分区。当前对照依据为 009 工具记录、010 启动结果和两版包内容。

### 现场复核、权限与恢复

- 只读运行 `powershell.exe -NoProfile -NonInteractive -Command`，命令体见 `windows-command.txt`。`Get-Item`、`Get-FileHash -Algorithm SHA256` 复算副本及归档的 011 两项包和归档的 007 两项包，结果一致。`Get-CimInstance` 显示 CH340K（COM6）状态 OK，BurnTool 进程数为 0。工具 5.0.39 的 EXE 哈希与 002 一致，配置对应 WS63、921600。未打开端口。
- 正式下载前须再次确认同一块板、Flash 标称容量与已知告警、两份哈希、准确文件名和两行参数、COM6、921600、normal、Auto burn 关闭及无附加操作。实际 GUI 核对结果见[实验 012](../012_ldr_flash/EXPERIMENT.md)。008 和 009 在一次授权后有两条记录，本次以一次尝试为限，失败即停并保存日志。禁止全片擦除、独立 eFuse 操作和任何 eFuse 写入。
- **2026-12-30 补记。** 007 和 011 的 SDK 启动路径都含 eFuse 初始化。用户已允许 011 原厂 ADC 驱动关闭扫描通道时内部只读 eFuse 的 S/B/K 工厂校准项。重新执行 `verify-package.py` 和 `sha256sum -c`，011 与 007 的两项包哈希、镜像和烧录参数与归档一致。同源供电设计与三线照片核对相符。原图仅在本地证据根 `wiring/` 保存，附独立 `checksums.sha256`。现场复核时 Windows 未枚举到 COM6 或 CH340，BurnTool 进程数为 0。后续 012 已复核端口和装包界面并使用单次授权。禁止额外 NV 写入。
- 恢复优先候选为 `previous-007/` 下同产品目录的 `ws63-liteos-app_load_only.fwpkg`，1,378,068 字节，SHA-256 为 `1fddbc14a19c1cd4f4b208ab3b1a647166ffd30e7c21f91e2f26d45e5320a32c`。其 Loader 和 `0x148BC0` 字节应用均与 009 所用全包匹配，按扇区估算止于 `0x379000`，011 新增末扇区可能留有尾部数据。两项包恢复未上板验证。
- 另存 007 全包于 `.local/experiments/007_baseline_scheduler_fix/artifacts/` 下同产品目录，1,505,256 字节，SHA-256 为 `ae498657f24a15e3cf26dbe486150ed175ae5f4496ef6fecc87643fbfb66d4e3`。全包恢复涉及启动区和 NV，无法还原个性化 NV。若下载中断或持续异常，先核实能否重入下载模式。重试、恢复或扩大写入范围各须另行授权。

## 警告与 Q-013 复核

构建中出现 ccache 禁用、预加载默认 arm、GN 忽略 `precise_branch`、cjson NOTICE 重复规则、依赖校验、9 处隐式函数声明与 SLE 适配指针类型警告。实际交叉编译参数为 RISC-V ilp32f。SDK 日志还有 Kconfig 默认值、NV 中间文件缺失、`coap_net.c` 三处跳过初始化和 18 次 `new failed1.`。签名工具提示仍待解释，未独立验签。

在本地证据根执行 `python3 q013.py`，对照两版 `mconfig.h`、包内参数与 ELF。下表的串口观察来自 [010](../010_scheduler_fix_serial/EXPERIMENT.md)，011 仅作静态分析。

| 010 观察 | 复核与 ADC 影响 |
| --- | --- |
| 早期 Flash `0x80001341` | 对应 `ERRCODE_SFC_FLASH_NOT_SUPPORT`，随后 SSB、Flash 初始化报告成功。实际 Flash ID、容量和最早期报错来源仍待核实。重启、异常或调度器未启动的窗口不能用于采样判断。 |
| IRQ 53、46 重复创建 | 分别是 UART0、BT_BB_BLE。按 `chip_core_irq.h`，LSADC 为 `26 + 46 = 72`。未见同号冲突。串口仍可能缺行，需核对启动、序号、主机时戳和 IRQ 72 增量。 |
| LittleFS 初始化失败，格式化 -28，挂载 -84 | 目标配置第 527 行及两版 `mconfig.h` 第 123 行都选 51（`0x33`），两包 `params.bin` 均给出偏移 `0x3F3000`、长度 0。`middleware/chips/ws63/littlefs/littlefs_adapt.c` 第 98–150 行拒绝零长度，随后仍尝试挂载和格式化。与无可用块的现象吻合，实板分区待核。LDR 任务只用内存、时钟、中断和串口，持久化功能另测。 |
| `thread[11] func null` 与两条优先级参数无效 | 007、011 的 `g_app_tasks` 分别在 `0x254784`、`0x2547D4`。按每项 16 字节解析，第 11 项（从 0 数）均为 `radar_demo`，函数指针为 0。`application/ws63/ws63_liteos_application/main.c` 第 282–286 行打印后跳过。两条空句柄优先级告警调用方未定位。须单独确认 LDR 任务启动与持续输出。 |

## 上板后的采集计划（未执行）

1. 一次下载、串口采集按实际发生顺序分别取下一个空闲实验号。无表时记录断电接线复核结果与供电依据。如另做独立电测，单独编号并记录仪表、网络、光源与距离、参考地、供电和各状态电压。下载记录工具版本、配置、选包和操作日志，核对尝试次数。每项保留原始证据、大小与哈希，更新[实验总表](../../EXPERIMENT_LOG.md)。
2. 串口沿用 010 的 COM6、115200、8N1、无流控，DTR/RTS 关闭，只接收。记录从复位前开始的原始字节、各接收块的主机时间与单调毫秒、偏移、长度、每次光照操作的实际时间标记。期望启动串为 `[StarFlash-Seat] SF-011-01 LDR started ch=3 irq=72`。先核对启动和注册，再看窗口。`adc_port_register_irq failed`、`efuse read failed!`、异常复位或任务退出时该段无效。
3. 固定光源、距离和方向，正常、遮挡 R12、增强、恢复原光照各至少 10 秒，按同一顺序重复两轮。保留过渡记录，稳态统计排除每段前 2 秒，目标每段至少 10 个量程内有效窗口。若光敏电路饱和、长期量程外或有效窗口不足，单列观察与限制。
4. 逐轮比对 `seq` 连续性、相邻 `ms` 差、`dt`、主机时差与 IRQ 增量。分别统计缺行、重复、`INVALID`、`OUT`、两槽差值及重复对。两槽均有效时按窗口均值统计最小值、中位数、最大值，比较遮挡和增强相对正常的变化、恢复偏差及两轮一致性。无表时以光照操作时间为参照，只评价 ADC 报告值的相对响应。有独立电测时再比对变化方向。若变化落在段内波动范围或只看到两个饱和平台，如实报告可分辨的状态。后续实测见[实验 013](../013_ldr_serial/EXPERIMENT.md)。

## 本地证据

`.local/experiments/011_ldr_build/` 的 `checksums.sha256` 覆盖 49 份原件和配置。`inputs-outputs.txt` 记录 63 项路径、大小与 SHA-256。`artifacts/` 和 `previous-007/` 分别按 011、[007 清单](../007_baseline_scheduler_fix/artifacts.sha256)核验。曾在 011 目录误用 007 的原件清单，17 项不匹配。按对应目录重查 007 原件 27/27、007 两处产物各 7/7、011 原件 49/49、011 两处产物各 9/9 均通过。

公开记录只摘要摘录结果与原件行号，省略本机路径、用户信息、照片、SDK 源码、二进制和完整日志。公开 `artifacts.sha256` 使用副本相对路径，与本地同名清单逐字节相同。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `ldr.c` | 4882 | `03de3f4a0cc32600ee5765fb34f28231923bbc3faca5eb2a8c735040baecad26` |
| `BUILD.gn` | 497 | `781146f790c5d5c17e20135ddd6032ac3ff7b80209df514ca28437cb9c5462b1` |
| `build.log` | 77159 | `94c7fcff6b377849bdf5c62ca8f13229e6879779c2049255235869b65a6ee24c` |
| `product-build.log` | 159456 | `4286490b78bef6f09d135abab75f1d746fee7285f1d166b04d96a167cc64ec15` |
| `sdk-build.log` | 152456 | `b6bc9ce907dcad651bc4f23cc2df92e8fc2616ebf4f6a0442a86e9327a16cfdc` |
| `exit-codes.txt` | 232 | `54529a027934c315f958cc4016add5bf1ee5583e5b218bc8f55bc2a98f653e8d` |
| `sdk-config.diff` | 1822 | `890c1e95cdeecfc949fa0e2eef018b9160fc0155fdc287d5c20f521083b358b3` |
| `inputs-outputs.txt` | 11369 | `8a28b279b3cf446b5dfbf3880a45e7206c61ca20f2b3be7e6c3016d33dc066a2` |
| `verification.txt` | 2902 | `0a89f03513fec759728c8822be241e13fedf00b68d3cc0a050ac6f3fcd757555` |
| `entry-objdump.txt` | 32489 | `248e04edeaf30f39ac6199384d6d56a0e0991e10b102b22c55abaa5f196a0912` |
| `check-ldr.txt` | 621 | `fb1f26b7910f99ecf19f4e38b36fddc24a729875874852870a9c06de31a0dceb` |
| `package-check.txt` | 2852 | `938031f78eabfe707ca118db72c2050ff0b16b387c9c9d33cc0ecc97e5923f1f` |
| `windows-check.txt` | 354 | `bc77178bc918bdb0d7a3885abd19861926ffa72b8b53f876564ca3449e1be787` |
| `q013.txt` | 1600 | `5b5545b3232ee9d107f23b6557cded062f103ed8ee9b434af046dcea216148cc` |
| `artifacts.sha256` | 1397 | `173f8dd1066374165510305f3ab4e35fb2719075d7a956bde720c02466118025` |
| `checksums.sha256` | 4825 | `a181b9bb8fec67300c905db3f6fea4de347543cf666ee90cbb06009166fb637f` |
