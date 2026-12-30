# WS63V102 SDK 技术审计报告

## 2026-12-29 复核补充

以下第 1–13 节为 2026-12-27 的审计快照。当前有一块主控，课程路径与实验进度见[路线图](ROADMAP.md)。下列复核更新早期判断。

- **构建**。实验 001 原生构建沿用既有产品库，含旧 OLED 演示和使用过 `sdk/`、`sdkv100/` 的 I²C 适配层。实验 005 在独立副本以 `hb build` 重新生成产品库，核对的输入中未见旧 SDK 路径，唯一 `app_run` 注册来自项目应用。[来源与 MAP 复核](BASELINE_BUILD_RESULT.md)
- **ADC**：生成的 `mconfig.h` 第 28–30 行启用 `CONFIG_ADC_USING_V154` 和自动扫描。`drivers/drivers/driver/adc/adc.c` 第 298–303 行的手动采样转调 HAL，`drivers/drivers/hal/adc/v154/hal_adc_v154.c` 第 342 行附近的手动实现固定返回 0。不能凭 API 声明选用该路径。
- **采样时序与单位**：同一 HAL 第 240–283、298–317、325–340 行显示中断收集 FIFO 数据，关闭通道时换算电压并触发回调。该实现忽略扫描配置参数，不能仅凭 `freq` 推导采样周期。`adc_demo_inc.c` 以 mV 打印。后续须测试有效样本、发生时间和量纲，禁止把换算常量当作引脚安全上限。
- **OSAL**：`kernel/osal/include/msgqueue/osal_msgqueue.h` 第 68、72、107、110 行禁止在中断或软件定时器回调中读写队列。`kernel/osal/include/semaphore/osal_semaphore.h` 第 157–165 行允许 `osal_sem_up` 唤醒任务。`kernel/osal/src/liteos/osal_timer.c` 使用 `LOS_SWTMR_MODE_NO_SELFDELETE`，内核 `los_swtmr.h` 将其定义为单次定时器。周期使用须核对任务侧重启和超时策略。
- **NFC**：套件 VER.A 参考图 U1 标注 FM11NC08I，厂商手册描述其通道/标签角色、CSN 及可配置的 7 位地址。外部实体卡读取与套件适配驱动待核实。[资料与章节](REFERENCE_GUIDE.md)
- **SLE**：四个示例目录及配置仍在。`sle_ssap_client.h` 第 454 行有 `notification_cb`，UUID Client 示例第 199–204 行未登记该回调。双端实验需补齐接收证据。

### 实验 011 · WS63 自动扫描的有效性

以下路径相对独立副本的 `device/soc/hisilicon/ws63v100/sdkv102/`。`build/config/target_config/ws63/menuconfig/acore/ws63_liteos_app.config` 第 145、151 行与 011 的 `mconfig.h` 第 28–30 行一致。以下结论适用于这次编译、链接的 V154，优先于第 4 节的通用头文件描述。

1. **样例。** `application/samples/peripheral/adc/adc_demo_inc.c` 初始化 `ADC_CLOCK_NONE`，循环调用 `adc_port_read` 并以 mV 打印。`drivers/chips/ws63/porting/adc/adc_porting.c` 第 117–142 行上电、启用后立即关闭，回调直接读 `buffer[length - 1]` 赋给共享的 `g_voltage`。套件 `04_ldr_demo` 的库对回调数组求均值。两者都缺本轮 FIFO 更新的判据。
2. **打开通道。** `drivers/drivers/driver/adc/adc.c` 校验通道、上电状态、回调、`type` 和 `freq`。`drivers/drivers/hal/adc/v154/hal_adc_v154.c` 第 194–236、298–317 行把 ADC3 映射至 GPIO10，关上下拉、选模式 0、设输入。自动配置会忽略引脚设置返回值，011 先单独检查 `uapi_adc_open_channel`。V154 忽略传入的扫描配置，porting 层时钟设置为空。`hal_adc_v154_regs_op.c` 选八次平均，`hal_adc_v154_regs_op.h` 设置 `rxintsize=0x6`。观测周期须从时间戳计算。
3. **中断与回调。** `adc_port_register_irq` 请求 IRQ 72，失败只打印，`uapi_adc_init` 成功仍需核查注册日志。`hal_adc_irq_handler` 每次从槽 0 开始，至多保存两项，其余读出丢弃。`uapi_adc_auto_scan_ch_disable` 关闭指定通道，V154 在返回前同步转换两个 RAM 槽，按通道分组回调，随后停扫。`length` 为该组的元素个数，`next` 未参与控制。单通道接受一次、非空、同通道的两项回调。通用 `adc.h` 所列 128/1/0 不能直接作为 V154 的有效长度。
4. **单位与授权。** HAL 第 240–283 行取 FIFO 的 14 位数据和 3 位通道，换算为 mV，负结果置零。`adc_port_get_cali_param` 经 `efuse_read_item` 读取 S、B、K 工厂项，换算中使用 B、K。`drivers/chips/ws63/porting/efuse/efuse_porting.c` 第 74–112 行调用只读 API。读失败后仍可能回调，出现 `efuse read failed!` 须判该段无效。011 应用无直接 eFuse 调用，运行此原厂 HAL 涉及上述内部读取，须先明确许可。手动路径在 011 ELF 的 `0x35F2A0` 直接返回 0。
5. **新鲜度。** V154 上电执行复位、校准及有限次数的 FIFO 排空，`on=false` 只更新驱动电源状态。RAM 两槽在窗口间保留，可能复现整对或仅更新第一项。011 在启用前与关闭前各读一次 `LOS_HwiRespCntGet`。ELF 中 `OsIntHandle` 在调用处理函数前增加该 IRQ 计数，计数增量只反映窗口内有响应。通道关闭时仍有中断时序边界，两项无独立生成时间或有效计数。即使中断有增量，也必须对照外部光照切换时间和两轮恢复情况检验响应。有独立电测时再核对电压变化。禁止把两个槽当成两个独立的新样本。

