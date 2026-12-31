# HH-D01 与 BearPi-Pico H3863 双板 SLE 联动计划

2026-12-31 更新。两块独立主控均有实物照片，第二块为 [BearPi-Pico H3863 RevA01](HARDWARE_BUDGET.md#bearpi-pico-h3863-reva01)。官网列出 SLE 1.0，HH-D01 所用 `sdkv102` 的 `sle_common.h` 定义 `SLE_VERSION=0x10`。小熊派的[透传教程](../references/INDEX.md#bearpi-pico-h3863-官方资料)使用两块同型号板。项目已在两块独立主控上验证固定帧，见[双串口记录](#7-日志观测和记录表)及[实验总表](EXPERIMENT_LOG.md)。

用户已确认**方案 B · 分布式座位检测**为 1 月 9 日答辩重要目标。用一条 SLE 连接管理一个座位，HH-D01 保留独立单板交付版本。角色和 SDK 路线见 [D-042 至 D-044](DECISIONS_AND_OPEN_QUESTIONS.md#双板答辩决策)。

## 1. 验证目标

### 双板分工

| 设备 | 职责 | SLE 数据方向 |
| --- | --- | --- |
| BearPi-Pico H3863 RevA01 · Server | 采集 FSR402B，判定载荷变化，标记采样有效性 | 接收快照请求，通知上报载荷、心跳及完整采样快照 |
| HiHope HH-D01 · Central/Client | USER 预约、签到和暂离，`Seat_Manager_Task` 管理六态，OLED 和 SSL 静默反馈 | 搜索、配对、发现属性，写入请求，校验接收数据并监控失联 |

答辩演示从 HH-D01 上的预约、签到开始。手按小熊派侧的 FSR，观察 HH-D01 进入 `OCCUPIED`。随后让检测端离线，展示 `OFFLINE` 和重连后按新鲜数据恢复。端到端判据见第 10 节。

### 单板保底

[069 整插版恢复步骤与归档](D5_SLE_COMPATIBILITY.md#单板恢复)适用于 HH-D01。双板运行时失联进入 `OFFLINE`，恢复单板须显式切换固件与接线。

### 实施顺序与交付物

按 [D5.1–D5.7](COURSE_IMPLEMENTATION_PLAN.md#d5-双板实施顺序)分别验收。D5.3 首轮经用户确认后断电移除底板外设与 FSR，两块独立主控各接一根 USB，应用只运行通信实验。

## 2. 官方样例和构建目标

### HH-D01 的 sdkv102 样例

- Server：device/soc/hisilicon/ws63v100/sdkv102/application/samples/bt/sle/sle_uuid_server
- Central/Client：device/soc/hisilicon/ws63v100/sdkv102/application/samples/bt/sle/sle_uuid_client
- 公共配置：sdkv102/application/samples/Kconfig、其下 bt/Kconfig 和 bt/sle/Kconfig
- 相关头文件：sdkv102/include/middleware/services/bts/sle/sle_ssap_client.h 和 sle_ssap_server.h

Kconfig 层级已经确认以下开关名称：

- CONFIG_ENABLE_BT_SAMPLE
- CONFIG_SAMPLE_SUPPORT_SLE_SAMPLE
- CONFIG_SAMPLE_SUPPORT_SLE_UUID_SERVER_SAMPLE
- CONFIG_SAMPLE_SUPPORT_SLE_UUID_CLIENT_SAMPLE

本次核对 `build/config/target_config/ws63/menuconfig/acore/ws63_liteos_app.config` 时 `CONFIG_ENABLE_BT_SAMPLE` 处于关闭状态。`application/samples/bt/sle/CMakeLists.txt` 按角色开关引入样例。实施时核查生成配置、实际 SLE 库、MAP 与角色入口，避免样例和正式业务重复初始化。

### 共用 sdkv102 的适配核查

按 D-044 优先走路线 A。[开发环境与恢复](D5_SLE_COMPATIBILITY.md#开发环境与恢复)记录已核官方配置、应用边界和工具差异。D5.2 只需独立启动标识与计数。D5.3 在项目应用内分别引入角色逻辑，不与 SDK 样例重复注册。

## 3. 设备角色和准备条件

| 设备 | 已定角色 | 样例参考 | 日志重点 |
| --- | --- | --- | --- |
| BearPi-Pico H3863 RevA01 | Server | UUID Server | SLE enable、服务注册、广播、连接、写入回调、notification 返回值 |
| HiHope HH-D01 | Central/Client | UUID Client | 扫描、连接、配对、MTU、服务发现、property 发现、写入确认、notification 回调 |

用户已确认两根支持数据传输的 Type-C 线，电脑可同时连接两板。HH-D01 板载 Type-C 供电和 CH340K UART0 的依据见[硬件对照](D5_SLE_COMPATIBILITY.md#硬件对照)。先断开工具和两板 USB，确认底板无其他供电、灯灭，取下 P02/GND 的 FSR，扶住底板沿排针均匀拔出 HH-D01。OLED、SSL 可留在断电 EXB 上。两主控分别接自身 USB，隔离裸针和金属物。用户确认后重新枚举，板间无线通信。

1. [076](experiments/076_bearpi_factory_serial/EXPERIMENT.md) 已保留出厂启动记录。D-048 将小熊派原厂应用恢复改为可选。078 在 [081](experiments/081_bearpi_serial/EXPERIMENT.md) 循环异常复位，[082](experiments/082_bearpi_boot_fix/EXPERIMENT.md) 已通过 [086 两轮 RST](experiments/086_bearpi_fix_serial/EXPERIMENT.md)，两轮 boot 均为 1，不能据此区分启动轮次。进入双板测试后逐板重新枚举和复位，按第 7 节做双串口采集。
2. 按[下载核对流程](experiments/002_baseline_flash/FLASH_PREPARATION.md)与当次清单逐板复核工具版本、板型、Flash、端口、哈希、镜像、擦除与覆盖范围、启动区、NV 和恢复方案。HH-D01 使用产品 `load_only` 两项包、normal 单次、关闭 Auto burn。小熊派另核工具、包格式及下载参数，禁止跨板套包。
3. Codex 核对并提供下载候选，用户亲自操作烧录、重试和恢复。失败即停，禁止全片擦除、额外 NV 写入及 eFuse 操作。用户告知烧录完成或工具确认成功后，串口释放即开始相应测试。

## 4. 最小代码修改范围

以下是共用 `sdkv102` 时的源码定位，供实现阶段在项目应用或确认过的集成副本中适配。

- sle_uuid_server/src/sle_uuid_server.c
- sle_uuid_server/src/sle_server_adv.c，仅在需要修改广播标识时
- sle_uuid_client/src/sle_uuid_client.c
- 对应样例的 Kconfig 配置或独立配置文件

适配范围限于应用和样例配置。以下差异依据 `sdkv102/application/samples/bt/sle/` 的 UUID 样例及 `include/middleware/services/bts/sle/` 头文件核对。

1. `sle_uuid_client.c` 的扫描回调收到首个非空结果就停扫。先按约定广播标识筛选，再验证服务和属性 UUID。分别覆盖首次配对与已配对重连，断开后作废旧句柄，重新扫描、交换 MTU 并发现服务。
2. 当前 Client 以 `g_find_service_result.start_hdl` 发起写入。应从匹配属性的 `ssapc_find_property_result_t.handle` 取得目标句柄，核对操作权限和通知配置后再读写。记录当次有效的 client ID、连接 ID 与回调状态。
3. `sle_ssap_client.h` 有 `ssapc_callbacks_t.notification_cb`，当前 UUID Client 未注册。补齐通知接收，保存实际长度和原始字节。
4. UUID Server 当前读写回调仅打印元数据。核对 `request_id`、句柄和长度，按 `need_rsp` 及 SDK 响应模式处理 `ssaps_send_response`。测试前约定可读属性的预期字节。示例 `sle_uuid_server_send_report_by_handle` 调用 `ssaps_notify_indicate` 后直接返回成功，适配时需记录底层调用的实际返回码。收包以对端回调为准。
5. 回调只在有效期内复制数据并及时完成协议要求的响应。受限上下文安全唤醒任务，由任务记录、校验并投递。ISR 和软件定时器回调禁止读写 OSAL 队列。队列满、超长或丢帧要计数并处理，避免旧数据延长有效期。

### D5.3 接口核对

- **入口与筛选** · 参考 `sle_server_adv.c` 和 `sle_device_discovery.h`。先准备持久回调表，按 API 时序注册并检查每步返回值和异步状态。两端 `enable_sle` 就绪后，Server 等服务启动成功再 `sle_set_announce_param`、`sle_set_announce_data`、`sle_start_announce`。实际广播带完整名称 `SF-SEAT-D5-01`，记录地址类型和目标地址别名。Client `sle_set_seek_param`、`sle_start_seek`，校验广播字段长度及完整名称，结合本轮 Server 地址匹配。多目标歧义继续扫描。锁定一个目标后 `sle_stop_seek`，停扫成功再 `sle_connect_remote_device`。名称只用于筛选。
- **建链** · `sle_connection_manager.h` 的 `connect_state_changed_cb` 保存 conn_id、地址与连接代次。`SLE_PAIR_NONE` 先 `sle_pair_remote_device`，等 `pair_complete_cb` 成功。已配对且安全状态就绪时直接进入交换，两条路径仅启动一次。样例 Client 仅在配对完成回调交换，且交换用 client_id 1、发现与读写用 0，须核实并统一有效 ID。`ssapc_exchange_info_req` 成功后记录双方回调的 MTU 和版本。
- **服务** · `sle_ssap_server.h` 的 `ssaps_register_callbacks`、`ssaps_register_server`、`ssaps_add_service_sync`、`ssaps_add_property_sync`、`ssaps_add_descriptor_sync`、`ssaps_start_service` 逐步核对。实验可沿用样例 16 位 service `0xABCD`、property `0x1122`，`sle_uuid_setu2` 设 len=2 并从 uuid[14] 写入小端值，按实际回调核对长度和有效字节。样例只设置读写权限，property 的 `operate_indication`、长度及 descriptor 类型等零初始化字段须补核。按 `sle_ssap_stru.h` 明确读、带响应写、通知操作位，读写权限和属性容量，显式设置 `SSAP_DESCRIPTOR_CLIENT_CONFIGURATION`、读写权限、长度 2。验证禁用 0000、允许通知 0001、指示 0002 的区别，按本次连接重新配置和确认通知。
- **发现与收发** · `ssapc_find_structure` 查主服务，校验 UUID、状态和范围后在该范围按 `SSAP_FIND_TYPE_PROPERTY` 查属性。由 `ssapc_find_property_cbk` 检查 UUID、handle、操作位和描述符列表，完成回调后再发起操作。以属性 handle 和正确 type 区分配置与值。`ssapc_write_req` 带响应写值，等 `write_cfm_cb` 再 `ssapc_read_req`，由 `read_cfm_cb` 比较回显。Server 检查 `need_authorize`、`need_rsp` 及请求状态，应用应答模式下对需答请求用相同 request_id、状态与读值调用 `ssaps_send_response` 一次，避免与栈自动响应重复。写成功缓存限当前连接，读后由任务触发 `ssaps_notify_indicate`，Client 以 `notification_cb` 独立验收。
- **生命周期** · 样例的全局连接、服务缓存仅适合单连接。Server 回调表局部变量、通知发送后立即释放 buffer 的做法须核对复制时点。保留回调表及在途数据至栈确认可释放。拒绝其他连接、迟到回调和越界数据。`sle_disconnect_remote_device` 后双方按断开回调作废连接、在途事务、订阅与客户端发现缓存，Server 复用已注册服务重新广播，Client 自动重扫。重连重新配对判断、交换、发现并订阅。小熊派官方 `sle_uart_client.c:214` 和 `sle_uart_server.c:292` 可参考通知注册及底层返回值传递。保留串口作日志，去掉 UART 透传和字符串假设。

实际修改前先阅读当前 sdkv102 头文件和样例版本，不能从旧 sdkv100 文件复制回调结构体。

## 5. 测试数据格式

双板最小实验使用短二进制帧，避免引入 JSON、动态内存协议或座位业务。逻辑格式如下：

| 字段 | 长度 | 说明 |
| --- | ---: | --- |
| magic | 2 | 固定 0x53 0x46，ASCII SF |
| version | 1 | 固定 0x01 |
| message_type | 1 | 0x01 表示 Central 写入，0x02 表示 Server 通知 |
| sequence | 1 | 从 0x01 开始递增 |
| payload | 0 至 8 | 固定测试字节 |

D5.3 约定写入成功后原样读回，通知另发。测试向量如下。

- Client 写入：53 46 01 01 01 11 22 33 44
- Server 通知：53 46 01 02 01 AA 55
- 重连后写入 `53 46 01 01 02 00 FF 5A A5`，读回同 9 B，通知 `53 46 01 02 02 00 FF 5A A5`

收到的数据必须同时打印十六进制和长度。该格式只用于链路验证，不能直接作为最终座位协议。业务编码见[业务帧与恢复](D5_SLE_COMPATIBILITY.md#业务帧与恢复)。

### Server 和 Client 实施约定

[两端应用](../src/platform/ws63v102/starflash_sle/)共用 frame.c、link.c。Server 名称放在广播主数据的完整名称字段 0x0B，Client 被动扫描时逐段检查长度，匹配后收集 600 ms，同名异址放弃本轮。停扫成功才连接，重扫时重新选取。本轮无设备地址白名单，名称仅作筛选。配对完成或连接自报 PAIRED 后发起 MTU 300、version 1 请求。实际协商值按回调记录。

发现后按 0x1122 属性句柄和 type 2 写 01 00，等确认后按 type 0 写值。0000 为默认禁用，0001 为本次通知，0002 表示指示，主流程只启用通知。服务端读取请求后提交对应通知，客户端独立等待读回和通知，可处理二者交换顺序。首组全部匹配后 Client 主动断开一次。序号从 1 开始，每次完整匹配后加一并按 8 位回绕，奇数用首轮载荷，偶数用第二轮载荷。后续完整匹配后等 1000 ms 发下一轮。Client RST 从 1 重新开始。

采集先分别验证 092 广播和 089 单独扫描，再做两种启动顺序、主动断开、连续传输及两端分别 RST。统计按启动标识、连接代次、方向和序号分段，配对状态以日志为准。write_tx 为尝试，结合 rc、write_cfm、write_rx、read_rx、notify_tx、notify_rx 和 complete 判断结果。read_expected 只表示预期。按同板 ms 做差，记录实际间隔、写确认和完整往返时间。分开统计内容错误、超时、重复、乱序、缺失与截断窗口。UART 抓取缺口单独标注。发现与写读等待 8 s，连接和配对等待 15 s，扫描等待期间每 15 s 报状态。连续失败有重试上限，遇到停机标志保留现场。

## 6. 连接和收发流程

### Server 流程

1. 启动已核对的 Server 固件并观察 SLE enable 回调。
2. 注册 SSAP Server、service、property 和 descriptor。
3. 确认服务启动回调成功后再启动广播，核对设备名和广播状态日志。
4. 等待 Client 连接，记录 conn_id、地址摘要和 pair state。
5. 记录 MTU 变化和服务启动结果。
6. 收到 Client write 后记录固定帧，按请求响应。核对 Client 读回的属性值与 Server 预期一致。
7. 确认通知配置就绪后，使用 notification API 发送对应序号的固定通知，记录返回码和 conn_id。
8. 断开后确认广播重新启动。

### Central/Client 流程

1. 启动 SLE 并开始扫描。
2. 发现目标 Server 后停止扫描并连接。
3. 连接成功后根据配对状态完成配对或复用已有关系，交换 MTU。
4. 查找 primary service 和 property，记录起止句柄、property handle 和 UUID，完成通知配置。
5. 向匹配的 property 发送固定写入帧，等待 write confirmation。
6. 读取 property，打印返回长度和字节。
7. 接收 notification，打印连接 ID、长度、十六进制内容和序号。
8. 主动断开后观察两端连接回调，再次扫描并重连。重复属性发现、读写与通知，使用新序号。

连接 ID、地址、handle、MTU、状态码和断开原因必须从实际串口日志抄录，不能使用示例中的固定值。

## 7. 日志观测和记录表

WSL2 本次未见 `/dev/ttyS5`、`/dev/ttyS6` 或 `/dev/ttyUSB*`。采用 [076](experiments/076_bearpi_factory_serial/EXPERIMENT.md) Windows PowerShell 5.1 + `SerialPort` 路径。先枚举 GetPortNames 与 PnP，再分别开两个独立进程，COM6/client 与 COM7/server 各自保存 raw、timing.csv、控制台、命令、版本和 SHA-256。按各板配置确认 115200 8N1、无流控、DTR/RTS 关。使用同一主机 UTC 时间与进程单调计时、块偏移和长度，记录两进程起点及各次 RST 标记，分别先后复位核对唯一固件标识。独立刷盘和 finally 关闭，异常时另一端继续记录。

写入前仅关闭目标进程并核实工具独占，用户操作完成且工具释放即新建分段采集。按实验轮次、连接代次、方向、操作、序号、长度、十六进制逐条匹配，业务增加 session_id。主机时间用于排序，跨板 conn_id 可不同，读块间隔不能当单向空口延迟。逐板记录以下字段。

- 时间戳或日志行序号
- 板卡角色和固件文件名
- SDK 树、target 和 Kconfig 配置
- SLE enable 状态码
- 广播或扫描状态
- conn_id 和地址摘要
- pair state、MTU、service handle、property handle
- write/read/notification 的长度、序号和十六进制内容
- 断开原因和重连时间

正式构建、下载、启动和通信测试分别编号，在 `docs/experiments/<编号>_<名称>/EXPERIMENT.md` 与[实验总表](EXPERIMENT_LOG.md)记录方法、版本、命令、结果和限制。原始串口、工具日志和清单存入 `.local/experiments/` 同编号目录。公开记录用板卡别名、相对路径和脱敏摘要。双端按会话、方向、序号和内容对照，连接 ID 与时钟按各端独立记录。

### 2026-12-31 实板结果

[092 Server 02](experiments/092_sle_server_ops/EXPERIMENT.md) 和 [109 Client 04](experiments/109_sle_client_rebuild/EXPERIMENT.md) 为验收组合。断电隔离 EXB、OLED、SSL 和 FSR，板间无线。原件及两份校验清单在本树 .local/experiments 和主树 .local/backups/20261231-seat-sle 的同编号目录。公开表只列脱敏结果，时长按同一板的 ms 差计算。

| 场景 | 小熊派 COM7 | HH-D01 COM6 | 结果与证据 |
| --- | --- | --- | --- |
| 独立启动 | 209 ms 广播成功 | 187 ms 扫描成功，目标断电时无匹配 | [094](experiments/094_sle_server_boot/EXPERIMENT.md)、[111](experiments/111_sle_client_only/EXPERIMENT.md) |
| Client 先运行 | USB 复接后接受连接，首段启动输出未捕获 | 已扫描约 40 s，匹配名称后连接 | [112](experiments/112_sle_client_first/EXPERIMENT.md) 27/27，Server 有一次 0x1C 短断开 |
| Server 先运行，HH 复位 | 断开 0x07 后 760 ms 重播，1500 ms 接受连接 | 认证、配对成功，查询为 3，6081 ms 完成首组 | [114](experiments/114_sle_client_recovery/EXPERIMENT.md) 22/22 |
| 服务和属性 | Server ID 1，MTU 300、版本 1 | 注册 ID 1，回调 ID 0，主服务 ABCD 范围 1–2，属性 1122 句柄 2，UUID 长度均 2 | ops 0x0D，按发现结果每次重写 CCCD 01 00 |
| 写、读、通知 | 普通权限回调 rsp=0、auth=0，栈应答，读请求后应用主动通知 | 值写确认 type 0，读回 h=0 限单一在途读，通知 h=2 独立验收 | [114 两个向量](experiments/114_sle_client_recovery/EXPERIMENT.md) 全字节匹配，含 00 和 FF |
| 主动断开 | 收到 0x10，760 ms 后重播 | 本端 0x11 后 1680 ms 重连，2025 ms 完成第二组 | 114 重做 MTU、发现和订阅 |
| 小熊派通信中 RST | 重新广播并接受新连接 | 断开 0x07 后各经历一次配对拒绝，自动停启 SLE、补注册、重新发现并订阅，重发未完成的 39 | [113](experiments/113_sle_server_recovery/EXPERIMENT.md) 3785 ms，恢复段 23/23。[115](experiments/115_sle_server_repeat/EXPERIMENT.md) 4125 ms，19/19 |
| 连续通信 242 s | 217 次接收写、读请求与通知提交 | 217 次写确认、读回及通知，序号 73–255、0–33 | [116](experiments/116_sle_continuous/EXPERIMENT.md) 217/217，间隔均值 1112.403 ms，整组均值 70.452 ms |

[091 属性拒绝](experiments/091_sle_server_boot/EXPERIMENT.md)、[097 读句柄](experiments/097_sle_client_first/EXPERIMENT.md)、[102 配对拒绝](experiments/102_sle_server_rst/EXPERIMENT.md)、[107 MTU 超时](experiments/107_sle_server_rst_retest/EXPERIMENT.md) 分别保留失败证据。[兼容性记录](D5_SLE_COMPATIBILITY.md#双板实测与重连边界)给出补注册的库版本依赖。实测起始 pair=1，未观察到重启后直接报告 PAIRED。多目标过滤、PAIRED 直入和畸形数据用主机桩验证。未实测指示模式、多节点或配对存储寿命。

### D5.4 共存复测条件

[118 独立采集](experiments/118_bearpi_fsr_build/EXPERIMENT.md) 与 [120–127 实测](EXPERIMENT_LOG.md) 通过后使用 [129 共存版](experiments/129_bearpi_fsr_sle_build/EXPERIMENT.md)，保留 HH 109、广播名、服务、属性和固定帧。共用 109 的 link.c 和 link.h，[092 快照差异](experiments/117_bearpi_fsr_host/EXPERIMENT.md#归档复核)有记录。双串口同步只读。下载前断电隔离 FSR，先验空脚、再断电复接，载荷仅在本地判定。

| 双口实验 | 输入和动作 | 固定帧及恢复结果 |
| --- | --- | --- |
| [131](experiments/131_bearpi_fsr_sle_open/EXPERIMENT.md) → [133](experiments/133_bearpi_fsr_sle_hh_reset/EXPERIMENT.md) | 空脚，小熊派 RST，HH 从 gen=8 断开 | 49 组完成，65 在途。十次拒绝后达重试上限，HH RST 后 26/26 |
| [134](experiments/134_bearpi_fsr_sle_retry/EXPERIMENT.md) | 空脚，小熊派 RST | 一次拒绝，3926 ms 完成重发 49，恢复段 22/22 |
| [135](experiments/135_bearpi_fsr_sle_continuous/EXPERIMENT.md) | 接片，按放两轮，保持低 13.571 和 5.770 s | 143.58 s，129/129，写确认均值 21.605 ms，整组 72.233 ms。7090 个样本，无新增失效，首条健康统计已累计一次失效，原因未捕获 |
| [136](experiments/136_bearpi_fsr_sle_wired_reset/EXPERIMENT.md) | 接片松手，小熊派 RST | 一次拒绝，3736 ms 完成重发 29，恢复段 28/28 |
| [137](experiments/137_bearpi_fsr_sle_gen8/EXPERIMENT.md) → [138](experiments/138_bearpi_fsr_sle_restore/EXPERIMENT.md) | 接片松手，小熊派 RST，HH 从 gen=8 断开 | 7 组完成，96 在途。十次拒绝后达上限，HH RST 后 30/30 |

与 113、115 的 3785、4125 ms 同口径，计时从 HH 断开回调到首组完成。116 连续段 217/217、整组 70.452 ms。131–138 四次小熊派 RST 均恢复采样及广播，两次自动恢复通信，两次需复位 HH。

**Q-004 同一 HH 启动内的对照**

| 双口实验 | 小熊派启动块间隔 | HH 原连接代次与恢复 |
| --- | --- | --- |
| [139](experiments/139_sle_consecutive_resets/EXPERIMENT.md) → [140](experiments/140_sle_client_recovery/EXPERIMENT.md) | 18.321 s | gen=2 经 3780 ms 恢复，gen=4 断开后十次配对拒绝，仅复位 HH 后 21/21 |
| [141](experiments/141_sle_spaced_resets/EXPERIMENT.md) | 72.172、71.467、103.825 s | gen=2、4、6、8 各拒绝一次，停启后依次用 3775、3796、3885、3736 ms 恢复。完整组 4+58+57+86+55 均匹配 |

131–141 共十次受控小熊派 RST，十次恢复采样和广播，七次自动恢复通信。三次达到重试上限前，HH 都已完成一次停启，后续配对回调持续返回 0x8000600F，未到 MTU 与服务发现。gen=4、8 各有成功与失败，单凭代次或间隔无法预测。未见 GP10 配置丢失或固定帧错配。

109 出现 `retry limit, RST required` 时，保留双口记录，小熊派保持运行，用户短按一次 HH RST。复核配对、服务发现、订阅和新固定帧，见 133、138、140。此路径只验证通信恢复，管理端重启后的业务上下文需单独验证。

## 8. 成功判据

SLE 双板最小验证只有在以下证据齐全时才标记通过：

1. 两块独立 WS63 的板型、角色、各自 SDK 版本、配置和固件哈希可追溯，符合用户选定路线。
2. Client 能发现并连接 Server，日志含 conn_id 和配对结果。
3. Client 完成 service/property 发现，日志含 handle 和 UUID 长度。
4. Client 的固定写入帧在 Server 回调中以相同长度和内容出现，写确认成功，读回内容符合事先约定。
5. Server 的固定 notification 帧在 Client notification callback 中以相同长度和内容出现。
6. 至少完成一次主动断开和一次重连，记录原因和重连日志。新会话重做读写和通知，覆盖含 `00` 的第二轮数据。
7. 没有把旧 SDK 日志、单板日志或模拟输出混入结果。

延迟、收包率、最大连接数和稳定运行时间不在这个最小验证中预先承诺，后续按真实实验测量。

## 9. 失败排查顺序

1. 先确认两块板、固件和串口对应关系。
2. 按选定路线比对两端 SDK 版本、target、Kconfig、链接库和实际角色。
3. 确认 Server 固件广播，Client 是否实际进入扫描回调。
4. 检查 SLE enable、连接状态码、pair state 和断开原因。
5. 检查 service/property 发现的 UUID 长度、handle 范围和状态码。
6. 检查 Client 是否登记 notification callback，Server 是否真的调用 notification API。
7. 检查 MTU、数据长度和 property 权限，不先修改协议栈。
8. 检查回调是否阻塞、是否使用了错误版本的头文件或库。
9. 最后才检查天线、供电、距离、复位和板卡硬件异常。

每次排查只改变一个变量，保留失败日志和固件哈希。

## 10. 业务联动与断线验收

### 共用约束

- 第 8 节通过后按[业务帧与恢复](D5_SLE_COMPATIBILITY.md#业务帧与恢复)验证容量、会话、时钟、队列和采样失效。
- 连接后识别对端并同步完整快照，再接收增量。按会话和序号去重，覆盖乱序、回绕、复位后序号重启和旧会话迟到包。重连时清理待发送的过期动作，重发快照，避免重复执行业务动作。
- 保留 HH-D01 的 `Seat_Manager_Task` 为唯一业务状态写入者。USER 短按沿用已有业务规则，OLED 和 SSL 读取同一快照。按 D-024 回归预约 30 秒、暂离 20 秒，失联期间原截止时间继续走。通信心跳周期、样本有效期及重连间隔须根据两端实测时序确认。

### 远端检测节点接入

1. 先按[小熊派硬件核验](HARDWARE_BUDGET.md#bearpi-pico-h3863-reva01)独立测采样和失效。通过后小熊派按期发送新样本并及时通知变化，HH-D01 下发快照请求。每个座位仅接收选定数据源，远端构建排除本地 FSR 与模拟生产者。
2. 以本树 [sf_event.h](../src/common/sf_event.h) 为接口参考。接收任务将待定、新鲜分类、失效分别转成 `SF_EVENT_LOAD_PENDING`、`SF_EVENT_SAMPLE`、`SF_EVENT_DATA_LOST`。传输序号独立于管理端消费序号。两板时钟起点不同，按接收端单调时钟结合样本年龄、传输和排队时间核验 `measured_ms`。不能证明新鲜时按过期处理。
3. 回归空载、预约、签到后有载、暂离返回、到期和异常确认。分开注入断链、仍有心跳但采集停止、重复帧和节点重启。心跳只证明通信活性。失联或样本过期优先进入 `OFFLINE`，保留上下文并暂停释放。重连后先收新会话快照和新鲜样本，重建稳定窗口再按预约和时限判定。

### 答辩彩排与验收

| 操作 | HH-D01 预期表现 | 双端取证 |
| --- | --- | --- |
| 管理端先启动，再启动小熊派。另测反向顺序 | 无有效数据时 `OFFLINE`，收到快照且稳定空载、无预约后 `FREE` | 上线、快照、采样序号、首次有效时间 |
| USER 预约、签到，30 秒内在小熊派侧稳定手按 | `RESERVED`，签到后等待稳定有载，再进入 `OCCUPIED` | 按键事件、远端采样、接收与状态变化、屏幕和灯色 |
| USER 申请暂离，松手至稳定空载，在 20 秒内重新稳定按住 | `TEMP_LEAVE` 后恢复 `OCCUPIED` | 先空载再有载的顺序和原截止时间 |
| 未申请暂离即稳定松手 | `ABNORMAL`，稳定空载后按键确认解除 | 异常原因、确认事件和恢复状态 |
| 从有效状态断开小熊派，另测心跳继续但采样停滞 | `OFFLINE`，保留上下文，禁止因失联释放座位 | 断连原因或过期时间、屏幕和灯色、旧帧拒绝记录 |
| 重新上电，或在同一连接恢复采样 | 断链重连先请求完整快照。同一连接停采恢复时先确认新样本。重建窗口后结合原预约与截止时间判定 | 对照会话、序号、样本年龄和恢复原因 |

固定帧、远端采集、业务联动和离线恢复分别登记结果。彩排前若仍缺单项证据，按第 1 节准备 069 单板演示，双板按实际完成项展示。数字手按只反映载荷响应，[125](experiments/125_bearpi_fsr_disconnect/EXPERIMENT.md) 已验证开路与松手同高。
