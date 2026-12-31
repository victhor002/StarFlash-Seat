# 星闪联座课程作业 V1.0 技术规格

更新时间：2026-12-31
规格状态：D4.1 已完成四轮实屏联调，D4.2 六态灯色实板通过
适用范围：先用一块 WS63 实现一个逻辑座位，取得第二块板后验证分布式部署

## 1. 目标与边界

课程作业 1 月 9 日提交并答辩。V1.0 用一块 WS63 实现载荷采集、按键预约与签到、六态管理和本地反馈。用户确认双端 SLE 非课程必需，五项知识点按业务需要尽量采用。NFC 与双板 SLE 扩展分别取证。

V1.0 不依赖云平台、手机 App、复杂 Web 前端、机器学习算法或大规模多节点组网。后续竞赛和毕业设计功能分别记录在 `docs/ROADMAP.md`，不作为本阶段交付条件。

本文使用以下标记：

| 标记 | 含义 |
| --- | --- |
| 必须完成 | 项目确定的课程核心目标。遇到阻塞时记录缺口和影响，范围调整需用户确认 |
| 按需采用 | 有明确用途时尽量体现，采用后需提供证据 |
| 后续扩展 | 条件具备后单独验证，课程单板验收不依赖此项 |
| 可选 | 只在时间和硬件允许时加入，不影响 V1.0 最小闭环 |

## 2. 总体架构

```mermaid
flowchart LR
    FSR[FSR 手按] --> GPIO[数字采集]
    GPIO --> DEC[滤波与时间窗口判别]
    ADC[分压与 ADC 待电测] -. 备选输入 .-> DEC
    DEC -->|当前单板| QG[管理端事件队列]
    DEC -. 双板扩展 .-> QN[节点事件队列]
    QN --> SLE_S[WS63 SLE Server]
    SLE_S <-->|SLE SSAP| SLE_C[管理端 SLE Central/Client]
    KEY[按键预约与签到] --> QG
    NFC[NFC] -. 后续扩展 .-> QG
    SLE_C --> QG
    QG --> SM[Seat_Manager_Task]
    SM --> SNAP[状态快照]
    SNAP --> OLED[OLED]
    SNAP --> LED[SSL 红黄绿指示灯]
```

单板时检测任务直接向管理端事件队列投递，检测与管理共用一块板。双板时改用 SLE Central/Client 与 SLE Server 的星形链路，管理端只从该座位选定的数据源接收事件。SLE Mesh 和多节点连接不属于 V1.0 前置条件，连接数以实际配置和测试为准。

## 3. 双板部署时的端侧职责

### 3.1 管理网关

管理网关使用一块独立 WS63，规划角色为 SLE Central/Client。职责如下：

- 发现、配对、连接和断开座位节点。
- 接收传感器事件、节点心跳和完整状态快照。
- 维护预约记录和本地匿名签到标识。
- 由 `Seat_Manager_Task` 作为座位状态唯一写入者。
- 用 OLED 显示状态、原因和倒计时，用 SSL 红黄绿灯指示座位可用性。
- 记录最近序号、最近有效时间和节点连接状态。

### 3.2 座位检测节点

座位检测节点使用另一块独立 WS63，规划角色为 SLE Server。职责如下：

- 采集 FSR 分压的未滤波读数，记录采样时间、单位和有效性。
- 进行均值或中值滤波、阈值迟滞和连续样本确认。
- 生成载荷变化事件，附带 `node_id`、`seat_id`、序号和本地运行时间。
- 维护本地连接状态，必要时发送心跳和重连后的完整状态。
- 不在节点端宣称“真人识别”，只上报压力和可选活动信号。

## 4. 功能优先级与完成条件

