# 实验 020 · HH-D01 独立 OLED 显示构建

2026-12-30 15:54:55–15:55:33（UTC+8）。为 HiHope HH-D01（WS63，标称 4 MB Flash）构建独立 SSD1306 测试程序 `SF-020-01`。**产品构建、封包、静态核对与主机模拟通过。** 构建时实板最近验证为 [SF-014-01](../019_button_confirm/EXPERIMENT.md)。本次未烧录、采集串口或验证屏幕，D-019、D-020 均已使用。

## 最小实验与依据

- [硬件核对](../../HARDWARE_BUDGET.md#oled-独立显示)记录照片、图纸版本和针位差异。两板独立，同源 3V3。只向七位地址 `0x3C` 写入，实物地址与上拉待核实。
- [程序](../../../src/platform/ws63v102/starflash_oled/oled.c)按设备驱动指南第 23–25 页、sdkv102 的 `application/samples/peripheral/i2c/i2c_master_demo.c` 和 `include/driver/{i2c,pinctrl}.h` 调用 `uapi_i2c_master_init(I2C_BUS_1, 100000, 0)`。通用样例 Kconfig 默认总线 2、SCL 8、SDA 9、模式 3、地址 0x49，示例速率 400 kHz。WS63 的 platform_core.h 仅有两路。porting/i2c/i2c_porting.h 中 I²C1 SDA、SCL 对应 0x4400D03C、0x4400D040，与 UART1 共用。porting 测试初始化与套件 easy_i2c 均使用模式 2。pinctrl_porting_ws63.c 允许 GPIO15、16 使用该模式。每次写前读回复用。
- `drivers/drivers/driver/i2c/i2c.c` 轮询写由 i2c_porting_lock 在数据传输期间锁中断。V150 默认单批上限 0xFFFFFFFF，应用每次最多发控制字和 8 字节数据。hal_i2c_v150_master.c 左移七位地址生成写字节 0x78，hal_i2c_v150_comm.c 处理 ACK 和超时。首个写失败打印控制字与返回码（ACK 错误 0x80001314，超时 0x80001313），停止刷新并反初始化。引脚或主机初始化失败也退出。
- 套件屏幕实验手册第 3–6 页、04-参考源代码中 01_oled_demo 依赖 oled_ssd1306。该库使用 IoSetFunc、IoTI2cInit、IoTI2cWrite，GN 引用旧 sdk/。同套件 easy_i2c 用原生 API，封装忽略返回值。[实验 001 原树](../../BASELINE_BUILD_RESULT.md)另有本地位图及混版适配对象。020 直接使用 sdkv102 API，自绘图案。
- 单任务，栈 4096、优先级 24，沿用 [007](../007_baseline_scheduler_fix/EXPERIMENT.md) 调度锁。等待 200 ms，按 SSD1306 Rev 1.1 第 8–10 章和电荷泵附录设置关屏、停止滚动、64 行、页寻址、正常显示和内部电荷泵。命令控制字 0x00，数据 0x40。逐页覆盖 8 × 128 字节，首帧写完才开屏。完整写成功后报帧号，休眠 2000 ms 再重画。实际周期含传输和调度。

## 构建与检查

1. `feat/oled-display`，HEAD `fbce86b4990b255e728d05222e8f1affaf2f64a6`。构建时仅新增应用源码与 GN，未暂存。主目录另有文档修改。WSL2 Ubuntu 22.04，OpenHarmony 产品 nearlink_dk_3863，mini、liteos_m，sdkv102 宏 1.10.102，目标 ws63-liteos-app。Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0（ver105.010）。
2. 工作树根执行 `python3 .local/experiments/020_oled_build/run.py --check`，复算 014 的 50 项输入与产物，核对 007、011、014 源码、选择和两份产物各 7/7、9/9、9/9。同脚本去掉 --check，按[切换步骤第 6.6 节](../../BASELINE_BUILD_PLAN.md)归档原输出。副本根执行 `hb set -p nearlink_dk_3863`、`hb build`，均退出 0。与 014 的产品 args.gn 只差两个时间字段。build.log 第 100、126、614、617 行为编译、归档、547/547 和成功，sdk-build.log 第 2036 行 packet success!。
3. 工作树根用 python3 运行同一私有目录的 verify.py、verify-package.py、check-oled.py。交叉 GCC 按 Ninja 命令执行 -M 与 -fsyntax-only，gn format --dry-run 通过。临时去掉诊断保护的对照触发其他 SoC 宏未定义，应用仅在包含 i2c.h 时屏蔽 -Wundef，保留 -Werror。8 个关键头来自副本 sdkv102，mconfig.h 启用 I2C 主机与 V150，未启用 INT、DMA。619 个 SDK 应用编译单元均在 sdkv102 下。33 份产品库与中间库逐字节相同，链接 32 份，余 libmbedtls.a。检查 59 份输入、日志和 MAP，未见旧 SDK 路径或旧应用。ELF、BIN、签名 BIN、全包含新标识，未检出旧 768 字节位图和历史标识。
4. MAP 第 38786–38790 行唯一 app_run 槽 0x2304A4 来自 libstarflash_oled.a。ELF 指针指向 0x36F42C。反汇编确认调度锁、创建、调优先级、释放句柄和解锁，及 I²C 初始化 0x359AF6、写入 0x359B4E。PINCTRL 设置与读回为 ROM 接口。主机 GCC 11.4.0 使用实际驱动头和模拟 OSAL、PINCTRL、I²C。验证任务成功、创建失败、优先级失败，两脚设置、读回及主机初始化失败。第 1–278 次写入逐位置注入 ACK 错误或超时，验证首次失败即停与成功帧数。六帧逐像素比对 49,152 点通过。
5. 警告包括 ccache 缺失、PRELOAD 默认 arm、GN 参数无效、cjson NOTICE 重复、依赖配置和 9 处其他源码隐式声明。SDK 仍有 Kconfig 默认值、NV 中间文件缺失、coap_net.c 三处跨初始化跳转、18 次 new failed1.。CONFIG_LFS_PARTITION_ID 仍为 51（0x33）。Q-013 待实板对照。

## 烧录前复核与恢复

[产物清单](artifacts.sha256)相对 SDK 工作副本根。应用库 9,810 字节，ELF 17,438,236，MAP 7,968,745，BIN 1,348,672，签名 BIN 1,349,440。sdkv102 下 `output/ws63/fwpkg/ws63-liteos-app/` 与产品 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/` 同名包逐字节相同。

唯一候选 **ws63-liteos-app_load_only.fwpkg**，1,381,012 字节，SHA-256 `da5cbb73c05fb58eaf76289996cee86b31a5ac42f1a75d5e1b42ac7da033b4e5`，头 CRC16 0x9F94。核对 sdkv102 的 tools/pkg/chip_packet/ws63/packet.py 第 278–282 行、包头、长度、填充、参数和两段载荷。与全包首尾项一致，未独立验签。

| 镜像 | File Index | File Size | Burn Addr | Burn Size | Type |
| --- | --- | --- | --- | --- | --- |
| root_loaderboot_sign.bin | 0x74 | 0x7AC0 | 0x0 | 0x200000 | 0 |
| ws63-liteos-app-sign.bin | 0x7B44 | 0x149740 | 0x230000 | 0x149740 | 1 |

- Type 0 加载 Loader。Type 1 应用有效载荷止于 0x379740。按 [normal 擦除依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)以 4 KiB 向上取整，估算映射 **[0x230000, 0x37A000)**，物理 **[0x030000, 0x17A000)**。比 014 多一扇区，位于应用分区 0x20 的 [0x030000, 0x270000) 内。板上分区和实际擦写范围未回读。
- 两项包无根参数、分区表、SSB、主备 flashboot、NV 或 eFuse 镜像。依赖 [009](../009_scheduler_fix_flash/EXPERIMENT.md) 的启动链。全包 1,508,200 字节、头 CRC16 0x80E9，前六项与 007、011、014 相同，涉及启动区、首扇区及运行 NV [0x5FC000, 0x600000)，排除在候选外。应用无 NV 或 eFuse 调用。系统仍链接 uapi_nv_init、uapi_efuse_init，运行期 NV 行为未验证。
- 15:57:09 Windows PowerShell 只读执行 windows-command.txt 中的 Get-Item、Get-FileHash、Get-CimInstance、Get-Process。020 副本、归档及三份恢复包大小和哈希均与 WSL 一致。USB-SERIAL CH340K (COM6) 状态 OK，BurnTool 进程数 0。套件 5.0.39 EXE 哈希与 [002](../002_baseline_flash/FLASH_PREPARATION.md) 相同，配置 WS63（13）、921600。现场端口占用、工具界面及实际选包待复核。
- 首选恢复为 020 私有目录 previous-014/ 下同产品路径的 014 两项包，1,378,836 字节，SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`。备用为 014 的 previous-011/ 下 [011](../011_ldr_build/artifacts.sha256) 和 011 的 previous-007/ 下 [007](../007_baseline_scheduler_fix/EXPERIMENT.md) 两项包，均已核对。恢复未实测，应用包无法恢复个性化 NV。失败即停、保存日志，重试与恢复另取授权。
- **D-021 单次授权已使用**，下载结果见[实验 021](../021_oled_flash/EXPERIMENT.md)。仅同一 HH-D01、COM6、921600、单次手动 normal、Auto burn 关闭、Auto disconnect 开启。禁止全片擦除、额外 NV 写入和 eFuse 操作。实板结果见[实验 022](../022_oled_serial/EXPERIMENT.md)。

## 现场准备补记（2026-12-30）

用户提供 OLED VER.A 正反面照片。已按[背面朝向与丝印](../../HARDWARE_BUDGET.md#oled-独立显示)核对 J7 的 SDA、SCL 和 J1 的 3V3、GND。首批照片中未接杜邦线。照片另存于本地原件和备份的 wiring/，board.sha256 单独校验两张照片，独立于构建清单。

随后用户提供接线全景及两端近照并现场确认接线无误。主控部分针根受遮挡，电气参数未测。16:23:32 再次只读检查，Windows 未枚举到 COM6 或 CH340，BurnTool 进程数 0。020 副本与归档各 9/9、previous-014 的 9/9 产物通过校验，verify-package.py 结果与原件一致，Windows 五份包哈希匹配。三张接线照和本次 Windows 输出另存于两份 wiring/，connection.sha256 各通过 4/4。该次检查时尚未下载。

## 现场验收计划

1. 接入 USB 后复核端口，授权后复查工具和镜像，保留实际配置、开始与结束界面及原始工具日志，核对单次尝试和成功回显。
2. 成功并释放端口后，COM6、115200、8N1、无流控、DTR/RTS 关，只读保存原始串口、接收块时间戳、偏移和长度。两次短按 RST 分轮，每轮从启动边界起观察至少 6 个连续帧，逐项对照 [019 的 Q-013](../019_button_confirm/EXPERIMENT.md) 和意外重启。每轮要求一次 `SF-020-01 OLED started`，frame 从 1 递增，A-left、B-right 交替，记录实际间隔和任何错误。
3. 同步保留可与串口帧号对应的实物视频或分时照片。奇数帧为 A 和左侧方块，偶数帧为 B 和右侧方块，四边有单像素边框。检查方向、缺边、残影与错页。串口成功仅表示软件写入返回成功。黑屏、偏移、复用变化或报错时保留原始证据，核查供电、引脚、地址和上拉。

## 本地证据

原件位于 `.local/experiments/020_oled_build/`。inputs-outputs.txt 记录 53 项绝对路径、大小及 SHA-256。除 previous-014/ 外另存于 `.local/backups/20261230-oled/020_oled_build/`，原件和备份的 checksums.sha256 均通过 60/60。公开记录使用相对路径与脱敏摘要，原始资料、照片、日志和二进制仅本地保存。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| oled.c | 5449 | `bcff2175c909aeef5678e0ade3d1f6a04ee99fceb723dec83270ffa11c285c39` |
| BUILD.gn | 469 | `35d887b085af7b0c19a22866303b11c0c79d4380ba8fad794c457f42b3cb14de` |
| run.py | 5972 | `02add8999353ff54fc360269420f403b8588d756e6cc5e179c5a0f6cad296481` |
| exit-codes.txt | 232 | `4c49efff899276c5e62e7a7d91b903d99bbe407631641db1de66bebf097f069f` |
| build.log | 77162 | `5495a618e6235af1964f3ddf76074f16e0ca26e005ab980f1ad4f148dc650f9a` |
| product-build.log | 159460 | `26097ab3b3556c7a00d2a4db759b3a77053169095a078b46b47a956319526e2a` |
| sdk-build.log | 152456 | `be8f687c68e2080faa4562236263b76a46d38b8f8e4dd2449198ed645dcfc33f` |
| sdk-config.diff | 1822 | `a28ef32ee80af51f95bd1b55ff4306ada1c32fff1ef2f17c0cce37aa02a1d8f1` |
| verification.txt | 2985 | `af41148a283f8616321e5dcc63c896e581eb07c63fed625319cd02df73fbb601` |
| package-check.txt | 3980 | `6c7debc24bdb51de3361bd0e60335331f9bab266b27716c2f5f6b5a1b5584604` |
| check-oled.py | 6545 | `342d09d1f9aaf4da5174a19548fbed71d9a23d3570eed8666ed2812e36c147cd` |
| check-oled.txt | 249 | `d384e20a0006d306200bf8e43c3f2ea737408d081235a54bac47f110528d57c8` |
| entry-objdump.txt | 28119 | `560cd04b8f13c7dcf77c9e5fa9f88e4486492c439af6277096df4c8710c3108f` |
| windows-check.txt | 559 | `c922498d112d5022606935bef596541a37584efe3d3071cad35abbcc3da9c14a` |
| inputs-outputs.txt | 9668 | `c8139f8fe11c0b250f9f80fb50cf741ac07667a073ac3641ad5c047ae5649c90` |
| artifacts.sha256 | 1398 | `b44f37152942d092b4ddcb215ab4929e978d5298932a80d48b23ad4fe5edf2fc` |
| checksums.sha256 | 6689 | `e01c59df1b7a0d836175045cc67ad31f4900afa250affd88002dccc6a1944ba5` |