011 的 `application/ws63/ws63_liteos_application/main.c` 第 379–409 行在启动时配置 GPIO11、12 并初始化 pin、GPIO、TCXO。ELF 中 `0x2545A6`、`0x2545AA` 分别调用 `uapi_pin_init` 和 `uapi_gpio_init`。MAP 第 80287 行对应 `hal_adc_v154.c.obj` 的通道表，在 ELF 的 `.text` 第 `0x373DE8` 处为 `07 08 09 0A 0B 0C`，索引 3 指向 GPIO10。实物接入条件见[硬件核对](HARDWARE_BUDGET.md)，时间戳、异常标记与验收计划见[实验 011](experiments/011_ldr_build/EXPERIMENT.md)。

[实验 013](experiments/013_ldr_serial/EXPERIMENT.md) 实板复位后连续收到 336 个 `ch=3 cb=1 n=2` 窗口，IRQ 72 增量 1240–1754。相邻 335 对窗口中有 135 对两槽值完全相同。两轮遮挡和恢复均有响应，支持窗口级变化判断。每槽独立新鲜度仍未验证。

## 2026-12-27 原始审计

审计日期：2026-12-27
审计范围：~/near_link_sdk、references/、现有索引和已有 out 构建产物
执行方式：只读检查。未修改 SDK、业务源码、构建配置、系统 PATH 或原始资料。未执行完整业务构建、硬件烧录或硬件测试。

## 1. 证据等级

| 等级 | 含义 |
| --- | --- |
| A | 已从当前工作区实际源码、头文件、构建脚本或日志确认 |
| B | 已从官方或厂商文档正文确认 |
| C | 只有课程资料、索引或套件说明描述 |
| D | 尚未通过当前源码、配置或实验验证 |
| E | 未找到支持证据，或当前证据显示存在明确限制 |

## 2. SDK 版本与工程结构

### 2.1 当前可确认的版本信息

| 项目 | 结论 | 证据 |
| --- | --- | --- |
| SoC 工程目录 | 工程路径使用 device/soc/hisilicon/ws63v100，目录名是 WS63V100，不能直接等同于 SDK 发布版本 | A：device/soc/hisilicon/ws63v100 |
| SDK V102 目录 | 当前 SDK 明确包含 sdkv102，并有独立的 CMake、Kconfig、驱动、协议和应用样例 | A：device/soc/hisilicon/ws63v100/sdkv102/ |
| SDK 构建宏 | SDK_VERSION="1.10.102" 出现在 sdkv102 的 CMake 依赖信息中 | A：sdkv102/output/ws63/acore/ws63-liteos-app/kernel/osal/CMakeFiles/osal.dir/flags.make |
| SLE 协议版本 | SLE_VERSION 为 0x10，头文件注释标注 SLE 1.0 | A：sdkv102/include/middleware/services/bts/sle/sle_common.h |
| OpenHarmony SDK | sdk_version = "5.1.0.108"，API 18，platform 4.0.0 | A：~/near_link_sdk/build/version.gni |
| LiteOS | HW_LITEOS_VERSION 为 208.5.0.B010 | A：sdkv102/kernel/liteos/liteos_v208.5.0/Huawei_LiteOS/kernel/include/los_config.h |
| CFBB | CFBB 0.9.0.5 | A：sdkv102/include/cfbb_version.h |

综合判断为 **WS63V100 SoC 工程目录下的 WS63 SDK V1.10.102/V102 构建树，集成到当前 OpenHarmony 5.1.0.108 轻量系统工程**。WS63V100 是芯片或工程命名，sdkv102 是 SDK 构建目录，1.10.102 是 SDK 构建宏，三者不能合并成单一的“WS63V102 芯片型号”。证据等级 A。

### 2.2 同时存在的 sdkv100 配置风险

- device/soc/hisilicon/ws63v100/BUILD.gn 在 enable_soc_his_sdkv100 为真时依赖 sdkv102:run_sdk_build，否则依赖 sdk:run_sdk_build。
- vendor/hihope/nearlink_dk_3863/config.json 的 third_party_dir 仍写为 //device/soc/hisilicon/ws63v100/sdkv100/open_source。
- 当前 out/nearlink_dk_3863/nearlink_dk_3863/build.log 已实际执行 //device/soc/hisilicon/ws63v100/sdkv102:run_sdk_build。
- 旧的 build.1797756066.1852913.log 曾从 sdkv100 头文件编译，并出现 SleAddr、SleUuid 与 sle_addr_t、sle_uuid_t 等类型不兼容警告。

这表明仓库中存在历史构建配置和当前 V102 构建路径并存的状态。业务接入前必须确认实际生效的 enable_soc_his_sdkv100、产品配置和头文件搜索路径。报告不把旧日志中的 sdkv100 路径当作当前有效 SLE ABI。证据等级 A，风险等级高。

### 2.3 产品与板级配置

- 产品名和设备名均为 nearlink_dk_3863。
- 产品目录为 vendor/hihope/nearlink_dk_3863。
- 板级目录为 device/board/hihope/nearlink_dk_3863/liteos_m。
- 目标为 mini system，内核类型为 liteos_m。
- 现有 out 参数显示 ohos_build_compiler_specified="gcc"、ohos_build_type="debug"、target_cpu="arm"。
- SDK 子构建日志使用 //build/lite/toolchain:riscv32-linux-musl，并显示 -march=rv32imfc -mabi=ilp32f。产品层的 target_cpu=arm 与 WS63 SDK 子构建的 RISC-V 工具链属于不同构建层级，不能只看一个字段判断最终固件架构。

