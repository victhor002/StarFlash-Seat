# D5.1–D5.4 · 双板适配、恢复与载荷协议

2026-12-31。按 [D-048](DECISIONS_AND_OPEN_QUESTIONS.md#双板答辩决策) 优先推进课设。路线 A 已完成独立构建、核包及[首次写入核验](#首次写入核验)，首次下载成功，078 启动失败，082 修正版通过 [086 两轮 RST](experiments/086_bearpi_fix_serial/EXPERIMENT.md)。[100](experiments/100_sle_server_first/EXPERIMENT.md) 和 [101](experiments/101_sle_frames/EXPERIMENT.md) 已完成跨板固定帧，小熊派已完成 [GP10 空脚测试](experiments/120_bearpi_fsr_open/EXPERIMENT.md)，[实片三轮按放](experiments/127_bearpi_fsr_stable/EXPERIMENT.md)与[共存版构建](experiments/129_bearpi_fsr_sle_build/EXPERIMENT.md)通过。阶段入口见[实施计划](COURSE_IMPLEMENTATION_PLAN.md#d5-双板实施顺序)。

## 单板恢复

基线 `6fb1ee3` 仅在 `0658434` 上更新文档。D5 保留业务代码、测试、实验 001–075 和 D4 接线记录。实物在 D5.3 已断电拆离底板和外设。核查日两份 069 私有归档各自 `sha256sum -c checksums.sha256` 通过 109/109，清单 SHA-256 均为 `b9a6cc4ca42e7ade86e082ce02fb247bd134bdfc950f66b62540c8dadf9a761a`。从业务树 `.local/experiments/069_seat_slot_rebuild/` 和主树 `.local/backups/20261231-seat-led/069_seat_slot_rebuild/` 取用，包为同一文件系统不同 inode。已有独立副本，仍共用存储介质。

- 当前副本逐项重算 `inputs-outputs.txt` 的大小与 SHA-256，96/96 相符。D5 的 `src/platform/ws63v102/starflash_seat/` 加 `src/common/` 与归档 `source/`、SDK 应用一致。`applications/sample/wifi-iot/app/BUILD.gn`、`sdkv102/build/config/target_config/ws63/config.py` 和 `sdkv102/libs_url/ws63/cmake/ohos.cmake` 均选 `starflash_seat`，产品 args.gn 选 `real_slot`。原始对照树的两份库清单与项目副本有差异，不用原树覆盖。
- [069 产物](experiments/069_seat_slot_rebuild/artifacts.sha256) 9/9 重算一致，含静态库、ELF、MAP、BIN、签名 BIN 及两处全包和两项包。产品相对路径 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，归档内加 `artifacts/`。1393556 B，SHA-256 `58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c`。据同哈希包的 [069](experiments/069_seat_slot_rebuild/EXPERIMENT.md) 与私有 package-check.txt，Loader 长 0x7AC0、type 0，应用长 0x14C840、type 1，映射 0x230000，按 4 KiB 向上覆盖到 0x37D000（不含）。无独立 NV、根参数、SSB 或 Flashboot 写入项。
- 后续恢复工程时先另存当时工作、隔离输出，再对照归档 source、config、product-args.gn、ohos_config.json、link.txt、compile_commands.json 逐项恢复选版。构建另授权，按 [069 命令](experiments/069_seat_slot_rebuild/EXPERIMENT.md)和[基线计划](BASELINE_BUILD_PLAN.md)核对。演示回退优先使用已验包。备份不含整板 Flash 回读，无法修复被覆盖的启动区或个体校准。

**恢复实板的顺序**

1. 仅针对 HH-D01。断电隔离 SSL、FSR，按 [070](experiments/070_seat_slot_preflight/EXPERIMENT.md) 核板型、容量依据、端口、包头、镜像与擦除边界。确认当前启动区、NV 可沿用。产品包在 Windows 与 WSL 各核长度和哈希，关闭串口监听。排除 068 失败产物和 055 五线版。
2. 对照[下载准备](experiments/002_baseline_flash/FLASH_PREPARATION.md)和 [071](experiments/071_seat_slot_flash/EXPERIMENT.md)。BurnTool 5.0.39、WS63、COM6 和下载速率 921600 为历史参考，重新枚举。用户执行 normal 单次两项包，关闭 Auto burn。失败即停，禁止全片擦除、额外 NV 和 eFuse 操作。
3. 成功且端口释放后直接按 [072](experiments/072_seat_slot_serial/EXPERIMENT.md) 验 115200 8N1、`SF-D4-SLOT-01 FSR`、六任务、P02 输入上拉及 P10/P11 下拉。断电恢复左 HH-D01、中 OLED、右 SSL、唯一 FSR 接 P02/GND。复验 [073](experiments/073_seat_slot_lights/EXPERIMENT.md) 至 [075](experiments/075_seat_slot_offline/EXPERIMENT.md)。本次仅核查恢复材料。

## 硬件对照

HH 依据本地 HH-D01 规格说明书 V03 第 5–9 页、原理图第 1–2 页及 069–075。小熊派依据[产品页、Pinout、PDF 第 1 页](../references/INDEX.md#bearpi-pico-h3863-官方资料)及 076。实物照片仅用于丝印、方向和接口识别。芯片参考 WS63V100 Combo 硬件用户指南 01 表 1-5、1-11、2-6、3-5 及第 3.3.6 节。

| 项目 | HH-D01 管理端 | BearPi-Pico H3863 检测端 |
| --- | --- | --- |
| 主控与修订 | 规格 HH-SPARK_WS63E，图 U3 HH-SPARK-WS63。V03 为文档版次，主控 PCB 修订待核，底板 EXB_3863_V0 | 照片 No. RevA01、2024/05/04，参考图 U2 WS63EV100。图纸与修订绑定及芯片实际步进待查 |
| 存储 | 标称 SRAM 606 KB、ROM 300 KB、Flash 4 MB，ID 和实容未读回 | 官网同标称值。076 未显示 JEDEC ID、容量、ROM 版本或应用可用 RAM |
| 时钟、电源、IO | 规格支持 24/40 MHz，装机值待核。Type-C 5 V 转 3.3 V，按 3.3 V 域复核 | 参考 X1 40 MHz，照片可辨 40.000。J2 5 V、U1 TPS562200 转 3.3 V，官网 IO 3.3 V。实压未测 |
| 板载灯、键、占用 | LED1、RST、USER S2 P13。OLED P15/16，SSL 红 11 黄 07 绿 08，P10 下拉静默，P02 单板 FSR | 红电源灯 D2、蓝 D4 经 R8 接 GP02、RST S1。业务键使用 HH 的 USER |
| 串口和下载 | CH340K COM6、USB UART0，UART1 复用 P15/16。071 用户下载、072 启动 | CH340E 参考图，Windows 显示 CH340 COM7。USB 调试下载 UART0 P17/18，排针 TXD/RXD 为 UART1 P15/16。076 仅收日志 |
| 启动与调试 | P03 决定启动、P04 影响 JTAG、P06 选时钟，调试占用 P13/14 时与 USER 冲突 | 同族启动限制见下。官网支持 SWD，Pinout P13/14 TMS/SWD、TCK/SWC，PWR 为复位。未实测调试 |
| 射频 | 规格板载天线，外接可选，实际射频参数待核 | PCB 天线、IPX 座，官网外接需调整选路电阻。保留原装选路，天线远离导线和金属 |
| ADC | P07–12 对应 ADC0–5，013 仅有 DCL ADC3 相对响应。整插占用多路 | 同族六路候选，需复核 RevA01 和各脚负载。电压、位数和单位见下 |

## 开发环境与恢复

**建议保留路线 A**。当前 WSL 产品构建为 HiHope `nearlink_dk_3863`、`liteos_m`、`ws63-liteos-app`，069 使用 ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010。sdkv102 生成 CMakeCache.txt 为 ws63/evb、1.10.102。产品 GN 与两份 SDK 库清单用于 HH 构建。原树仅对照。在副本 device/board、vendor/hihope 和 WS63 target 配置中未找到 RevA01 专项定义。

2026-12-31 只读获取[小熊派官方仓库](https://gitee.com/bearpi/bearpi-pico_h3863) `master` 的选定文本，按相同相对路径与 sdkv102 比较。未固定远端提交，未部署完整小熊派 SDK。官方 T/target_config.py、T/config.py、T/menuconfig/acore/ws63_liteos_app.config 的 SHA-256 前 16 位依次为 `7938ef90ab5155f1`、`b42420da264597b5`、`9c0a33285b5f8e5b`。下列 SHA-256 用于复核可变分支。`T` 指 `build/config/target_config/ws63/`。

| 比对项 | 证据及限制 |
| --- | --- |
| 构建工具链 | 两份 T/target_config.py 的应用模板均为 `riscv32_musl_105_fp`、evb、1.10.102，ROM 符号指向 acore.sym。078、082 已使用现有编译器。两份模板全文及 T/config.py 不同，小熊派应用库列表与 OHOS 产品适配层有差异。ABI、启动对象、链接脚本、库及实际命令见 082 |
| SDK 源码 | `application/ws63/ws63_liteos_application/` 的 main.c、clock_init.c，pinctrl_porting_ws63.c、uart_porting.c、SFC 驱动及 rom_data.lds 逐字节相同。main 初始化 pin、GPIO、调试 UART 和 NV。soc_porting.c 取 REFCLK 状态，clock_init.c 分 24/40 MHz。不能由文件相同推出实物 ROM、补丁库、RF 校准匹配 |
| 应用与协议 | `sle_common.h` 的 SLE_VERSION=0x10，sle_ssap_client.h、sle_ssap_server.h、sle_ssap_stru.h、sle_device_discovery.h 逐字节相同。sle_connection_manager.h 分行文本相同。可共用纯 C 编解码、数字判定与回放向量。各板保留启动、引脚、串口、SDK 绑定、角色和存储配置 |
| 角色固件 | 官方 `ws63_liteos_app.config` 启用 BLINKY、PIN=2、500 ms。078、082 关闭示例，DEBUG/AT UART0 115200、LOG UART1 921600。小熊派 082 独立启动通过，通信角色分别见 [094](experiments/094_sle_server_boot/EXPERIMENT.md)、[096](experiments/096_sle_client_boot/EXPERIMENT.md) |

- T/param_sector/param_sector.json 逐字节相同，SHA-256 `aab25a26f0a01759b5a933ad3b42ffefc41b964d526778593c7cb2dd30b58b03`。T/sign_config/params_and_bin_sign.py 默认分支引用该表。相对 Flash 偏移为根参数 0、SSB 0x2000、客户区 0x8000、NV 备份 0xC000、备份/主 Flashboot 0x10000/0x20000、应用 [0x30000,0x270000) 大小 0x240000、FOTA 0x270000、NV [0x3FC000,0x400000)。映射基址 0x200000。`tools/pkg/chip_packet/ws63/packet.py` 同哈希 `61708ae7d5715780cfba0de29ec2dc1384ca63e339069562bd3da32d7aef6e18`，第 278–282 行仅组 Loader 与应用。另一个 packet_allinone.py 输出名含 `_only`，须以实际打包调用及解包清单判定。
- `drivers/chips/ws63/porting/sfc/flash_config/flash_config_info.c` 同哈希 `81bdcc5a14e5579c8d1e49be7789b9376adfa7ad42171bb37e6a8111829a545a`。第 102 行起匹配表仅列 GD25Q32（0x1640C8、4 MB），未知配置给 512 KB 缺省值（只代表驱动配置）。`driver/sfc.c:85–93,156` 有未知器件分支。076 启动初期 0x80001341 后续成功与 HH 010 现象相近，不能据此判定芯片型号、容量或启动 ROM 使用了这份表。
- NV 的 `middleware/chips/ws63/nv/nv_config/cfg/acore/app.json` 相同，T/nv_bin_cfg/mk_nv_bin_cfg.json 分行一致。厂商默认配置不能恢复单板个体 NV。实际 Loader、签名镜像、在板分区、ROM/补丁、校准区与天线开关仍须对照匹配版资料。069 link.txt 选入 `libbt_host.a`、`libbgtp.a`、`libbgtp_rom_data.a` 和 `libsle_lite.a` 等，MAP 有 `enable_sle`、`ssapc_read_req`、`ssapc_write_req`、`ssaps_notify_indicate`、`ssaps_send_response` 地址。BT 样例关闭，跨板 SLE 待验，见[样例与开关](SLE_DUAL_BOARD_TEST_PLAN.md#2-官方样例和构建目标)。

## D5.3 双端构建核验

[087 主机](experiments/087_sle_host/EXPERIMENT.md)、[088 原生 Server](experiments/088_sle_server/EXPERIMENT.md)、[089 产品 Client](experiments/089_sle_client/EXPERIMENT.md) 已通过。实板 [091](experiments/091_sle_server_boot/EXPERIMENT.md) 确认 088 的属性操作位 0x10D 被拒绝，check_property_info 上限为 0x100。数据值说明描述符写位与 CCCD 权限分开，[092](experiments/092_sle_server_ops/EXPERIMENT.md) 改为 0x0D。两端编译和链接接口相容，双串口已核对写入、读回和主动通知。新隔离副本分别沿用 082 和 069 的平台配置。Server 去掉启动探针及其 NOLOAD 片段，连接代次仅在本次开机内有效。Client 保留产品层动态串口绑定，Server 固定 DEBUG UART0，两端按 115200 8N1 采集。

- 复核两端 UUID 样例、SLE Kconfig / CMake、GN、config.py、target_config.py、ohos.cmake、mconfig.h、链接命令、ELF 与 MAP。均保留 CONFIG_SAMPLE_ENABLE、AT GLE、BGLE_TASK_EXIST 和 BTH_TASK_EXIST，CONFIG_ENABLE_BT_SAMPLE、UUID 示例及 BLINKY 关闭。默认路径 protocol/bt/host/gle/ws63-liteos-app/libbth_gle.a 的 SHA-256 为 `fd588d8a7a5a5890e4e046445609ebd151275f3e3cc64923e20024f23507af47`。没有显式的 CONFIG_SLE_BLE_SUPPORT 或 CONFIG_SUPPORT_SLE_BLE_CENTRAL_DEFAULT 选版，两份实际 mconfig.h 未见连接数宏。默认 4、可选 8 且与 BLE 共享属于资料口径，本次应用只接一条链路，未测上限。
- 088 可定位 enable_sle、ssaps_register_server、三项同步 add、ssaps_set_info、ssaps_start_service、sle_start_announce、ssaps_send_response 和 ssaps_notify_indicate。089 可定位 enable_sle、sle_start_seek、sle_stop_seek、连接、配对、ssapc_register_client、ssapc_exchange_info_req、ssapc_find_structure、ssapc_write_req、ssapc_read_req。两端均有 sle_disconnect_remote_device。预编译库保留 AT 内部 sample 符号，入口按 app_run 槽和目标对象核查。
- 082 ELF 的 btsrv_handle_sle_ssap_client_msg 在回调跳转前把首参置 0，ssapc_register_client 独立分配 ID。089 请求使用返回 ID，回调兼容 0 并记录实际 ID。ssaps_read_req_handle / ssaps_write_req_handle 对权限位 0x10 分支，普通权限路径处理值并通知应用，授权路径置 need_rsp 与 need_authorize。088 选普通读写，按 need_rsp 决定是否发送一次响应。[097](experiments/097_sle_client_first/EXPERIMENT.md) 实测连接后配对成功，匹配属性带 CCCD，配置和值确认 type 分别为 2 和 0。Server 实测 rsp=0、auth=0。Client 读响应句柄为 0，首版未接收其字节。
- 头文件标注 SLE service 线程。客户端分发和服务端写回调返回后可见释放路径。回调只保留值副本，任务以 10 ms 请求间隔轮询 24 槽环形缓冲，满时记录丢弃。使用静态回调表和收发存储。实际调度、在途数据复制时刻和重连后同 ID 的迟到事件仍需观察。

### 双板实测与重连边界

- [098](experiments/098_sle_client_read/EXPERIMENT.md) 起，读响应仅在当前连接、唯一在途读、尚未完成时兼容句柄 0，仍校验长度、序号及全帧。写确认和通知必须匹配发现句柄。两端重复使用 conn=0，应用每次断开清除在途数据，按连接代次和启动标识统计。[100](experiments/100_sle_server_first/EXPERIMENT.md) 双端 33 组通过，[101](experiments/101_sle_frames/EXPERIMENT.md) 独立观察 64 组。实测连接初始 pair=1，配对完成后查询 3。重复连接可能省略 auth_complete_cb。直接 PAIRED 分支仅有主机模拟覆盖，板上持久化方式未定。
- [102](experiments/102_sle_server_rst/EXPERIMENT.md) 小熊派 RST 后，HH 连续 10 次配对拒绝。[103](experiments/103_sle_client_rst/EXPERIMENT.md) HH 人工 RST 后恢复。[104](experiments/104_sle_client_recover/EXPERIMENT.md) 收到明确拒绝且已断连后注销 Client、停启 SLE，每次故障最多一次，保留未完成序号。成功完整收发才重置失败预算。[107](experiments/107_sle_server_rst_retest/EXPERIMENT.md) 自动恢复配对后，Server 收到 MTU 请求，Client 等待回调超时。
- 104 ELF 显示 gle_cleanup 清理传输回调，btsrv_sle_ssapc_init 有一次性标志，公开 ssapc_register_callbacks 只更新应用表。Client 04 在重新启用成功后调用当前 libbth_gle.a 导出的 ssapc_register_interbal_cbks，沿用库中七个处理函数。该符号拼写按实物库，公开头未声明，按当前 ELF 无入参调用并忽略返回寄存器。可用性依靠 MTU、发现与真实收发回调验证。替换库需复核 ABI。配对仍由 SDK 执行，应用未调用清配对接口。
- [108](experiments/108_sle_client_callbacks/EXPERIMENT.md) 生成内存报告失败，[109](experiments/109_sle_client_rebuild/EXPERIMENT.md) 同一应用源码在干净副本构建成功。[112](experiments/112_sle_client_first/EXPERIMENT.md) Client 先运行通过，[114](experiments/114_sle_client_recovery/EXPERIMENT.md) Server 持续运行时 HH 复位通过。[113](experiments/113_sle_server_recovery/EXPERIMENT.md)、[115](experiments/115_sle_server_repeat/EXPERIMENT.md) 两次小熊派复位后，HH 均自行完成重配对、MTU、发现、订阅和首组读写通知，断开回调至完成 3785、4125 ms。两次停启都看到 IRQ 46 重复创建提示。重试限额耗尽或启停失败时仍需人工介入。未测同一 Client 开机内长期反复停启。
- 固件对应源码分别以 092 和 109 的私有 source 快照为准。092 后公共 link.h 增加 DISABLED 事件及 pair_rejected 标志，link.c 增加置位和复位，Server 角色不使用该标志。最终主机回归覆盖当前两角色，D5.3 实板 COM7 按 092 包识别。工程采用 0x5301 / 0x5302 注册 Server / Client，业务服务 0xABCD 和属性 0x1122 的有效字节在 uuid[14]、uuid[15]，分别为 CD AB 和 22 11。

## 首次写入核验

**D5.2，2026-12-31**　[077](experiments/077_bearpi_build/EXPERIMENT.md) 发现 HiHope 配置残留 LittleFS，[078](experiments/078_bearpi_rebuild/EXPERIMENT.md) 在新副本按官方开关关闭后，完成路线 A 独立原生构建。[079](experiments/079_bearpi_preflight/EXPERIMENT.md) 已核对 `SF-D5-BEARPI-01` 两项包。[080](experiments/080_bearpi_flash/EXPERIMENT.md) 下载成功，[081](experiments/081_bearpi_serial/EXPERIMENT.md) 在 BearPiBoot 调用 system_boot_status_init 读 AON 寄存器时循环复位。停止使用 078。

[082](experiments/082_bearpi_boot_fix/EXPERIMENT.md) 移除该调用，以应用链接片段在 BSS 和系统栈之间保留 8 B SRAM，未动 SDK 核心。计数和反码配对有效时递增，记录失效或达到上限后从 1 起。[083](experiments/083_bearpi_flash_error17/EXPERIMENT.md)、[084](experiments/084_bearpi_flash_error4/EXPERIMENT.md) 分别报错 17、4，[085](experiments/085_bearpi_fix_flash/EXPERIMENT.md) 成功。[086](experiments/086_bearpi_fix_serial/EXPERIMENT.md) 复位两次，每轮唯一标识，seq 和 uptime_s 连续 1–84、1–66。两次 boot 均为 1，未观察到跨 RST 累计。两轮启动前 744 B 均与 076 一致，早期 Flash、IRQ 和任务参数告警仍在。

### 路线 A 的适用范围

- 069 的 `hb build` 经过产品 GN、hm_build.sh，使用三处选择器及 OHOS 中间库。直接在该副本执行 build.py 会沿用这些库。078 从开发副本只复制 sdkv102，排除 output 和 OHOS 库，在全新目录运行[应用准备脚本](../src/platform/ws63v102/starflash_bearpi/prepare.py)和原生构建。路径、命令、ELF 到包的比对见[078](experiments/078_bearpi_rebuild/EXPERIMENT.md)。本次未安装工具或切换路线。
- 选取[官方源码](https://gitee.com/bearpi/bearpi-pico_h3863) master 的 31 份文本与本地开发副本同路径文件比对，24 份逐字节相同，4 份仅分行相同（应用及 Loader 封装配置、mac_addr.c、nv_update.c）。余下三份为 T 下 config.py、target_config.py、应用 menuconfig。078 的应用、Flashboot、Loader 三个目标字典与官方一致。本地重复定义的两个 `target_ws63_app_rom_template` 与官方同名模板 AST 一致。应用开关还存在 PM、AT、调试、算法支持及样例差异，078 保留本地依赖并固定 UART0。未锁定远端提交。完整路径与指纹见 078 私有 official-check.txt。
- ROM 符号 `acore.sym`（SHA-256 `2396644dfe1b17372da381ca9319d012179838796bc98fe84cc69a2f20fd4a67`）与 `T/patch_config/ws63-liteos-app.cfg`（`a412b820329bcf5725cd0327c5cc6776956dcde2950d6ead53c4443399856d82`）相同。补丁配置 ROM 地址 0x109000，范围长 0x43000，跳转表运行地址 0x14C000。链接使用本地 libplat_patch.a，未比对官方二进制、在板 ROM 版次或补丁执行。路线 B 需要用户决定是否另取完整官方 SDK，仍需下面的板型与恢复证据。

### RevA01 的启动与存储证据

1. **Flash 型号**　[076](experiments/076_bearpi_factory_serial/EXPERIMENT.md) 第 2 行 0x80001341，第 14–17 行初始化成功、`No need to fix SR!`、版本 1.10.102。官方与本地 `bootloader/flashboot_ws63/startup/main.c:352` 均调用 `sfc_port_fix_sr`。`drivers/chips/ws63/porting/sfc/porting/sfc_protect.c:291` 只在 ID 0x1640C8 时进入 GD25Q32 分支，`sfc_protect_gd25q32.c:117` 在首轮状态寄存器检查通过时打印该句。078 Flashboot 与 Loader 反汇编均有该 ID 比较。080 用已知 Loader 同样记录该句，增强 GD25Q32、4 MiB 判断的依据。实际 JEDEC ID、容量、首阶段失败原因仍需厂商批次证明或设备识别。8 MiB 总线窗口、Loader 4 MiB 上限和官网标称值各有不同含义。
2. **启动链**　《WS63V100 Boot移植应用 开发指南》01 PDF 第 5、7、9–10 页说明 RomBoot 下载时加载 LoaderBoot 至 RAM，正常启动有主备 Flashboot。076 另见 SSB 输出。078 SSB 来自预置镜像。`flashboot_ws63/startup/main.c:453` 查升级与应用分区、验证并跳转；备份启动时有修复主区的分支。078 应用入口 0x230300，Loader 入口 0xA20380。主备 Flashboot 仅用于引导恢复。076 未证明应用名、可用下载模式、启动区版本组合或出厂分区内容。
3. **分区与镜像**　[078 实际解包](experiments/078_bearpi_rebuild/EXPERIMENT.md#产物与包边界)确认 SDK 默认 16 项表。两项包只有 RAM Loader 和映射 [0x230000,0x369000) 的应用扇区预估。全包还包含根参数、SSB、主备引导和运行 NV，排除。`SignSuite=4` 镜像头实测为摘要加零填充，Loader 的 ECDSA 校验失败。076 所示 `secure verify disable!`、`flash_encrypt disable.` 只作启动记录。需核对该批次实际允许的镜像类型和签发来源。
4. **NV 和射频**　`main.c:419` 启动 `uapi_nv_init`。`middleware/utils/nv/nv_storage_app/soc_nv_storage_handle.c:445` 及 078 反汇编证实调用 `kv_update_init`、`kv_update_backup_init` 和 `kv_restore_all_keys`。`nv_storage_lib/nv_update.c:1718,1841` 显示缺页可建页、无效备份页头可写回。应用未主动写 NV，未独立核实分区、页格式、恢复标记、升级状态及对原有校准数据的影响。默认 NV 与备份各 4 页，每页 4096 B。
5. **板级适配**　参考图 40 MHz、PCB/IPX 选路见[硬件对照](#硬件对照)。两份 clock_init.c 与 xo_trim_porting.c 一致。078 main 调用 `open_rf_power`、`init_dev_addr`、`cmu_xo_trim_init` 与温补初始化，读取个体配置。还会配置 P11/P12 上拉并启动平台任务。按《WS63V100 NV存储 用户指南》01 PDF 第 14–15、19–20 页，恢复以 region 为单位，涉及射频插损 0x2050、校准开关 0x2051、校准数据 0x205C、BSLE 最大功率档 0x20A0。《产线工装 用户指南》01 PDF 第 20、23 页涉及功率档与频偏/温度校准。默认 NV 无法复原单板特性。086 两轮均报告 rf cali OK 和 ret:0。射频性能及个体校准保留情况未实测。

### 课设优先与项目回退

- **D-048**　保留 076 出厂启动记录，恢复出厂应用改为可选。080 已替换原应用。[082 两项包](experiments/082_bearpi_boot_fix/EXPERIMENT.md#用户重试候选) 通过 086，作为此板应用回退基线。1310164 B，SHA-256 `fdd9770f4506c25aea4192185ecce08cb56dfb5bda5bb818a426db3dd86e3c47`。需要恢复时先复核 COM7 枚举、工具、哈希、normal 和两项参数，由用户决定并操作，失败即停。该包仅重装应用，恢复写入未演练。HH-D01 069 继续保障课设交付。
- **启动校验**　076 最后两条镜像头日志对应 `secure_verify_boot.c:464,530` 返回成功的分支，Flashboot 随后仍校验正文 SHA-256。078 的正文与镜像头匹配。080 证实该 Loader 可加载，081 证实当前引导链可进入原生应用任务。ROM 步进、完整在板分区、NV 和射频状态仍未核实。
- **可选原厂资料**　官网固件中心可见 H3863 通用 AT、SLE 串口和 SPI 透传等用途，网盘列有 BurnTool_H3863.zip（7036657）。未找到绑定本板的原厂应用包及哈希。[固件中心](https://www.bearpi.cn/core_board/bearpi/firmware/) · [网盘](https://www.bearpi.cn/core_board/bearpi/pico/h3863/filebrowser/) · [下载教程](https://www.bearpi.cn/core_board/bearpi/pico/h3863/software/下载烧录.html)
- **Export 仅作备查**　《WS63V100 BurnTool工具 使用指南》01 PDF 第 16–17 页说明 Export 需加载 Loader，关闭 Auto burn。078 的 `CONFIG_LOADERBOOT_SUPPORT_UPLOAD_DATA=1`。`bootloader/commonboot/src/boot_cmd_loop.c:129` 检查对齐及范围，`boot_transfer.c:327` 对相对偏移加 FLASH_START。`bootloader/provision_ws63/startup/main.c:101` 初始化 Flash 并调用 `sfc_port_fix_sr`。GD25Q32 检查异常时 `sfc_port_gd25q32_write_sr` 调用 `sfc_port_write_sr(false, …)`，走 WREN 非易失性状态寄存器写入路径。额外设备操作或回读由用户另行决定。

## 数字载荷与面包板

**方向统一**。看[小熊派背面排针照](../references/INDEX.md#开发板图片速查)，天线朝上、Type-C 朝下，右排顶端 GND 算第 1 位（Pinout 21），逐位含 GND、NC。翻到元件面仍保持天线朝上时改看左排。表内为 SDK 候选模式，参考图 U2 至 EXT GPIO 未画额外负载的脚仍需核实 RevA01。来源为官网 Pinout、图第 1 页、芯片指南表 1-5/1-11、sdkv102 的 `pinctrl_porting.h` 和 `pinctrl_porting_ws63.c:49–54`。

| 芯片 / 丝印 | U2 / 官网针号 / 背面右排 | pin mux、外部网络和启动风险 | 普通上拉与建议 |
| --- | --- | --- | --- |
| GPIO10 / GP10 | 14 / 34 / 第 14 | 模式 0，图示直出。非启动字，复用 PWM2、ANT0_SW、SPI0 CS、I2S、ADC3 | **118 选用**。背面右第 14 位，GP09 与 GP11 之间。两轮空脚回读一致 |
| GPIO07 / GP07 | 11 / 31 / 第 11 | 模式 0，图示直出，紧邻第 10 位 GND。非启动字，UART2_RX、SPI、I2S、ADC0 | **备用**。先排除 WVT UART2 与其他初始化，再核输入上拉回读 |
| GPIO08 / GP08 | 12 / 32 / 第 12 | 模式 0，图示直出。非启动字，UART2_TX、PWM、SPI、ADC1 | 次选。`uart_porting.c:156–157` 可重配 07/08，TX 主动输出风险更高 |
| GPIO12 / GP12 | 16 / 36 / 第 16 | 模式 0，图示直出。非启动字，ANT1_SW、I2S、ADC5 | 暂缓。先查天线开关及启动偏置 |
| GPIO02 / GP02 | 6 / 24 / 第 4 | 模式 0 可作 GPIO，板载 R8 与 D4 到地，官方点灯会输出 | 排除。弱上拉受负载影响，避免与输出冲突 |

启动前排除 GP01/03/04/06/09/11 的上拉，01/09/11 禁外加上拉，09 与 11 禁同时高。PWR_ON 上升前至少 1 ms 至后至少 10 ms 保持启动字稳定。保留 P13/14 调试、P15/16 UART1 和 USB UART0。数字采集只在已知固件接管后启用普通 `PIN_PULL_TYPE_UP`，不靠跨板供电。参考 3.3 V 域上拉 23.57–32.81 kΩ，VIL ≤0.8 V、VIH ≥2.0 V，轻压可能处在不确定区，数据来源和估算见 [D3.1](D3_FSR_HARDWARE.md)。

### GP10 复位、驱动与复用核对

- 再核 RevA01 排针照片、官方 Pinout 30–35、原理图 U2 第 14 脚至排针。GP10 未见接 LED 或外部天线切换器，GP02 有 R8/D4。图纸未标 RevA01，照片不能确认内层走线。GPIO10 属于 GPIO1 组 bit 2，SDK gpio_porting.h 按 8/8/3 分组，platform_core.h 给出 GPIO1 基址 0x44029000。海思 GPIO_SW_OEN 复位 0xFF，硬件位 1 表示输入。GPIO_10_SEL 复位为 0，PAD_GPIO_10_CTRL 复位 0x800，输入使能，无上下拉。V150 将硬件输入转换为 API 枚举 0。见[海思 GPIO](https://docs.hisilicon.com/projects/fbb_ws63/master/hardware-guide/datasheet/peripherals/GPIO.html)和[IO MUX](https://docs.hisilicon.com/projects/fbb_ws63/master/hardware-guide/datasheet/peripherals/io-mux.html)。
- 沿用 082/092 原生配置。Loader 和 Flashboot 使用下载串口。uart_porting.c 的 UART0 用 17/18、UART1 用 15/16、UART2 用 7/8，WVT 需 DEVICE_ONLY。应用 main.c 的 neg_vol_gpio_cfg 设 11、12，hw_init 已初始化 pin、GPIO 和 TCXO。V150 初始化清上下文并注册中断。检查 092/118 启动和目标代码，未见主动驱动 GP10 的启动设置。平台保留 AT 设方向、写值和切模式的命令，采集只读。下载、恢复和换版时断电隔离 FSR。复位默认值和应用读回不能覆盖 ROM 内部所有瞬态，未用示波器量测。
- pinctrl_porting_ws63.c 允许模式 0–5，实际应用使用 ROM pinctrl_porting.h。选模式 0，排除 PWM2、ANT0_SW、SPI0_CS0_N、I2S_SCLK 和 DIAG。sio_porting.c 可切模式 4，118 未选 SIO。ADC3 会关闭上下拉，应用未开通道。Wi-Fi hmac_ant_switch.c 受 _PRE_WLAN_FEATURE_ANT_SWITCH 控制，本次未选。底层存在 RF switch 接口，未见项目将 GP10 切到模式 2。SLE 共存实测见下文。

### 采集与接线

[采集源码](../src/platform/ws63v102/starflash_bearpi_fsr/) 仅在读回普通 GPIO 输入时设置输入和普通上拉。FsrRead 优先级 25，请求睡眠 10 ms，每次检查模式、方向和上拉，以 64 位 TCXO 毫秒标记读数。配置丢失发无效并停止。uapi_gpio_get_val 无独立错误码，未初始化也可返回低，统计只覆盖可观察错误。FsrCheck 优先级 24，独占判定对象，通过 8 槽复制队列接收，40 ms 超时复查。序号缺失打断窗口。独立诊断版每次启动约 120 s 暂停 1500 ms，约 125 s 注入一次 -1。S 行为序号、采集毫秒、raw、状态码（0 WAITING、1 READY、2 LOST），F 行记录配置、变化和诊断，H 行为累计统计。仅 READY 输出稳定载荷。两轮 [120](experiments/120_bearpi_fsr_open/EXPERIMENT.md) 读回 0/0/3，空脚全部为高，过期与模拟失败分别重建窗口。

**断电接线**。两板独立供电，拔掉小熊派 USB 后操作。天线留空，绝缘面支撑，优先两根母对母线分别套住本板 GND、GP10 和 FSR 的两根独立公针。尾部无极性，避免压接处受力。若用母对公线则按下表在面包板同一侧 A–E 区按印字接，两侧数字方向相反。接完保持断电待确认。

| 拟用网络 | 小熊派引线 | FSR 两个独立端子 |
| --- | --- | --- |
| 信号 | GP10 → A20 | E20 接一端 |
| 返回 | 本板 GND（Pinout 30，背面右第 10）→ A21 | E21 接另一端 |

假设常见五孔组，先核实 A20–E20、A21–E21 各自连通且两组隔离，确认尾端间距、接头和应力释放。无可靠配合时用合适转接线，不强塞薄膜尾端。空出两侧电源轨、V3.3、V5.0、VUSB，板间无需接信号或额外地线。禁止把同一片 FSR 并到两板。开路通常和空载同高，短路与重压同低，数字输入本身无法可靠诊断断线或短路。

**判定复用**。按 [seat_app.c](../src/platform/ws63v102/starflash_seat/seat_app.c) 的 `fsr_configured` 路径核对 mode、方向和 pull，验证输入高阻后配置、回读并周期复核。`uapi_gpio_get_val` 低为按下、高为释放。[sf_fsr_update](../src/common/sf_fsr_load.c) 低 400 ms、高 160 ms 确认，单样年龄或间隔超过 80 ms、非法电平、逆时或持续未定 1000 ms 失效。120 空脚连续段平均 19.9995 ms。按 [D3 回放](D3_FSR_PLAN.md)和实板分别验证。不能将远端报文周期当作采样周期。

### D5.4 手按与共存证据

- 唯一裸片用母母线接 GP10 和本板 GND。121 有全高和提前松手，122 长按 13.301 s 无误释放、末段松开至少 14.880 s 无误触发。123 的提示与低段错位，[124](experiments/124_bearpi_fsr_trigger/EXPERIMENT.md) 按实际电平触发，160、180、220、220 ms 均过滤，带载复位首样低，412 ms 后重新确认。第一次提示期间手势与接头的影响无法拆分。
- [125 断电拆离](experiments/125_bearpi_fsr_disconnect/EXPERIMENT.md) 1006 高，173 ms 判 EMPTY。开路与松手同高。[126 复接](experiments/126_bearpi_fsr_reconnect/EXPERIMENT.md) 捕获真实抖动，连续未定 1001 ms 后失效，下一样本重建 400 ms。[127](experiments/127_bearpi_fsr_stable/EXPERIMENT.md) 三轮均按下 400 ms、末次高后 160 ms，最后一轮含回跳从首次高计 260 ms。仅验证数字手按，未测力值和人体占座。
- [129](experiments/129_bearpi_fsr_sle_build/EXPERIMENT.md) 采用 SF_FSR_SLE=1，保留 109 客户端与固定帧，Server 唯一入口先启动采集任务，启动失败返回。无诊断注入。每十次记录 B 行，依次为尾序号、尾样本 ms、高电平位图（最低位最早）、十个相邻间隔（启动首项 0）。结合 F 行变化及 H 行累计确认错误、失效和恢复。断链及复位处不拼接批次。用板时分段，主机串口块可跨多个事件。
- [131](experiments/131_bearpi_fsr_sle_open/EXPERIMENT.md) 小熊派空脚 RST 后有十次配对拒绝，109 一次停启后仍达重试上限。[133](experiments/133_bearpi_fsr_sle_hh_reset/EXPERIMENT.md) HH RST 恢复后再测 [134](experiments/134_bearpi_fsr_sle_retry/EXPERIMENT.md)，一次拒绝，3926 ms 自恢复。131 空脚也能复现，暂无 GP10 方向或复用变化证据。[136](experiments/136_bearpi_fsr_sle_wired_reset/EXPERIMENT.md) 接片 RST 后 3736 ms 自恢复，[137](experiments/137_bearpi_fsr_sle_gen8/EXPERIMENT.md) 再从 gen=8 断开重现 131 的十次拒绝，[138](experiments/138_bearpi_fsr_sle_restore/EXPERIMENT.md) HH 复位后 30/30。两次均有停启成功和补注册请求，未进入后续发现。详见[双串口对照](SLE_DUAL_BOARD_TEST_PLAN.md#d54-共存复测条件)。

| 版本及统计窗口 | 总数 | 高 / 低 / 模拟失败 | 间隔最小 / 最大 / 平均 / 中位 ms | 超 80 ms |
| --- | ---: | --- | --- | ---: |
| 118 · 120–127 各次受控复位后完整 S 行 | 29263 | 24603 / 4659 / 1 | 13 / 1530 / 20.04957 / 20 | 1 次软件停采 |
| 129 · 131、133–138 完整 B 批次 | 23880 | 22923 / 957 / 0 | 10 / 68 / 20.20416 / 20 | 0 |

两组各 11 段，分别统计 29252 和 23869 个相邻间隔，排除跨复位和跨采集空白。可观察的真实读错均为 0。原始高低计数包含候选及未定失效时的采样。135 两段稳定有载共 17 组固定帧，另一次在按下待定时匹配，连续共存通过。

- 表内 129 统计截止 138。[139](experiments/139_sle_consecutive_resets/EXPERIMENT.md) 第二轮从 gen=4 断开即达重试上限，[140](experiments/140_sle_client_recovery/EXPERIMENT.md) 仅复位 HH 后 21/21。[141](experiments/141_sle_spaced_resets/EXPERIMENT.md) 每轮至少观察 55 次通知提交后再提示，四轮均恢复。139、140、141 的完整批次分别包含 3060、1530、15620 个样本，均高，未捕获新失效。自动恢复仍为部分通过。
- [142](experiments/142_bearpi_fsr_loss_replay/EXPERIMENT.md) 核对 135 首条 H 的 1528 次全高记录。复用 129 源码和实测尾段，合成前缀分别触发采样超间隔、空读过期和延迟消费，均与该条 lost=1 匹配。历史失效可定位到时序检查，具体触发分支缺少启动前段记录。

## ADC 独立验证

无独立电阻、万用表和调理模块，实物分压、标定、接 ADC 及量程验收待电测。先按 P07–P12 对应 ADC0–5 核通道，优先复核 P10/ADC3。09/11 受启动限制。官网写 13 bit，海思 LSADC 资料写 12 bit，先核版本、转换与数据格式，不用位数直接换算电压。

- 参考[输入限制](D3_FSR_HARDWARE.md#3-adc-边界)取 0.300 V 至 min(3.300 V, 实测 VDDIO)，两端留裕量。AIN 极限、源阻抗、建立时间及实际参考需再核。数字和 ADC 互斥，`drivers/drivers/hal/adc/v154/hal_adc_v154.c:219–231` 关闭上下拉并设输入，342–345 手动采样返回 0。内部上拉不用于模拟分压。
- 沿用[三电阻设计](D3_FSR_HARDWARE.md#4-分压方案与计算)作候选，3V3 → 4.7 kΩ → (FSR 并 47 kΩ) → Y → 10 kΩ → GND。限流、偏置和下拉分工，Y = V × 10k / (14.7k + F∥47k)。先核阻值公差、激励限制及输入负载。ADC 断开时先测电源、开路、空载、轻重按和模拟短路极值，再决定能否接入。接近端点只能报疑似故障，真实载荷可能重叠。
- 按 [V154 窗口](D3_FSR_PLAN.md) 自动扫描，记录通道、窗口号、单调起止时间、IRQ 增量、回调数量、溢出及逐窗有效性。HAL 已换算 voltage，常量 3600 不能当作输入上限。用已知电压和表计核实 mV/码值，停采或只剩旧 FIFO 时不续鲜。记录未滤波值，用中值、双阈值迟滞和持续时间回放标定，独立验证再启用协议扩展。

## 业务帧与恢复

以下为 D5.5 提案。D5.3 [固定帧](SLE_DUAL_BOARD_TEST_PLAN.md#5-测试数据格式)使用独立测试模式 v1。业务 v2 每个 SSAP 值承载一帧，小端无符号整数、逐字节编解码，禁止直接传 C 结构体。先查实际接收长度、版本、方向、节点与座位绑定，再查会话和负载。首版节点和座位各取 1，未知版本、类型、保留位或长度不符整帧丢弃并计数。

| 偏移 | 字段 | 字节 | 语义 |
| --- | --- | ---: | --- |
| 0 | magic | 2 | 固定线序 53 46 |
| 2、3 | protocol_version、message_type | 1+1 | 02，类型见下 |
| 4、5 | node_id、seat_id | 1+1 | 双向均指检测节点与逻辑座位 |
| 6 | session_id | 4 | 管理端每次同步分配新非零值 |
| 10 | sequence | 4 | 每会话、每方向独立递增，所有消息共享该方向序号 |
| 14 | uptime_ms | 4 | 发送端本次组帧时的本地单调毫秒低 32 位 |
| 18 | payload_len | 2 | 紧随其后的字节数，总长恰好 20 + payload_len |

| 类型 / 方向 | payload 按线序排列 | 总字节 |
| --- | --- | ---: |
| 01 HELLO，节点→管理 | boot_id u32（每次冷启动更新），能力位 u8（bit0 数字、bit1 码值、bit2 mV）。仅订阅后的握手使用 session_id=0 | 25 |
| 02 HEARTBEAT，节点→管理 | boot_id u32，reason u8。独立保活 | 25 |
| 03 SENSOR_UPDATE / 04 STATE_SNAPSHOT，节点→管理 | 关联查询序号 ref u32，sample_seq u32，sample_age_ms u16，load_state、sample_valid、reason、unit 各 u8。unit 非 0 时追加 pressure_raw u16 | 34 / 36 |
| 05 COMMAND，管理→节点 | op u8，目标 boot_id u32。01 建会话取快照，02 查询新样本并更新 ref，03 当前会话重取快照 | 25 |
| 06 ACK，节点→管理 | 被确认 COMMAND 的 sequence u32，结果 u8（0 成功，其余按 reason）。只确认命令 | 25 |

- load_state 0 未知、1 空载、2 有载、3 待定。sample_valid 仅取 0/1，只有 1 且稳定分类才可更新业务载荷。待定用 3/0，停止或故障用 0/0。reason 0 正常、1 窗口中、2 过期、3 采集故障、4 队列丢失、5 协议错误。unit 0 无原始值、1 ADC 码、2 mV，数字固定为 0。年龄为发送端组帧到实际采样的回溯时长，溢出饱和 65535 并标失效。快照含该节点当前完整采样状态，管理端保管预约和六态。新字段须升版或先协商能力。
- UUID Client 请求 MTU 300，speed 样例用 1500。141 四轮两端 mtu_cb 均报告 300，不同操作的 SSAP 开销与有效载荷仍待测。记录两端交换回调和属性容量，在固定帧通过后分别用带长度及尾标记的 9、20、25、34、36 B 和协商上限附近向量验证写、读响应和通知，逐字节对照成功边界、越界错误和截断。按实际方向要求写命令 25 B、读握手 25 B、通知数字 34 B 或模拟扩展 36 B。容量不足停止业务同步，另评估紧凑编码或分片。不得套 BLE 开销公式。

### 上线、去重与异常

1. 连接代次绑定回调、地址和订阅。管理端先 OFFLINE，节点 HELLO 后管理端分配新 session_id（建议使用经核实的随机源，拒绝复用近期值），COMMAND 01 带本次 boot_id，节点仅在等候同步时接受，ACK 后重建本地窗口并发快照。快照到达前暂停周期查询，建议初始等待 800 ms，超时重取并保留 OFFLINE。未收到 HELLO 时可读握手属性。首次有效快照后才收增量，同一采样最多贡献一次，至少两次序号不同且同类的新鲜采样才恢复。无有效快照则保持离线并重取。旧会话、旧连接代次及重启前的在途数据一律拒绝。
2. 同会话同方向差值 `d=(new-old) mod 2^32`。首次单独初始化，0 重复，`0 < d < 2^31` 前进（含回绕），其余拒绝。传输缺口锁存失效并打断连续性，主动重取快照。sample_seq 只随新采样前进，周期上报可跳号，重发或换包序不得续鲜。COMMAND 单个在途，重复命令只重发关联 ACK，不重复生效。超时发新查询，旧 ref 超时作废。boot_id 改变、复位导致时基不连续或断链，清理在途包、句柄、订阅和窗口，重建连接与会话。
3. **跨时钟判龄**。节点收到新查询后只给其后实际取得的样本附该 ref，禁止缓存值换 ref。管理端保留近期 ref 的本地发起时刻 T0，节点在更新 ref 前可继续沿用仍有效的上一查询。保守实现可只让每个 ref 的第一份新鲜稳定样本参与恢复计数，以 T0 作为采样时刻下界。要支持同 ref 的多次变化，ACK 的 uptime 作为节点基点 U0，节点只在 ACK 组帧后为此 ref 采样。以同一节点的 `Δ=(uptime_ms−U0) mod 2^32` 减 sample_age_ms 得采样相对时间，要求 Δ 在短查询窗口内且不小于年龄。用 T0 加该相对时间并扣除经验证的时钟误差余量作保守 measured_ms，下限取 T0。误差界未核实先用 T0，同 ref 后续变化触发待定及新查询。丢 ACK 或无法证明因果与年龄时拒收并补同步。
4. 入队和消费均核验 `measured_ms ≤ captured_ms ≤ now`、采样严格推进、`now−measured_ms < 1000`，计入发送、传输和本机排队。超时即使有心跳也离线。拟定采样约 20 ms，变化即报、稳定每 200 ms 报新样，查询每 250 ms 一次，心跳 500 ms、连续 3 个周期缺失按 1500 ms 离线，重扫退避 0.5、1、2、4 s 封顶。连接就绪即启动首个心跳截止计时，之后只由合法新心跳刷新。调参依据为 075 的过期边界、两端采样间隔、查询往返、最大排队延迟和丢包试验，正式值待测。
5. 断链、采集 LOST、心跳超时或缓冲溢出立即锁存失效，阻断后续旧数据。通信任务唤醒管理任务，管理任务在消费、按键和截止结算前先处理损失标志并丢弃旧代次。即使队列满也能通过独立标志及有界轮询触发 `SF_EVENT_DATA_LOST`，记录计数、重试和快照恢复。超时检查独立于收包。等待新窗口期间不得沿用上个稳定值结算。恢复后按原截止时间、签到、暂离及载荷规则重新判定，禁止失联释放或自动切本地。

### 六态接口与回归

- 节点移植 [sf_fsr_load](../src/common/sf_fsr_load.h) 和 `seat_fsr_step` 的判定语义。HH 远端构建保留 REAL 业务规则，排除 `fsr_task`、模拟任务及本地 FSR pin 初始化。新增通信任务与独立来源，在 [seat_flow.c](../src/platform/ws63v102/starflash_seat/seat_flow.c) 扩展 `valid_source`、`seat_post` 漏投和 `seat_consume` 时序检查。协议序号、生产者 source_id、管理端 event.sequence 分离。SLE 回调只复制到有界缓冲并安全唤醒任务。ISR 和软件定时器回调禁止读写 OSAL 队列。
- 由任务将 READY、WAITING、LOST 分别映射到 `SeatEvent` 的 `SF_EVENT_SAMPLE`、`SF_EVENT_LOAD_PENDING`、`SF_EVENT_DATA_LOST`。仅 `Seat_Manager_Task` 调用业务路径写状态。沿用 [sf_seat_apply](../src/common/sf_seat_state.c) 与 `SeatSnapshot`。离线时当前 load 置 UNKNOWN，保留 last_online_state、last_update_time、timer、checked_in、departed，最后有效载荷另存为带时间的诊断记录。USER、OLED、SSL 复用 [7.3 规则](COURSE_PROJECT_SPEC.md#73-d1-课程演示规则)和 7.4 映射，预约 30 s、暂离 20 s，异常需稳定空载后确认。特别回放失联与到期同刻、重连仍有载、暂离期间失联、队列饱和、旧会话重放和心跳正常但停采。
- D5.1 主机复核使用 GCC `-std=c11 -O2 -Wall -Wextra -Werror`，含 src/common、starflash_seat 头文件，逐套链接 sf_seat_state.c、sf_fsr_load.c、seat_flow.c。test_seat_real 和 test_seat_display 定义 SF_SEAT_REAL，显示另链 seat_display.c。tests 下 test_fsr_load、test_seat_display、test_seat_flow、test_seat_real、test_seat_state 均通过。040 回放 97 条、23 个完整区间，过滤 4 段短低和 3 段短高。仅覆盖现有逻辑，D5 协议及实板集成仍待实现。
- 协议可行性只做内存运算。Python struct 小端格式 `<2sBBBBIIIH` 为 20 B，`<IB` 与 `<BI` 为 5 B，`<IIHBBBB` 为 14 B，再加 H 为 16 B。六类消息各一例组包解包、4 个 v1 测试向量及重复、逆序、回绕、半区边界、正常递增 5 例通过。未调用协议栈。
