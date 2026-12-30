# 实验 025 · HH-D01 GPIO07 独立输出构建与下载前核对

2026-12-30 17:07:39–17:08:07（UTC+8）。**构建、SDK 子目标、封包和主机模拟通过。** 实板最近验证为 [SF-020-01](../022_oled_serial/EXPERIMENT.md)。本次未烧录、采集串口或验证亮灭。

## 目的与环境

验证 `SF-025-01` 单任务控制 [SSL 红灯](../../HARDWARE_BUDGET.md#gpio07-与红绿灯板)的构建链。HH-D01，WS63 系列，规格书标称 4 MB Flash。计划两板独立，GPIO07 模式 0，禁用内拉，预期高有效。构建后已核 SSL VER.A 丝印和三线照片，用户已确认接线，电平未测。

- `feat/gpio-led`，HEAD `9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2`。构建时新增 LED 源码、GN、023 与 024 的产物清单，全部未暂存。主目录另有文档修改。
- WSL2 Ubuntu 22.04，Python 3.10.12，ohos-build 1.0.0，GN 2023 (d823fd85)，Ninja 1.12.0，CMake 3.22.1，Make 4.3，RISC-V GCC 7.3.0 ver105.010。nearlink_dk_3863、mini、liteos_m，sdkv102 `1.10.102`，目标 `ws63-liteos-app`。
- 在工作树根执行 `python3 .local/experiments/025_led_build/run.py --check`，通过后同命令去掉 `--check`。脚本在 [SDK 副本根](../../BASELINE_BUILD_PLAN.md#67-led-应用切换与构建核对)执行 `hb set -p nearlink_dk_3863`（退出 0）和 `hb build`。应用选择为产品 GN、config.py、ohos.cmake 的 `starflash_led`，旧输出和 OHOS 中间库分开归档。
- 工作树根用 `D=.local/experiments/025_led_build`，依次执行 `python3 "$D/check-led.py"`、`python3 "$D/verify.py"`、`python3 "$D/verify-package.py"`。主机 GCC 11.4.0 模拟任务入口、8 次交替与错误路径，复核驱动头、应用标识、唯一入口、库来源、包头 CRC16 和载荷。未独立验签。

## 结果与程序行为

1. 复核 024 源码、配置、两份 9 项产物和四版恢复备份。只改应用标识，构建进程启用 `PYTHONFAULTHANDLER=1`。build.log 第 93、128、602、614、617 行记录编译、归档、phone_parts_list、547/547 和成功。sdk-build.log 第 430、831、2020、2036 行分别确认 flashboot、loaderboot、liteos_app 与封包成功，flashboot.mem 为 20,109 字节。与 020 的产品 args.gn 仅两个时间字段不同。[023](../023_led_build/EXPERIMENT.md) 和 [024](../024_led_rebuild/EXPERIMENT.md) 的故障未复现，根因未定。
2. Ninja 参数下 GCC 依赖与语法检查通过，619 个 SDK 应用编译单元均来自 sdkv102。33 个产品库与 OHOS 中间库逐字节相同，链接 32 个，余 libmbedtls.a。检查 59 份配置、日志、MAP 等，未见旧 SDK 路径或旧应用。ELF、BIN、签名 BIN、全包含 025 标识，未见历史标识与旧 OLED 位图。
3. MAP 第 38914–38918 行唯一 app_run 槽 0x2304A4 来自 libstarflash_led.a，ELF 指向 0x36ED38。反汇编确认 [007 调度锁](../007_baseline_scheduler_fix/EXPERIMENT.md)、创建、调优先级、释放句柄和解锁。单任务栈 4096，优先级 24。PINCTRL 为 ROM 接口。`uapi_gpio_set_val` 0x3599F8 和 `uapi_gpio_get_output_val` 0x359A2A 分别调用 V150 的 0x26698A 和 0x2669D6。[驱动依据](../../WS63V102_SDK_AUDIT.md#51-gpio-与-pinctrl)
4. [程序](../../../src/platform/ws63v102/starflash_led/led.c) 遇启动复用非 GPIO 即退出。先使能输出再写低，此间瞬态未测。逐次核对模式、内拉和方向，显式交替写低、高，记录 `seq/ms/cmd/reg` 后休眠 1000 ms。配置变化、写失败或回读不符则报错退出，最后电平需现场确认。`reg` 只反映寄存器。主机模拟使用 SDK 驱动头，覆盖正常创建、创建失败、优先级失败，8 次交替后复用改变，三种配置失败、方向或内拉不符、初始复用忙、写失败和回读不符。

## 烧录前核对与恢复

唯一候选为 SDK 副本 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,644 字节，SHA-256 `534fc2fc083ef9511b109cf8f8aae0e39a8e4a8488892b48ff2216dfda2bb64f`，头 CRC16 0xEBEA。按 sdkv102 `tools/pkg/chip_packet/ws63/packet.py` 第 278–282 行核对两项、长度、填充和载荷，与全包首尾项一致。023、024 同名同长度，必须逐字核对哈希。

| 镜像 | File Index | File Size | Burn Addr | Burn Size | Type |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0x74 | 0x7AC0 | 0 | 0x200000 | 0 |
| ws63-liteos-app-sign.bin | 0x7B44 | 0x148E00 | 0x230000 | 0x148E00 | 1 |

- Type 0 加载 Loader。Type 1 写应用至 0x378E00 前。按 [normal 依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)向上取整到 4 KiB，估计映射 `[0x230000, 0x379000)`、物理 `[0x030000, 0x179000)`，位于分区 0x20 的 `[0x030000, 0x270000)` 内。比 020 少一扇区，旧尾扇区可能保留。实际 Flash ID、板上分区、擦写范围未回读。
- 沿用 [009](../009_scheduler_fix_flash/EXPERIMENT.md) 启动链。两项包不含根参数、分区表、SSB、主备 flashboot、NV 和 eFuse 镜像。全包前六项与 007、011、014、020 相同，涉及首扇区、启动区和运行 NV `[0x5FC000, 0x600000)`，排除全包。应用未调用 NV 或 eFuse，系统链接 uapi_nv_init 和 uapi_efuse_init，运行期 NV 行为未验证。
- Windows 17:09:46 用 `powershell.exe -NoProfile -NonInteractive -Command` 加载 windows-command.txt，只读核对 025 产品和私有归档、020、014、011、007 两项包大小和哈希，与 WSL 一致。CH340K COM6 状态 OK，BurnTool 进程 0。现场仍须复查工具、端口、装包路径、哈希、两行和选项。
- 首选恢复为 023 私有目录 `previous-020/` 下同产品路径的 020 两项包，1,381,012 字节，SHA-256 `da5cbb73c05fb58eaf76289996cee86b31a5ac42f1a75d5e1b42ac7da033b4e5`。其余三版见[切换记录](../../BASELINE_BUILD_PLAN.md#64-实验-011-的应用切换与-007-备份)。恢复未实测，应用包无法恢复个性化 NV。
- D-019 至 D-021 均已用。D-022 已授权[实验 026](../026_led_flash/EXPERIMENT.md) 同板一次手动 normal，仅加载 Loader、覆盖上述应用区。预定 BurnTool 5.0.39、WS63、COM6、921600、Auto burn 关、Auto disconnect 开。禁止全片擦除、额外 NV 写入和 eFuse 操作。失败即停，重试或恢复另取授权。

## 现场准备补记（2026-12-30）

用户提供 SSL VER.A 正反面照片，图中排针空置。第二张背面与 HH-K01 V1.1 图 2-20 朝向一致。按元件面丝印、背面缺针位置、表 2-12 和原理图核对，J7 从上第 4 针为 RED，J1 从上第 3、4 针分别为 3V3、GND。原照在本地 025 及对应备份的 wiring/ 中，独立 board.sha256 各复核 2/2。尚未测量通断、阻值或电平。

随后收到全景、SSL 端和 HH-D01 端三张接线照片。SSL 端从右数 J7 第 4 针接橙线，J1 第 3、4 针分别接红、棕线。主控橙线接 GPIO07。主控电源排的空针间距符合 3V3 与 GND 之间留空 VIN 的设计，部分丝印被接头遮挡，线身部分出框。用户已确认 RST 空、3V3 红、VIN 空、GND 棕和 GPIO07 接 RED。两份 wiring/ 的 connections.sha256 各通过 3/3，独立于原构建清单。复核 025、020、014、011、007 产物清单分别通过 9、9、9、9、7 项。复跑 verify-package.py 与 package-check.txt 一致。

## 现场验收计划

1. 拔 USB 及其他电源，按[三线方案](../../HARDWARE_BUDGET.md#gpio07-与红绿灯板)现场确认主控 RST、VIN 空置，3V3 红线、GND 棕线及三线两端对应。另立下载实验，留存工具日志、现场选项、镜像表、开始与结束回显，核查尝试次数。
2. 下载成功且端口释放后另立实板实验。COM6、115200、8N1、无流控、DTR/RTS 关。只读保存原始字节、接收块时间戳与偏移。分两轮各短按一次 RST，尽量让红灯、复位动作和串口同框。
3. 每轮各一次 `SF-025-01 LED started pin=7 active=1 interval_ms=1000`，连续 seq 1–8，cmd 与 reg 同为 0、1 交替。记录七段板端时间差及均值，目标约 1 秒，含调度和打印开销。视频逐段核对 D1 灭、亮交替，至少三次完整亮灭，区分主板电源灯。分时证据单列，无法同步时保留对应关系待核。检查 GPIO 报错、异常复位和 Q-013 的 Flash、IRQ、LittleFS、任务参数告警。

## 限制与本地证据

构建可见 ccache 缺失、PRELOAD 默认 arm、GN 无效参数、依赖配置与 cjson NOTICE 重复警告，其他源码 9 处隐式声明。SDK 有 Kconfig 默认值、NV 中间文件缺失、coap_net.c 跨初始化跳转警告及 18 次 `new failed1.`，后者含义待查。CONFIG_LFS_PARTITION_ID 仍为 51，Q-013 待实板复核。

[九项产物路径及 SHA-256](artifacts.sha256) 以 SDK 副本根为基准。原件位于 `.local/experiments/025_led_build/`。inputs-outputs.txt 含 55 项绝对路径、大小及校验值。除 previous 目录外，另存 `.local/backups/20261230-led/025_led_build/`，两份均通过 64/64。公开仅列相对路径和脱敏摘要。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| led.c | 3328 | `46e01e2b74447f807b33c395c4ac7c558530833922dff0f4265035a7fc8965f5` |
| BUILD.gn | 470 | `d597ee47aab1bdc6598e0a3752a3786b814b9256db068d551a67ce813734af15` |
| build.log | 77158 | `e9fe534c027cca9d2465d225b5b275dd6db65bb214cc4f1c25d6e71eb95e5eac` |
| product-build.log | 159456 | `e16f3164a95f89c289f22c537161cce69b4c6fa9548fe25848a1b5cbaf9f74c2` |
| sdk-build.log | 152456 | `75a2a794de219131ed36a3cc9d84fddbbc56595f2f93368deb9a37e6f00a6e6b` |
| check-led.txt | 263 | `10f52bbd105dcd5b025831c179a9b66fadf1873e8fcc966781fefe3c68dbb208` |
| windows-check.txt | 634 | `9b5f066d754759ccce446cdacdaa3a0483f55c0846859d8ea501ff894118a0d4` |
| inputs-outputs.txt | 9984 | `a3fc190e5100a9ad6a86a886c92bbb9dbad26f612521a3c5959de8b13c2ecb2c` |
| checksums.sha256 | 7195 | `02587805d5dcbf1f99428e87b351cc3539c4b3eeb4700909d4a9b2bb9d091c50` |
| libstarflash_led.a | 5896 | `3be52777302e05a8b86e71d91cea7ec3cd01f225017e7b071089201b7a6ddaf0` |
| ws63-liteos-app.elf | 17390904 | `d323f83293e40822f7f4b50f39ad3963446045f1f75cd6b41f0fcdab7c6c7450` |
| ws63-liteos-app.map | 7964756 | `4ef93cbeed97c5eb188beb381166b0b80fc6e97620a60c07f838b5c602224d76` |
| ws63-liteos-app.bin | 1346304 | `f5225faf7f9966769c4a2135a6bf2dad3826707682d437546e30b03623b98457` |
| ws63-liteos-app-sign.bin | 1347072 | `fe18e22e9b4fa6f13c922fb7d81bcbaefc05ed982124a18e2e3fbe4dfecb8cac` |
| ws63-liteos-app_all.fwpkg | 1505832 | `9d3eecb8b3564f60402c932aadacadfcddd4209e2e120dc8b914f7291113d0cc` |
| ws63-liteos-app_load_only.fwpkg | 1378644 | `534fc2fc083ef9511b109cf8f8aae0e39a8e4a8488892b48ff2216dfda2bb64f` |