关键路径：

    ~/near_link_sdk/vendor/hihope/nearlink_dk_3863/config.json
    ~/near_link_sdk/vendor/hihope/nearlink_dk_3863/BUILD.gn
    ~/near_link_sdk/device/board/hihope/nearlink_dk_3863/liteos_m/config.gni
    ~/near_link_sdk/device/soc/hisilicon/ws63v100/BUILD.gn
    ~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102/BUILD.gn

### 2.4 构建入口与已有产物

OpenHarmony 工程入口是仓库根目录的 hb/GN 构建。当前产品已有构建参数和 Ninja 目录：

    ~/near_link_sdk/out/nearlink_dk_3863/nearlink_dk_3863/args.gn
    ~/near_link_sdk/out/nearlink_dk_3863/nearlink_dk_3863/build.ninja
    ~/near_link_sdk/out/nearlink_dk_3863/nearlink_dk_3863/build.log
    ~/near_link_sdk/out/preloader/nearlink_dk_3863/build_config.json

sdkv102/BUILD.gn 的真实 SDK 子构建入口是 run_sdk_build，执行 sh hm_build.sh $outdir $build_ws63_sdk_open。hm_build.sh 再调用 python3 build.py -c ws63-liteos-app -nhso 或 ws63-liteos-xts。build.py --help 显示的目标包括 ws63-liteos-app、ws63-flashboot、ws63-loaderboot、ws63-liteos-xts、ws63-liteos-app-iot 和 ws63-liteos-hilink。证据等级 A。

已有 build.log 显示 run_sdk_build、wifi_iot_sample_app、打包和多个 stamp 目标完成，后续有 fs.yml not found 提示和 Ninja 日志格式提示。该日志只能证明已有配置曾执行过构建流程，不能证明星闪联座业务已经集成或硬件可运行。证据等级 A。

### 2.5 工具链状态

| 工具 | 当前命令结果 |
| --- | --- |
| Python | /usr/bin/python3，3.10.12 |
| hb | ~/.local/bin/hb 可找到，但脱离工程参数执行 hb --version 失败，提示缺少匹配 target 配置 |
| GN | 系统 PATH 无命令，SDK 自带 ~/near_link_sdk/prebuilts/build-tools/linux-x86/bin/gn |
| Ninja | 系统 PATH 无命令，SDK 自带 ~/near_link_sdk/prebuilts/build-tools/linux-x86/bin/ninja |
| CMake | /usr/bin/cmake，3.22.1 |
| GCC | /usr/bin/gcc，11.4.0 |
| Clang | 系统 PATH 未找到 |
| ccache | 系统 PATH 未找到 |
| WS63 交叉工具链 | SDK 内部 tools/bin/compiler/riscv/cc_riscv32_musl_105，构建日志使用 riscv32-linux-musl |

不要把“系统 PATH 无 GN/Ninja”解释为 SDK 不具备构建工具。应使用 SDK 自带的绝对路径或由 hb 生成的命令。证据等级 A。

### 2.6 应用集成位置

当前产品的 OpenHarmony 参考应用位于 vendor/hihope/nearlink_dk_3863/ws63_sample/，每个样例有独立 BUILD.gn。参考源码工程 references/ws63星闪智能家居套件/04-参考源代码/wifi-iot/采用 app/ 与 library/ 的 bundle 结构，根 bundle.json、app/BUILD.gn 和各模块 BUILD.gn 共同参与构建。

推荐的业务集成路径是在当前产品的应用 bundle 下增加业务模块，使用对应的 BUILD.gn 声明源文件、头文件和依赖，再由产品配置引用该组件。SLE V102 原生样例位于 SDK 的 application/samples/bt/sle/，通过 Kconfig/CMake 的 CONFIG_SAMPLE_SUPPORT_SLE_* 选择。报告不建议直接把课程旧工程的 IoTI2c* 或旧 HAL 文件复制到 V102 目录。

## 3. SLE 星闪通信专项审计

### 3.1 已确认的公共头文件

    sdkv102/include/middleware/services/bts/sle/sle_common.h
    sdkv102/include/middleware/services/bts/sle/sle_device_discovery.h
    sdkv102/include/middleware/services/bts/sle/sle_connection_manager.h
    sdkv102/include/middleware/services/bts/sle/sle_ssap_stru.h
    sdkv102/include/middleware/services/bts/sle/sle_ssap_client.h
    sdkv102/include/middleware/services/bts/sle/sle_ssap_server.h

sle_common.h 定义 SLE_VERSION 0x10、6 字节地址、31 字节设备名和 16 字节链路密钥。证据等级 A。

### 3.2 Central/设备发现/连接 API

| 能力 | API | 证据与用途 |
| --- | --- | --- |
| 启用 SLE | enable_sle(void) | sle_device_discovery.h。Client/Server 样例均调用 |
| 设置本地地址/名称 | sle_set_local_addr、sle_get_local_addr、sle_set_local_name、sle_get_local_name | sle_device_discovery.h |
| 配置设备公开 | sle_set_announce_param、sle_set_announce_data、sle_start_announce、sle_stop_announce | Server 广播和可连接配置 |
| 配置扫描 | sle_set_seek_param、sle_start_seek、sle_stop_seek | Client 发现 Server |
| 注册发现回调 | sle_announce_seek_register_callbacks | 回调包括 enable、seek disable、seek result 和 SLE enable |
| 连接 | sle_connect_remote_device(const sle_addr_t *addr) | 返回错误码，状态由连接回调报告 |
| 断开 | sle_disconnect_remote_device、sle_disconnect_all_remote_device | 支持按地址或全部断开 |
| 配对 | sle_pair_remote_device、sle_remove_paired_remote_device、sle_remove_all_pairs | Client 样例在连接后配对 |
| 连接参数 | sle_update_connect_param、sle_default_connection_param_set | 支持更新链路参数 |
| 连接回调 | sle_connection_register_callbacks | connect_state_changed_cb、pair_complete_cb、参数更新、RSSI、PHY 等 |
| PHY/MCS/数据长度 | sle_set_phy_param、sle_set_mcs、sle_set_data_len | 支持按 conn_id 调整链路参数 |