| 功能 | V1.0 优先级 | 当前证据 | 完成条件 |
| --- | --- | --- | --- |
| FSR402B 分压和 ADC 采集 | 必须完成 | V154 手动采样固定返回 0，计划验证自动扫描。分压、独立通道和传感器参数待核实 | 核实原理图和输入范围，保存空载及不同载荷的未滤波读数、单位、有效性和时间戳 |
| 传感器滤波和时间窗口 | 必须完成 | D1 已验证分类后的连续样本窗口与过期处理，FSR 滤波、迟滞与标定待测 | 连续样本、迟滞和超时事件可以从日志复核 |
| NFC 签到或座位绑定 | 后续扩展 | 参考图 U1 为 FM11NC08I 通道芯片，主动读卡能力和驱动待核实 | 明确对端，实测匿名交互、签到事件和显示 |
| 按键预约与签到 | 必须完成 | [019 板载 USER](experiments/019_button_confirm/EXPERIMENT.md) 独立验证通过，[032 事件流](experiments/032_seat_flow/EXPERIMENT.md) 主机模拟通过，[035](experiments/035_seat_serial/EXPERIMENT.md) 实板预约、签到与暂离已验证 | 按键完成预约、签到和暂离流程，记录消抖与事件处理 |
| OLED 信息显示 | 必须完成 | [052](experiments/052_seat_oled_live/EXPERIMENT.md) 已确认五种在线画面和两种倒计时，[065](experiments/065_seat_led_stale/EXPERIMENT.md) 有 OFFLINE 写屏记录，待目视 | 复核六态画面、倒计时与操作提示 |
| SSL 三色静默指示 | 必须完成 | [063](experiments/063_seat_led_live/EXPERIMENT.md) 联调和 [065](experiments/065_seat_led_stale/EXPERIMENT.md) 过期熄灯通过 | 按[六态映射](#74-图书馆静默反馈)核对灯色、异常慢闪、失效熄灯和全程静默 |
| LED 亮度调节 | 可选 | 待核实各路 PWM 通道及复用 | 如采用，记录占空比、观感及对采样和显示的影响 |
| SLE 双端通信 | 后续扩展 | sdkv102 提供 UUID Client/Server 样例及 SSAP API，第二块板暂缺 | 两块兼容 WS63 完成发现、配对、收发、断开、重连和快照恢复 |
| 座位预约与状态管理 | 必须完成 | [031 六态主机验证](experiments/031_seat_host/EXPERIMENT.md) 通过，[035 单板模拟载荷](experiments/035_seat_serial/EXPERIMENT.md) 验证六态及串口反馈 | 管理端能处理预约、签到、暂离、异常和离线事件并显示结果 |
| 定时器、信号量、消息队列、互斥锁 | 按需采用 | [D2 四任务](TECHNICAL_PLAN.md#d2-单板任务与事件流)已采用四种机制，[033](experiments/033_seat_build/EXPERIMENT.md) 核验链接，[035](experiments/035_seat_serial/EXPERIMENT.md) 记录运行结果 | 记录实际采用的机制、业务理由、代码位置和运行日志或测试证据 |
| PIR 活动辅助 | 可选 | 套件含 PIR 说明，接口和安装条件未确认 | 只有完成接口、电压和时间窗口验证后才能加入，不作为真人判断依据 |
| 多节点扩展 | 后续扩展 | 连接模型存在，数量未验证 | V2.0 实测 |

## 5. 硬件模块与引脚规划

下表中的“参考值”来自 sdkv102 头文件或套件参考工程，不能替代开发板原理图。接线前必须记录板卡型号、底板版本、电压和 pin mux。

| 模块 | 计划位置 | 参考接口或引脚 | 确认状态与使用限制 |
| --- | --- | --- | --- |
| FSR402B | 检测侧 | [数字手按](experiments/046_seat_real_press/EXPERIMENT.md)五线版用 GPIO10，整插版用 GPIO02，普通上拉，另一脚接 GND | ADC3 分压预案需[独立电测](D3_FSR_HARDWARE.md) |
| OLED SSD1306 | 管理网关 | I2C1，GPIO15/16，7-bit `0x3C` | [四线设计](HARDWARE_BUDGET.md#oled-独立显示)已实测刷新，实装选阻和上拉未测 |
| NFC 参考板 FM11NC08I | 管理侧 | I²C 从机默认 7 位地址 `0x57`，可配置 | 核对实际地址、CSN、IRQ、总线和对端，见[资料指南](REFERENCE_GUIDE.md) |
| SSL LED/GPIO | 管理网关 | [两版接线与复用检查](HARDWARE_BUDGET.md#d42-静默三色指示) | [062 五线](experiments/062_seat_led_polarity/EXPERIMENT.md) BEEP 留空，[073 整插](experiments/073_seat_slot_lights/EXPERIMENT.md) BEEP 下拉静默。三色高有效与互斥通过 |
| PIR | 座位检测节点，可选 | 未指定 | 只有接口、电压、输出类型和安装位置确认后再规划 |
| 调试串口 | 两端 | 目标配置 console 为 115200 | 以实际板卡串口和烧录工具为准，保存完整日志 |

先让 FSR 分压电路与 ADC 断开，核实供电、阻值边界与允许输入，再用万用表测量空载和受压时的分压点。确认安全后接入 ADC。压力值只代表载荷证据，不换算人体重量。

## 6. SLE 双端协议初稿

双板条件满足后，先采用 sdkv102 的 UUID Client/Server 和 SSAP property 机制。传输方向约定如下：

- Server 到 Central 使用 notification 或 indication 上报传感器、状态和心跳。
- Central 到 Server 使用 write 请求发送预约动作、测试指令或时间同步。
- 连接建立后先完成服务发现和 MTU 交换，再处理业务帧。
- 每个节点保存 `node_id`、连接 ID、最近序号、最近心跳时间和最后完整状态。

逻辑帧使用小端字段，最终序列化方式以实际 SSAP API 和 MTU 验证为准。

| 字段 | 类型 | 说明 |
| --- | --- | --- |
| `magic` | 2 bytes | 固定线序 `53 46`（ASCII SF），按字节比较 |
| `protocol_version` | `uint8_t` | 初稿为 `1` |
| `message_type` | `uint8_t` | `HELLO`、`HEARTBEAT`、`SENSOR_UPDATE`、`STATE_SNAPSHOT`、`COMMAND`、`ACK` |
| `node_id` | `uint8_t` | 节点编号 |
| `seat_id` | `uint8_t` | 座位编号 |
| `sequence` | `uint32_t` | 节点单调递增序号，重连不覆盖新状态 |
| `uptime_ms` | `uint32_t` | 节点本地运行时间 |
| `pressure_raw` | `uint16_t` | 未滤波读数。冻结协议前统一量纲与有效性表示，区分电压和 ADC 码值 |
| `pressure_level` | `uint8_t` | `LOW`、`STABLE`、`HIGH` 等离散等级 |
| `aux_flags` | `uint8_t` | 可选 PIR 或传感器标志 |
| `reported_state` | `uint8_t` | 节点观察状态，不能直接越权写入管理端状态 |
| `reason` | `uint8_t` | 事件原因 |
| `payload_len` | `uint16_t` | 附加数据长度 |
| `payload` | bytes | 仅在需要时使用 |

最小链路实验的短帧以[双板计划第 5 节](SLE_DUAL_BOARD_TEST_PLAN.md)为准。上述业务帧按字段紧凑编码的固定部分为 22 字节，接入前核对实际可用 SSAP 载荷、长度与序号回绕。重启后先同步新会话快照，再接受增量更新。具体 UUID、property handle 和回调字段以头文件和样例为准。

## 7. 座位状态机

### 7.1 状态定义

- `FREE`：没有有效预约，最近数据有效且持续无载荷。
- `RESERVED`：预约已创建，等待签到或到场确认。
- `OCCUPIED`：签到或暂离返回授权有效，且载荷在时间窗口内稳定。
- `TEMP_LEAVE`：用户申请暂离，保留座位并进入计时。
- `ABNORMAL`：持续载荷、预约和签到上下文不一致，等待人工或业务确认。
- `OFFLINE`：启动尚无有效样本、单板采样过期、节点失联或远端数据过期。保留最后有效状态和时间，暂停释放座位。

### 7.2 转换条件

```text
FREE --预约成功--> RESERVED
RESERVED --按键签到有效且载荷稳定--> OCCUPIED
RESERVED --预约到期且数据新鲜、持续无载荷--> FREE
OCCUPIED --用户申请暂离--> TEMP_LEAVE
OCCUPIED --未申请暂离且稳定空载--> ABNORMAL
TEMP_LEAVE --期内先稳定空载再稳定有载--> OCCUPIED
TEMP_LEAVE --到期且数据新鲜、稳定空载--> FREE
ABNORMAL --稳定空载后按键确认、仍有有效预约--> RESERVED
ABNORMAL --稳定空载后按键确认、无有效预约--> FREE
RESERVED/TEMP_LEAVE --到期仍有持续载荷且无有效授权--> ABNORMAL
FREE/RESERVED --持续载荷且无有效授权--> ABNORMAL
任一在线状态 --断链或数据超时--> OFFLINE
OFFLINE --单板恢复新鲜采样或双板重连并同步完整快照--> 按当前预约、载荷和时限重新判定
```

失联或数据过期优先于预约、暂离到期。处理超时事件时复核当前预约标识和截止时间，丢弃旧事件。状态机使用连续样本、滤波结果、预约上下文和签到事件。FSR、PIR 或 NFC 都不能单独证明真人身份。

### 7.3 D1 课程演示规则

[D-024](DECISIONS_AND_OPEN_QUESTIONS.md) 已确认以下规则。调用者在 `SeatConfig` 中设置 `reservation_ms=30000`、`leave_ms=20000`、`auto_leave_on_empty=false` 和 `auto_clear_on_empty=false`。[实验 031](experiments/031_seat_host/EXPERIMENT.md) 中的 3 个连续同类样本、3000 ms 过期时间须随实际采样周期和 FSR 标定复核。

- 预约 30 秒。先预约再签到，签到保留原截止时间，等待稳定有载。先稳定有载且尚未签到会触发异常。重复预约或签到不续时。
- 暂离 20 秒。申请后先观察到稳定空载，再于期内稳定有载才算返回。未申请暂离就稳定空载，进入 `ABNORMAL` 并结束占用。
- 截止时刻已算到期。新鲜稳定空载释放，稳定有载转异常。采样切换中暂缓结算，采样过期或显式失效优先进入离线。离线保留上下文，原截止时间继续走，恢复时重建窗口再判定。
- 异常须在稳定空载后按键确认解除。若仍有有效预约，恢复原预约并等待签到。预约已到期或无预约则回空闲。持续有载时拒绝解除。

### 7.4 图书馆静默反馈

按 [D-040](DECISIONS_AND_OPEN_QUESTIONS.md)，读者远看灯色，近看 OLED 的文字、倒计时和操作提示。上电、预约到期、暂离到期、异常及恢复全程静默。三色指 SSL 板的三颗独立指示灯。

| 快照状态 | SSL 指示 | OLED 说明 |
| --- | --- | --- |
| `FREE` | 绿灯常亮 | 空闲，可预约 |
| `RESERVED` | 黄灯常亮 | 已预约，显示签到或等待载荷提示及剩余时间 |
| `OCCUPIED` | 红灯常亮 | 使用中 |
| `TEMP_LEAVE` | 黄灯常亮 | 暂离，显示剩余时间 |
| `ABNORMAL` | 红灯慢闪 | 显示异常原因和确认提示 |
| `OFFLINE` | 三灯全灭 | 等待有效数据 |

仅当快照新鲜、状态为 `FREE` 且载荷为 `EMPTY` 时亮绿灯。启动等待数据、快照过期、离线或 `FREE` 等待载荷稳定时熄灭三灯，恢复后按新快照判定。切换时先灭旧灯再点亮目标灯。异常慢闪目标周期 1000 ms，[062](experiments/062_seat_led_polarity/EXPERIMENT.md) 的板端红灯记录间隔为 990–1000 ms。

[D-041](DECISIONS_AND_OPEN_QUESTIONS.md) 允许右槽整插时 BEEP 随板接入并保持静默。两版共用上表与业务状态机。[接线和切换](HARDWARE_BUDGET.md#d42-静默三色指示)按串口固件标识选择。

## 8. RTOS 任务与课程知识点

首版以 sdkv102 样例正在使用的 OSAL API 作为主要抽象，避免同一资源混用 OSAL 和 CMSIS-RTOS2。实际 API 以 sdkv102 头文件为准。

| 任务或回调 | 主要职责 | 课程机制 |
| --- | --- | --- |
| `AdcSamplingTask` | 周期采集 FSR，形成原始值和滤波输入 | ADC，必要时使用定时器唤醒 |
| `SensorDecisionTask` | 迟滞、连续样本和时间窗口判别 | 消息队列、信号量 |
| `SleServerTask`（双板） | 服务注册、连接回调和上报 | 消息队列、信号量 |
| `SleCentralTask`（双板） | 扫描、连接、服务发现和接收 | 消息队列、信号量 |
| 按键输入任务 | 消抖，按操作提交预约、签到或暂离事件 | 消息队列 |
| `NfcTask`（后续扩展） | 接收匿名交互并提交签到事件 | 消息队列 |
| `Seat_Manager_Task` | 消费所有业务事件并唯一写入状态 | 消息队列、定时器 |
| `SeatDisplay`、`SeatLed` | 分别复制快照，独立刷新 OLED 和灯色 | 互斥锁，LED 使用 trylock |
| 软件定时器回调与计时任务 | 回调释放信号量，任务复核截止时间并发送超时事件 | 定时器、信号量、消息队列 |

五项课程知识点按实际需求采用。当前数字手按使用 GPIO，ADC 分压采样单独验证。

| 知识点 | 业务位置 | 约束 |
| --- | --- | --- |
| ADC | `AdcSamplingTask` 采集 FSR | 不在 callback 中执行复杂状态机，不使用未核实的满量程换算 |
| 定时器 | 预约到期、暂离到期、采样及心跳过期检查 | OSAL 软件定时器回调只唤醒任务，任务侧管理下一次启动 |
| 信号量 | 软件定时器回调以 `osal_sem_up` 唤醒计时任务 | 任务按单调时间复核所有到期项，处理重复唤醒和队列满重试 |
| 消息队列 | 将采样、按键和超时事件统一为 `SeatEvent` | 队列深度、满队列策略和丢弃日志需确定 |
| 互斥锁 | 保护显示读取的状态快照或共享 I2C 资源 | 锁范围短，`Seat_Manager_Task` 仍是唯一状态写入者 |

## 9. 数据流和事件流

```text
FSR -> GPIO 数字采样 -> 时间窗口判定 -> SENSOR_UPDATE
按键 -> 消抖 -> 预约、签到或暂离事件 -> SeatEvent message queue
SLE 回调（扩展） -> 拷贝事件 -> 任务转交 -> SeatEvent message queue
Timer callback -> 信号量 -> 计时任务 -> TIMEOUT 或 HEARTBEAT_EXPIRED -> SeatEvent message queue
Seat_Manager_Task -> 状态机 -> 状态快照与输出事件
状态快照 -> 有效性检查 -> OLED 详情与 SSL 静默指示
```

软件定时器回调和 ISR 禁止读写 OSAL 队列。ADC 和 SLE 按实际上下文复制必要数据，受限上下文由任务转交。队列满时记录计数并保留待处理超时。状态快照包含 `state`、`last_sequence`、`last_update_time`、`node_online` 和 `reason`。

## 10. 硬件预算

额外预算控制在 100 元以内。估算、库存和采购条件统一见[硬件与预算](HARDWARE_BUDGET.md)。

## 11. 功能验收标准

逐项核对[实验总表](EXPERIMENT_LOG.md)。数字手按与 ADC 量测分别记录。

1. FSR 接入安全分压后，空载、物品、书包、真人坐下和临时离座场景都有带单位的未滤波读数及时间记录。
2. 按键完成预约、签到和暂离。验证签到与持续载荷共同触发占用，单次抖动不会重复提交动作。
3. 管理端能显示至少一个座位的 `FREE`、`RESERVED`、`OCCUPIED`、`TEMP_LEAVE`、`ABNORMAL`、`OFFLINE` 状态，状态转换均有事件来源。
4. 预约超时、暂离到期和持续异常载荷分别可复验，保留事件时间、状态和转换原因。
5. 按第 7.4 节对照实灯、实屏和串口，验证三色互斥、异常慢闪、过期熄灯、恢复及全程静默。分别记录主机测试和实板观察。
6. 按实际实现说明 ADC 和采用的 RTOS 机制的用途、代码位置和运行证据。
7. 单板停止有效采样后标记 `OFFLINE`，恢复后重新判定，采样过期时不得自动释放成 `FREE`。
8. 构建命令、产品配置、固件文件名、烧录方式、串口设置和原始日志被记录。

## 12. 首轮硬件验证顺序

先通过 [Phase 3.2 基线启动验证](experiments/002_baseline_flash/FLASH_PREPARATION.md)，以下为后续单项实验。

1. LDR ADC 示例，确认 ADC 初始化、采样日志和通道配置。
2. FSR 分压与 ADC，先测电压安全范围，再记录载荷样本。
3. OLED，确认 I2C1、地址、供电和显示刷新。
4. GPIO/LED，确认 pin mux、有效电平和状态指示。
5. [028–030 蜂鸣器独立实验](experiments/030_buzzer_serial/EXPERIMENT.md)归档为 PWM 启停证据，课程业务版取消发声功能。
6. 按键与单板状态机，确认预约、签到、暂离、异常和超时处理。

若等待 FSR 器材，先推进按键与显示等独立单项。后续 NFC 和双板 SLE 分别记录匿名交互或真实链路收发、断开与重连。

每项实验必须记录所用板卡、SDK 配置、硬件连接、构建命令、串口日志和未解决问题。
