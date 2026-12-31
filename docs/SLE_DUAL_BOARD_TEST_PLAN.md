# SLE 双板最小验证计划

2026-12-31 更新。HH-D01 和 BearPi-Pico H3863 RevA01 均已到手，跨板型 SLE 互通待实测。下文为 sdkv102 样例路线，小熊派 SDK 和恢复方案待独立核对。固定帧链路验证不依赖 FSR 分压器材，见[当前交接](ROADMAP.md#当前交接)。

## 1. 验证目标

用两块兼容 WS63 板完成最小 Central/Server 链路，证明 sdkv102 的 SLE UUID Client/Server 样例可以在实际板卡上完成发现、配对、服务发现、写入、通知、断开和重连。该验证不接入座位状态机，不使用 FSR/NFC，也不宣称多节点能力已经成立。

成功后再把 SLE 回调封装为 SeatEvent。失败时先修复 SDK 配置和链路问题，不能用模拟日志替代双板证据。

## 2. 官方样例和构建目标

### 官方样例

- Server：device/soc/hisilicon/ws63v100/sdkv102/application/samples/bt/sle/sle_uuid_server
- Central/Client：device/soc/hisilicon/ws63v100/sdkv102/application/samples/bt/sle/sle_uuid_client
- 公共配置：sdkv102/application/samples/Kconfig、其下 bt/Kconfig 和 bt/sle/Kconfig
- 相关头文件：sdkv102/include/middleware/services/bts/sle/sle_ssap_client.h 和 sle_ssap_server.h

Kconfig 层级已经确认以下开关名称：

- CONFIG_ENABLE_BT_SAMPLE
- CONFIG_SAMPLE_SUPPORT_SLE_SAMPLE
- CONFIG_SAMPLE_SUPPORT_SLE_UUID_SERVER_SAMPLE
- CONFIG_SAMPLE_SUPPORT_SLE_UUID_CLIENT_SAMPLE

两块板使用同一个 sdkv102 基线和同一个 ws63-liteos-app target，但分别启用 Server 或 Client 样例。不能在同一固件中同时依赖两个角色来证明双端通信。

### 构建目标

sdkv102 原生验证目标为 ws63-liteos-app。配置完成后，执行阶段命令候选如下：

    cd ~/near_link_sdk/device/soc/hisilicon/ws63v100/sdkv102
    python3 build.py -c ws63-liteos-app

每个角色分别保存构建日志、配置文件、ELF、MAP 和 FWPkg。当前不执行命令。

## 3. 设备角色和准备条件

| 设备 | 角色 | 固件配置 | 日志重点 |
| --- | --- | --- | --- |
| 板 A | Server | UUID Server sample | SLE enable、服务注册、广播、连接、写入回调、notification 返回值 |
| 板 B | Central/Client | UUID Client sample | 扫描、连接、配对、MTU、服务发现、property 发现、写入确认、notification 回调 |

开始前需要确认：

1. 两块板是独立的 WS63 主控板，型号和固件接口兼容。
2. 两块板都能被同一烧录工具识别，且烧录包与板卡型号匹配。
3. 每块板的串口设备和物理位置可区分。
4. 分别核实两板端口。下载候选速率 921600，控制台先核对 115200、8N1，另有 UART1 日志速率 921600，实际映射以单板验证为准。
5. 板间没有额外的 UART、GPIO 或 Wi-Fi 依赖，SLE 空口是唯一通信链路。

两块板分别核对启动和串口记录，再实测双板收发。HH-D01 的 069 整插固件用作单板回归基线。

## 4. 最小代码修改范围

本验证只允许在业务工作副本或经过确认的 SDK 集成副本中修改以下样例文件，SDK 原始树保持不变：

- sle_uuid_server/src/sle_uuid_server.c
- sle_uuid_server/src/sle_server_adv.c，仅在需要修改广播名称时
- sle_uuid_client/src/sle_uuid_client.c
- 对应样例的 Kconfig 配置或独立配置文件

不修改 SLE 头文件、协议栈、驱动和公共库。最小修改内容如下：

1. 保留官方服务注册、发现、配对、MTU 交换和 property 发现流程。
2. Server 保留已有 notification helper，在连接建立后由轻量任务或明确的测试触发点发送固定测试帧。
3. Client 在 ssapc_callbacks_t 中登记 notification callback，打印长度、连接 ID、序号和每个字节。当前官方 Client 样例只登记发现、写入和读取回调，notification callback 需要按头文件确认字段后添加。
4. Client 保留服务发现完成后的写入请求，写入固定测试帧。
5. Server 的写入回调打印 request_id、handle、length 和 value，并按头文件要求发送响应。回调指针只在回调上下文内读取或复制。
6. 回调不阻塞，不直接执行状态机，不调用可能长时间等待的队列操作。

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

第一轮可以使用：

- Client 写入：53 46 01 01 01 11 22 33 44
- Server 通知：53 46 01 02 01 AA 55
- 第二轮序号改为 02，payload 改为 00 FF 5A A5

收到的数据必须同时打印十六进制和长度。该格式只用于链路验证，不能直接作为最终座位协议。最终业务帧按 COURSE_PROJECT_SPEC.md 的版本化字段实现。

## 6. 连接和收发流程

### Server 流程

1. 启动 sdkv102 固件并观察 SLE enable 回调。
2. 注册 SSAP Server、service、property 和 descriptor。
3. 启动广播，确认设备名和广播状态日志。
4. 等待 Client 连接，记录 conn_id、地址摘要和 pair state。
5. 记录 MTU 变化和服务启动结果。
6. 收到 Client write 后打印固定帧，发送 write response。
7. 使用官方 notification API 发送固定通知，记录返回码和 conn_id。
8. 断开后确认广播重新启动。

### Central/Client 流程

1. 启动 SLE 并开始扫描。
2. 发现 Server 后停止扫描并连接。
3. 连接成功后完成配对和 MTU 交换。
4. 查找 primary service 和 property，记录 start handle、end handle、property handle 和 UUID 长度。
5. 发送固定写入帧，等待 write confirmation。
6. 读取 property，打印返回长度和字节。
7. 接收 notification，打印连接 ID、长度、十六进制内容和序号。
8. 断开后观察连接回调，再次扫描并重连。

连接 ID、地址、handle、MTU、状态码和断开原因必须从实际串口日志抄录，不能使用示例中的固定值。

## 7. 日志观测和记录表

两块板同时打开串口记录，日志至少包含以下字段：

- 时间戳或日志行序号
- 板卡角色和固件文件名
- SDK 树、target 和 Kconfig 配置
- SLE enable 状态码
- 广播或扫描状态
- conn_id 和地址摘要
- pair state、MTU、service handle、property handle
- write/read/notification 的长度、序号和十六进制内容
- 断开原因和重连时间

建议记录表：

| 轮次 | Server 日志 | Client 日志 | 结果 |
| --- | --- | --- | --- |
| 启动 |  |  |  |
| 发现 |  |  |  |
| 连接/配对 |  |  |  |
| MTU/服务发现 |  |  |  |
| Client 写入 |  |  |  |
| Server 通知 |  |  |  |
| 断开 |  |  |  |
| 重连 |  |  |  |

## 8. 成功判据

SLE 双板最小验证只有在以下证据齐全时才标记通过：

1. 两块独立 WS63 均使用 sdkv102 生成的固件，角色配置可追溯。
2. Client 能发现并连接 Server，日志含 conn_id 和配对结果。
3. Client 完成 service/property 发现，日志含 handle 和 UUID 长度。
4. Client 的固定写入帧在 Server 回调中以相同长度和内容出现。
5. Server 的固定 notification 帧在 Client notification callback 中以相同长度和内容出现。
6. 至少完成一次主动断开和一次重连，断开原因和重连日志可复核。
7. 没有把旧 SDK 日志、单板日志或模拟输出混入结果。

延迟、收包率、最大连接数和稳定运行时间不在这个最小验证中预先承诺，后续按真实实验测量。

## 9. 失败排查顺序

1. 先确认两块板、固件和串口对应关系。
2. 确认两边都是 sdkv102，检查 SDK_VERSION、target 和 Kconfig。
3. 确认 Server 固件广播，Client 是否实际进入扫描回调。
4. 检查 SLE enable、连接状态码、pair state 和断开原因。
5. 检查 service/property 发现的 UUID 长度、handle 范围和状态码。
6. 检查 Client 是否登记 notification callback，Server 是否真的调用 notification API。
7. 检查 MTU、数据长度和 property 权限，不先修改协议栈。
8. 检查回调是否阻塞、是否使用了错误版本的头文件或库。
9. 最后才检查天线、供电、距离、复位和板卡硬件异常。

每次排查只改变一个变量，保留失败日志和固件哈希。

## 10. 与座位业务的边界

单板先通过本地队列验证状态机。双板最小验证通过后再接入 SLE 业务，需增加：

- protocol_version、node_id、seat_id、sequence_number 和 uptime_ms。
- 心跳、数据过期、OFFLINE、重复包和重连状态快照。
- SLE 回调到 SeatEvent 消息队列的复制边界。
- Central 侧唯一状态写入者 Seat_Manager_Task。

本计划不验证预约、NFC、FSR 或真人占用判别，也不把 UUID 样例的单连接变量改写成多节点连接表。