连接状态回调签名包含 conn_id、对端地址、sle_acb_state_t、sle_pair_state_t 和断链原因 sle_disc_reason_t。回调头文件明确提示其运行于 SLE service context，不能阻塞或长时间等待。证据等级 A。

### 3.3 SSAP Client API

sle_ssap_client.h 确认以下 API：

- ssapc_register_client、ssapc_unregister_client
- ssapc_find_structure
- ssapc_read_req_by_uuid、ssapc_read_req
- ssapc_write_req、ssapc_write_cmd
- ssapc_exchange_info_req
- ssapc_register_callbacks

回调包含服务发现、服务发现完成、属性发现、读确认、写确认、MTU 交换、notification 和 indication。证据等级 A。

application/samples/bt/sle/sle_uuid_client/src/sle_uuid_client.c 的实际流程是：

1. 注册 seek、connection、SSAP client 回调。
2. enable_sle 后设置扫描参数并 sle_start_seek。
3. 收到 seek_result_cb 后保存对端地址并停止扫描。
4. 扫描停止回调中调用 sle_connect_remote_device。
5. 连接回调保存 g_conn_id，未配对时调用 sle_pair_remote_device。
6. 配对完成后调用 ssapc_exchange_info_req。
7. MTU 回调中调用 ssapc_find_structure。
8. 发现完成后调用 ssapc_write_req，写确认中调用 ssapc_read_req。

这是可直接作为双板 Central/Client 侧起点的实际 C 样例。证据等级 A。

### 3.4 SSAP Server API

sle_ssap_server.h 和 sle_uuid_server.c 确认以下 API：

- ssaps_register_server、ssaps_unregister_server
- ssaps_add_service、ssaps_add_property、ssaps_add_descriptor
- ssaps_add_service_sync、ssaps_add_property_sync、ssaps_add_descriptor_sync
- ssaps_start_service、ssaps_delete_all_services
- ssaps_send_response
- ssaps_notify_indicate、ssaps_notify_indicate_by_uuid
- ssaps_set_info
- ssaps_register_callbacks

Server 回调包含服务启动、读请求、写请求、indication 确认和 MTU 变化。sle_uuid_server.c 实际完成服务注册、特征和 descriptor 创建、启动服务，并提供按 handle 或 UUID 发送 notification 的函数。证据等级 A。

### 3.5 双端样例与通信可行性

SDK 明确提供：

    application/samples/bt/sle/sle_uuid_client/
    application/samples/bt/sle/sle_uuid_server/
    application/samples/bt/sle/sle_speed_client/
    application/samples/bt/sle/sle_speed_server/

application/samples/bt/sle/CMakeLists.txt 和 Kconfig 通过 CONFIG_SAMPLE_SUPPORT_SLE_UUID_CLIENT_SAMPLE、CONFIG_SAMPLE_SUPPORT_SLE_UUID_SERVER_SAMPLE 等开关加入样例。SLE 双端 C API 和官方样例在当前 SDK 中已确认，之前索引中“未定位到 SLE C 示例”的结论已被当前 SDK 核查结果纠正。证据等级 A。

首版一个 Central 加一个 Server 的通信方案具备 SDK 层可行性。仍未完成两块实际开发板的烧录和链路验证，因此“链路稳定”“双向数据交换”和“可用于项目硬件”暂为 D。

### 3.6 多节点连接数量与架构限制

- 当前头文件中没有找到可直接引用的固定“4/8 条连接”宏或连接上限定义。
- SLE_ANNOUNCE_ID_MAX 16 是设备公开 ID 数量，不是连接数。
- sle_connection_manager.h 的 API 使用 conn_id，并提供 sle_disconnect_all_remote_device，说明接口模型支持管理多个连接对象，但不能由此推导具体上限。
- UUID Client 样例只保存一个 g_remote_addr 和一个 g_conn_id。
- UUID Server 样例只保存一个全局 g_sle_conn_hdl，断线后重新启动公开。该样例未实现多连接表、节点映射、轮询或连接资源回收。
- 构建脚本包含 CONFIG_SLE_BLE_SUPPORT 和 CONFIG_SUPPORT_SLE_BLE_CENTRAL_DEFAULT 多库选择逻辑，但本地没有找到具体启用值和连接数量配置。

结论：**SLE 双端 API 和样例为 A，Central 管理多个 Server 的理论入口为 D，具体连接数量为 D，默认 4 或可选 8 不能在本轮写成已验证事实。** 多节点必须在实际 SDK 配置和双板/多板实验中测量。

### 3.7 SLE、BLE 和 Mesh 边界

SDK 同时有 application/samples/bt/ble 和 application/samples/bt/sle。BLE GATT 样例、BLE Mesh 资料或 Wi-Fi 连接不能证明 SLE 多节点组网。当前 SLE 样例是 Central/Client 与 Server/SSAP 的星形链路，未发现可作为本项目先决条件的 SLE Mesh C 样例。证据等级 A。

## 4. ADC 与 FSR 传感器审计

### 4.1 真实 ADC API

头文件：sdkv102/include/driver/adc.h。

| 能力 | API | 说明 |
| --- | --- | --- |
| 初始化/释放 | uapi_adc_init(adc_clock_t)、uapi_adc_deinit() | ADC 源时钟为 2MHz |
| 电源 | uapi_adc_power_en(afe_scan_mode_t, bool) | 常规模式为 AFE_GADC_MODE |
| 通道 | uapi_adc_open_channel、uapi_adc_close_channel | 当前 porting 枚举为通道 0 到 5，共 6 个通道 |
| 自动扫描 | uapi_adc_auto_scan_ch_enable、uapi_adc_auto_scan_ch_disable、uapi_adc_auto_scan_disable | 需要先上电 |
| 自动扫描回调 | adc_callback_t(channel, buffer, length, next) | FIFO 满时 length 为 128，阈值扫描时 length 为 1，失败时为 0 |
| 手动采样 | uapi_adc_manual_sample | 返回 ADC 采样值 |
| 自动采样 | uapi_adc_auto_sample | 受 CONFIG_ADC_SUPPORT_AFE 控制 |

adc_clock_t 提供 500kHz、250kHz、125kHz 和 15kHz。头文件注明一次采样需要 16 个时钟周期。证据等级 A。

### 4.2 通道、扫描和样例

- drivers/chips/ws63/porting/adc/adc_porting.h 定义 ADC_CHANNEL_0 到 ADC_CHANNEL_5，ADC_CHANNEL_MAX_NUM 为 6。
- CONFIG_ADC_SUPPORT_AUTO_SCAN 在当前 mconfig.h 中已启用。
- adc_demo_inc.c 使用 uapi_adc_init(ADC_CLOCK_NONE)、adc_port_read 和 osal_msleep。
- adc_port_read 会上电、启用自动扫描、读取 callback 结果、关闭通道并下电。
- adc_scan_config_t 支持 FIFO 全扫描或电压阈值扫描，freq 为公共扫描频率。
- hal_adc.h 还定义丢弃次数 8 到 1024、平均次数 2/4/8/16 的 HAL 能力，但业务代码必须确认实际配置是否启用。

参考工程 references/.../library/sensor/ldr/ldr.c 使用 ADC channel 2，设置 freq=1、type=0，在 callback 中对 buffer 求平均。LDR 迁移到 FSR 时可复用初始化、上电、扫描和均值流程，但不能复用 LDR 的阈值或电气假设。证据等级 A。

### 4.3 FSR 迁移结论

- FSR 必须与固定电阻构成分压，分压中点进入 ADC。固定电阻和供电电压必须依据 WS63 ADC 输入限制选择。
- 当前源码确认了通道、扫描、callback 和平均能力，没有在本轮确认 FSR 的实际接线、ADC 允许电压、开发板引出关系或压力阈值。上述项目均为 D。
- 压力值只能作为载荷证据。真人、书包、书本和其他物品可能产生相似载荷，必须使用滤波、迟滞、连续样本和时间窗口。
- 推荐先记录空座、轻物品、书包、真人坐下、临时离座的原始 ADC 值，再选择阈值。阈值不能从资料文件名或单次读数推导。
- 不应将 ADC 原始值直接换算为人体重量，也不应把一次 ADC 采样直接映射到 OCCUPIED。

## 5. GPIO、I2C、OLED、NFC、PWM 与定时器

### 5.1 GPIO 与 PINCTRL

头文件 sdkv102/include/driver/gpio.h 已确认：

- uapi_gpio_init、uapi_gpio_deinit
- uapi_gpio_set_dir、uapi_gpio_get_dir
- uapi_gpio_set_val、uapi_gpio_get_val、uapi_gpio_toggle
- uapi_gpio_set_isr_mode
- uapi_gpio_register_isr_func、uapi_gpio_unregister_isr_func
- uapi_gpio_enable_interrupt、uapi_gpio_disable_interrupt、uapi_gpio_clear_interrupt

PIN 复用使用 uapi_pin_init 和 uapi_pin_set_mode。参考源码的 GPIO 灯示例使用 pin 11，蜂鸣器使用 pin 9/channel 1。证据等级 A。

2026-12-30 [025](experiments/025_led_build/EXPERIMENT.md) 核对 `include/driver/gpio.h` 第 64–107 行、`pinctrl.h`、设备驱动开发指南第 2.3 节和 `application/samples/peripheral/blinky/blinky_demo.c`。官方示例先选模式、设输出、写低再翻转，Kconfig 默认 pin 2。当前产品启用 GPIO V150，未启用 blinky。main.c 第 379–409 行先配置 GPIO11/12、初始化 PINCTRL、GPIO 和 TCXO。PINCTRL 接口地址对应 `drivers/chips/ws63/rom_config/acore/acore.sym` 第 48–55 行。

- `platform_core_rom.h` 定义 GPIO_07=7，`pinctrl_porting.h` 定义 HAL_PIO_FUNC_GPIO 为模式 0，`pinctrl_porting_ws63.c` 允许该模式。`gpio_porting.c` 将该脚归入通道 0、组 0、位 7。DEBUG、AT 默认 UART0，动态绑定已启用。`uart_porting.c` 第 132–164 行显示 ASIC UART2 会将 GPIO07/08 改为模式 2。[027](experiments/027_led_serial/EXPERIMENT.md) 两轮启动及补采均未报复用异常，命令与输出回读一致。
- `drivers/drivers/driver/gpio/gpio.c` 与 `drivers/drivers/hal/gpio/v150/hal_gpio_v150.c` 第 48–149 行显示，输出时关闭硬件去毛刺，未使能输出时写入可报 STATE_MISMATCH。写操作经锁中断保护，更新 DATA_SET/CLR。`uapi_gpio_get_output_val` 经 HAL 读取 gpio_sw_out。未初始化也可返回低。程序同时核对设置返回值与配置，灯光另看实物。

### 5.2 I2C 与 OLED/AHT20

2026-12-30 [020 构建复核](experiments/020_oled_build/EXPERIMENT.md)确认当前目标使用 V150 轮询主机。GPIO15/16 模式 2 与 UART1 互斥。uapi_i2c_master_write 接收七位地址，HAL 左移。驱动在数据批次内锁中断，独立应用限制单次数据长度，并核对每次返回值。旧 oled_ssd1306 的 GN 引用 sdk/，与原生 easy_i2c 示例的依赖不同。[022](experiments/022_oled_serial/EXPERIMENT.md) 在 I²C1、0x3C 配置下完成两轮串口验证，实物视频可见 A/B 切换。未测电气波形。

头文件 sdkv102/include/driver/i2c.h 已确认：

- uapi_i2c_master_init
- uapi_i2c_master_write、uapi_i2c_master_read、uapi_i2c_master_writeread
- uapi_i2c_set_irq_mode、uapi_i2c_register_irq_callback
- uapi_i2c_set_dma_mode
- uapi_i2c_deinit、uapi_i2c_set_baudrate

参考工程 easy_i2c 使用 GPIO15/16、I2C bus 1、100kHz 和 uapi_i2c_master_*。OLED 样例使用 I2C1、400kHz、SSD1306 7-bit 地址 0x3C。AHT20 使用地址 0x38、触发命令 0xAC，并在 busy 状态下每 10ms 重试。证据等级 A。

OLED、AHT20 和 NFC 都被资料描述为 I2C 设备，但当前工作区没有确认 NFC 芯片地址、引脚复用和 WS63 V102 驱动。多个设备能否共用 I2C1 取决于地址不冲突、总线电气条件和实际底板连接，不能只根据子板名称判断。GPIO15/16 与 I2C1 的结论为 A，OLED/NFC 同时可用的结论为 D。

课程资料常见 IoTI2c* 和 8-bit 写地址表达，当前 WS63 V102 API 使用 uapi_i2c_master_* 和参考源码中的 0x3C 7-bit 地址。两套 API 和地址表达不可直接混用。

### 5.3 PWM、蜂鸣器和定时器

- [028](experiments/028_buzzer_build/EXPERIMENT.md) 核对 sdkv102 的 ws63_liteos_app.config、mconfig.h 和 include/driver/pwm.h。产品启用 V151、6 通道、8 组，PRELOAD 关。uapi_pwm_stop 和 uapi_pwm_update_duty_ratio 仅供 V150。产品 GN 单独定义 CONFIG_PWM_USING_V151=1 暴露组接口。设备驱动指南第 8 章和 application/samples/peripheral/pwm/pwm_demo.c 可参考固定周期流程。示例默认 pin 20、模式 3、通道和组均为 0，V151 分支将组号传给 close。实际 uapi_pwm_close 参数为通道号。
- drivers/chips/ws63/porting/pwm/pwm_porting.c 在使能时将 0x44001134 的 bit 7 置 1。海思文档将该配置对应到 80 MHz PLL。uapi_pwm_get_frequency 经 porting 固定返回 40 MHz，未读取硬件。套件 buzzer.c 使用两倍返回值，注释另写 32 MHz，配套实验手册对象为环境监测板。028 按 PLL 推算，未测时钟。[海思 WS63 PWM 工作方式](https://docs.hisilicon.com/projects/fbb_ws63/master/hardware-guide/datasheet/peripherals/PWM.html)
- drivers/drivers/driver/pwm/pwm.c 和 hal/pwm/v151/hal_pwm_v151.c 结合 porting 限制 high_time + low_time ≤ 65535、offset_time ≤ low_time、cycles ≤ 32767。HAL 写周期总和与高计数。80 MHz 下最低约 1220.72 Hz，套件 1230 Hz 为近似参考。028 高低各 14815，推算 2699.97 Hz、50%，324 周期约 120 ms。若实际为 40 MHz 则约 1350 Hz，软件可能提前截断。以波形实测为准。
- 028 每次启动仅一次，repeat=false，避免 V151 全局 g_repeat_flag 一旦置真影响有限发送。任务中先绑定组 1、打开通道 2，切模式 1 后启动组。请求休眠 130 ms，再停组、恢复 GPIO 低、按通道关闭、清组和去初始化。未用回调。close 内部仍注销 PWM IRQ 56、57，LiteOS 可能记录 LOS_HwiDelete 告警，实板单列。系统 hw_init 设置 GPIO11、12，sio_porting_i2s_pinmux 可占用 09–12，028 中该段在 MAP 丢弃区。[030](experiments/030_buzzer_serial/EXPERIMENT.md) 两轮均见复用、停组、关闭、清组和低回读通过，未见 LOS_HwiDelete 或 IRQ 56/57 告警。Q-013 仍在。
- uapi_timer_init、uapi_timer_create、uapi_timer_start、uapi_timer_stop、uapi_timer_delete 位于 include/driver/timer.h，回调签名为 timer_callback_t(uintptr_t data)。

定时器可用于预约超时、暂离计时、心跳检查和 ADC 采样唤醒。回调应只发事件或唤醒任务，不执行复杂状态机。API 证据等级 A，业务使用方式为设计建议 D。

### 5.4 NFC

本轮在当前 SDK 和产品样例中没有找到 FM11NC08 或完整 NFC 读卡驱动。SDK 中出现的 NFC 文本主要是 Wi-Fi WPS NFC 常量和底层日志，不构成套件 NFC 板驱动证据。references/01-电路原理图/HiSpark_WiFi_IoT_NFC_VER.A.pdf、02-数据手册/.../FM11NC08... 提供资料入口，但接口、地址、初始化和 UID 读取流程仍需人工核验或 OCR。结论为 E/D。

首版 NFC 应限定为本地演示卡号和匿名映射。未取得驱动前，可用按键作为预约/签到替代入口，但不能声称 NFC 已完成。

## 6. RTOS 并发机制 API 对照

### 6.1 原生 OSAL API

| 机制 | 真实 API | 头文件/实现 | 项目用途 |
| --- | --- | --- | --- |
| 任务 | osal_kthread_create、osal_kthread_set_priority、osal_kthread_destroy、osal_msleep | kernel/osal/include/schedule/osal_task.h、src/liteos/osal_task.c | ADC、SLE、显示和状态任务 |
| 互斥锁 | osal_mutex_init、osal_mutex_lock、osal_mutex_lock_timeout、osal_mutex_unlock、osal_mutex_destroy | kernel/osal/include/lock/osal_mutex.h、src/liteos/osal_mutex.c | 保护状态快照或 I2C 共享访问 |
| 信号量 | osal_sem_init、osal_sem_binary_sem_init、osal_sem_down、osal_sem_down_timeout、osal_sem_up、osal_sem_destroy | kernel/osal/include/semaphore/osal_semaphore.h、src/liteos/osal_semaphore.c | 数据就绪、连接事件唤醒 |
| 消息队列 | osal_msg_queue_create、osal_msg_queue_write_copy、osal_msg_queue_read_copy、osal_msg_queue_delete | kernel/osal/include/msgqueue/osal_msgqueue.h、src/liteos/osal_msgqueue.c | SeatEvent、SLE 回调事件、NFC 事件 |
| 定时器 | osal_timer_init、osal_timer_start、osal_timer_mod、osal_timer_stop、osal_timer_destroy | kernel/osal/include/time/osal_timer.h、src/liteos/osal_timer.c | 心跳和预约/暂离超时 |

OSAL 头文件明确提示不能在软件定时器回调中阻塞等待或读写队列。互斥锁必须由同一任务释放，信号量可由其他任务或中断释放。证据等级 A。

### 6.2 CMSIS-RTOS2 API

当前板级样例实际使用 cmsis_os2.h：

- 线程：osThreadNew、osThreadTerminate、osDelay
- 互斥锁：osMutexNew、osMutexAcquire、osMutexRelease、osMutexGetOwner、osMutexDelete
- 信号量：osSemaphoreNew、osSemaphoreAcquire、osSemaphoreRelease、osSemaphoreDelete
- 消息队列：osMessageQueueNew、osMessageQueuePut、osMessageQueueGet、osMessageQueueGetCapacity、osMessageQueueGetMsgSize、osMessageQueueGetCount、osMessageQueueGetSpace、osMessageQueueDelete

对应样例：

    vendor/hihope/nearlink_dk_3863/ws63_sample/03_mutex/mutex.c
    vendor/hihope/nearlink_dk_3863/ws63_sample/04_semaphore/semp.c
    vendor/hihope/nearlink_dk_3863/ws63_sample/05_message/message.c

两套 API 均有源码或实际样例证据。首版应在一个业务子系统中选择一种主要抽象，避免同一资源由 CMSIS 和 OSAL 混用导致释放、超时和句柄语义不一致。

### 6.3 星闪联座任务协同

推荐的数据流为：

    AdcSamplingTask/PIR input
            -> SensorDecisionTask
            -> SeatEvent message queue
            -> Seat_Manager_Task  (唯一状态写入者)
            -> DisplayTask / LED / buzzer

    SLE connection and SSAP callbacks
            -> copy event into message queue
            -> Seat_Manager_Task

    Timer callback
            -> timeout/heartbeat event
            -> Seat_Manager_Task

SLE 回调和 ADC callback 不应直接执行耗时业务。共享状态只保留只读快照或短临界区，锁的使用范围应小于状态机处理范围。队列满时必须记录丢弃、合并或重试策略，不能静默覆盖事件。

## 7. 现有实验代码复用分析

| 模块 | 可复用内容 | 需要重新核验 |
| --- | --- | --- |
| LDR/ADC | channel 2、初始化、上电、auto scan、callback 均值 | FSR 分压、通道引出、输入范围、阈值和采样周期 |
| OLED | SSD1306 初始化、I2C1、GPIO15/16、0x3C、字符显示 | 当前业务刷新线程、I2C 锁、与 NFC 地址和引脚冲突 |
| AHT20 | 0x38、0xAC 触发、busy 重试、75ms 级等待流程 | 是否纳入首版、I2C 共用和实际板卡连接 |
| GPIO/LED | [025](experiments/025_led_build/EXPERIMENT.md) 已构建 GPIO07 输出与寄存器回读 | [027](experiments/027_led_serial/EXPERIMENT.md) 未见复用变化，用户现场确认 SSL 红灯高有效 |
| 蜂鸣器 | 套件 pin 9/channel 1，030 实测 GPIO10 / PWM2、组 1 | 实际频率及集成时 ADC3、I²S 复用 |
| RTOS 样例 | CMSIS mutex/semaphore/message queue 和 OSAL 原生 API | 统一抽象、队列深度、线程优先级和栈大小 |
| SLE UUID Client/Server | 发现、配对、SSAP 服务、读写、notification、连接回调 | 双板烧录、设备地址、实际固件配置、重连和多连接 |

## 8. 星闪联座功能可行性矩阵

| 功能 | 当前判断 | 证据等级 | 主要限制 |
| --- | --- | --- | --- |
| FSR 压力检测 | SDK ADC 能力支持，外部电路和阈值未验证 | A/D | 必须核实 ADC 输入范围和分压 |
| 座位状态判断 | 状态机、滤波和时间窗口可实现 | D | FSR/PIR 不能独立证明真人占座 |
| OLED | SSD1306/I2C1 参考代码可复用 | A | GPIO15/16 和总线共用需核实 |
| NFC | SDK 中未找到完整套件驱动 | E/D | FM11NC08 地址、驱动和 OCR 待核验 |
| 蜂鸣器 | [030](experiments/030_buzzer_serial/EXPERIMENT.md) 短响和停止通过 | A | 低频边界和实际波形待测 |
| SLE 双端通信 | UUID Client/Server 和 SSAP API 已存在 | A | 未做双板实验 |
| 多节点协同 | API 模型有连接 ID，但样例未实现连接表 | D | 连接上限、资源共享和调度未验证 |
| 定时预约 | OSAL/CMSIS/硬件 timer 均可用 | A | 业务策略和断电恢复未确定 |
| RTOS 多任务 | CMSIS 和 OSAL 真实 API、板级样例均存在 | A | 需统一抽象并定义队列策略 |
| 断线恢复 | 断连回调和全部断开 API 存在 | A/D | 心跳、超时、快照恢复需项目实现与测试 |

## 9. 多节点通信架构建议

首版采用一个管理网关和一个座位检测节点。网关使用 SLE Central/Client，节点使用 SLE Server。节点通过 SSAP notification 或写入/响应上报带有 protocol_version、node_id、seat_id、sequence_number、event_type、传感器摘要和 uptime_ms 的序列化消息。

网关必须维护每个节点的 conn_id、地址、最近心跳时间、最近序列号和最后有效状态。断线或数据过期时标记 OFFLINE，不能直接改为 FREE。重连后要求节点发送完整状态快照，再接受增量事件。重复包和旧序列号不能覆盖新状态。

在多节点扩展前，先以实际配置做 1、2、3 个 Server 的逐步测试。每一步记录连接成功率、事件延迟、丢包、断线发现、重连和状态恢复。当前没有足够证据决定一个 Central 能管理多少个节点，也不建议在报告或答辩中预先写“固定 8 个”。若实际资源不足，应先增加网关或采用分时连接策略，但这需要实验结果决定。

## 10. 当前技术风险

1. sdkv100 与 sdkv102 配置和旧构建日志并存，可能引入头文件 ABI 不一致。旧日志已有 SLE 结构体类型警告。
2. SDK 根目录的 OpenHarmony 版本、WS63 SDK 1.10.102、SoC 目录名和参考工程 V102 风格不是同一版本字段。
3. 当前系统 PATH 没有 GN/Ninja/Clang/ccache，必须使用 SDK 内置工具链。
4. 当前没有双板实验记录，SLE 的实际发现、配对、SSAP 数据交换和断线重连仍未验证。
5. SLE 样例只保存单个连接句柄，不能证明多节点状态管理已经完成。
6. ADC 参考代码未提供 FSR 电路、电压限制和项目阈值，不能直接接入压力传感器。
7. OLED/AHT20/NFC 的总线和地址共存关系未完成原理图核验。
8. NFC 没有在当前 SDK 中找到完整套件驱动，首版不能把 NFC 作为已完成依赖。
9. 现有 LDR 参考代码的自动扫描回调和关闭流程适合演示，不等于适合高可靠连续采集。需要检查并发、采样时序和错误处理。
10. 传感器不能可靠区分真人、书包和书本，业务必须保留 ABNORMAL/不确定状态。

## 11. 待 OCR 和人工核验资料

### 11.1 需要 OCR 或人工阅读

- references/ws63星闪智能家居套件/03-实验手册/ 下七份实验 PDF。索引显示这些 PDF 带加密标记并含大量图像页，当前环境未可靠提取正文。
- NFC 原理图、FM11NC08 数据手册和实验步骤。
- WS63 开发板、底板和功能子板原理图中的 ADC、I2C、GPIO、供电与复用关系。
- SLE AT 建链流程、AT 命令手册、板卡案例和星闪认证测试指导书中没有被源码覆盖的连接限制内容。
- CHM、RAR 和旧 DOC 资料中与 SLE、烧录和板卡接口有关的章节。

### 11.2 不能从当前资料直接确认

- 现有独立 WS63 主控板数量和第二块板卡型号。
- 当前板卡实际 ADC 引脚、ADC 输入允许范围、参考电压和 FSR 分压电路。
- NFC 芯片 I2C 地址、UID 读取 API 和板卡引脚。
- 当前 SDK 配置下 SLE Central 的最大同时连接数。
- SLE 多节点是否需要分时调度、增加网关或共享 BLE 连接资源。

## 12. 下一阶段最小验证任务

1. 保存当前实际构建参数，确认 enable_soc_his_sdkv100、产品配置和头文件搜索路径只指向预期的 V102 树。
2. 盘点并拍照/记录所有独立 WS63 主控板，确认第二块兼容 SLE 设备是否可借用。
3. 在当前产品配置中先启用或复用 sle_uuid_server 和 sle_uuid_client，分别记录 enable_sle、发现、连接、配对、SSAP 服务发现、写入和 notification 日志。
4. 用两块板完成最小双端实验，记录固件、SDK 目标、地址、连接 ID、MTU、数据长度、断线原因和重连结果。
5. 按开发板原理图核实 ADC 通道和输入范围，使用限流/低风险分压测量 FSR 空载、物品、真人和临时离座样本。
6. 在单板上确认 OLED、AHT20、NFC、蜂鸣器的实际引脚和总线地址，避免 GPIO15/16 或 I2C1 冲突。
7. 对 1、2、3 个 Server 逐级测量连接数、事件延迟、丢包、断线发现和状态恢复，不把 SDK 文档上限替代实测上限。
8. 在双端链路和 ADC 电气安全成立后，再实现 Seat_Manager_Task、消息队列、超时事件和 OFFLINE 状态。

## 13. 本轮检查记录

本轮执行了只读目录盘点、源码和头文件搜索、构建参数读取、工具版本查询、已有构建日志读取以及参考工程源码阅读。未执行以下操作：

- 未修改 SDK 或业务源码。
- 未修改 GN、BUILD.gn、CMake、Kconfig 或系统 PATH。
- 未执行完整业务构建；只读取已有 out 构建结果和日志。
- 未烧录固件，未连接硬件，未测量 ADC 或 SLE 链路。
- 未删除、移动、覆盖或重新打包任何原始资料。

最终判断：**星闪联座的首版双端 SLE、ADC、OLED、PWM 和 RTOS 技术路径具备源码级基础，SLE 双端样例已经存在，当前最大风险是 sdkv100/sdkv102 配置混用、缺少双板实验、SLE 多连接数量未验证、FSR 电气条件未核实和 NFC 驱动缺口。下一步优先完成 V102 配置收敛、双板 UUID Client/Server 实验和 ADC/FSR 电气核验。**
