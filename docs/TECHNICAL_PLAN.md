# 技术方案草案

本文件记录架构草案。课程范围、任务约束和验收以[课程规格](COURSE_PROJECT_SPEC.md)、[决策表](DECISIONS_AND_OPEN_QUESTIONS.md)为准。实现前核实板型、SDK 配置、示例和头文件。

## 1. 总体架构

课程版用一块 WS63 采集载荷并管理一个座位。采样、按键和超时事件经本地队列送达 `Seat_Manager_Task`。第二块兼容设备到位后可按下图扩展为星形结构。

- 管理网关：WS63，角色为 SLE Central/Client，处理预约、签到、状态汇总、OLED/LED 和蜂鸣器。
- 座位检测节点：独立 WS63，角色为 SLE Server；采集 FSR 压力信号，必要时连接 PIR，完成本地预处理并上报事件。
- 扩展节点：后续增加独立 WS63 Server，管理网关连接多个节点。

```mermaid
flowchart TB
  subgraph Gateway[管理网关 WS63 / SLE Central]
    KEY[按键输入]
    NFC[NFC 扩展]
    Q[事件队列]
    RX[SLE 接收与连接管理]
    SM[Seat Manager / 状态机]
    UI[OLED / LED / 蜂鸣器]
    RTOS1[OpenHarmony / LiteOS 任务协同]
    KEY --> Q
    NFC -.-> Q
    RX --> Q
    Q --> SM
    SM --> UI
    RTOS1 --- RX
    RTOS1 --- SM
  end
  subgraph Node[座位检测节点 WS63 / SLE Server]
    FSR[FSR 分压 + ADC]
    PIR[可选 PIR 活动检测]
    FILTER[滤波 / 特征 / 时间窗口]
    EVENT[事件生成]
    FSR --> FILTER
    PIR --> FILTER
    FILTER --> EVENT
  end
  EVENT -->|SLE Notify / SSAP 等，按实际 SDK 验证| RX
  subgraph Future[后续扩展]
    N2[WS63 Server 座位节点 B]
    N3[WS63 Server 座位节点 C]
  end
  N2 -. SLE .-> RX
  N3 -. SLE .-> RX
```

## 2. 座位节点的传感器

### FSR 压力传感器

- FSR402B 与固定电阻构成分压电路。按同款参数和实测选阻，工具与接入顺序见[硬件清单](HARDWARE_BUDGET.md)。
- 实测分压安全且确认无复用冲突后，将分压中点接入 WS63 ADC 输入。
- 供电和 ADC 输入必须遵循 WS63 ADC 允许范围及开发板电气设计；先用万用表和低风险测试电路确认。
- 记录无载荷、轻载荷、典型载荷、物品载荷下带单位的未滤波采样值。V154 自动扫描会换算电压，选脚前检查[复用冲突](HARDWARE_BUDGET.md)。
- 建议采用滑动平均/中值滤波、阈值迟滞和连续样本确认，避免瞬时抖动反复切换状态。
- FSR 不用于准确称重；不将压力值直接换算为人体体重。

### PIR 人体红外（可选）

- 用户套件的智能炫彩灯板说明含人体红外传感器，但该板目前属于套件子板，不确定能否直接接到独立座位节点。
- 只有在接口、电压、信号输出和安装位置确认后才接入。
- PIR 只表示一定时间窗口内检测到活动，不表示人体持续存在；无触发不等于无人。

## 3. 座位状态机

建议业务状态：

- `FREE`：数据新鲜且稳定无载荷，没有有效预约，可预约。
- `RESERVED`：已预约、等待签到或到场确认；
- `OCCUPIED`：签到或暂离返回授权有效，载荷稳定。
- `TEMP_LEAVE`：临时离座、处于保留倒计时；
- `ABNORMAL`：物理载荷/预约/身份状态不一致，等待确认；
- `OFFLINE`：尚无新鲜样本、采样过期或节点失联，保留最后有效状态与时间。

状态转换必须基于事件和条件，而不是单次 ADC 采样。例子：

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
FREE/RESERVED --检测到持续载荷但无有效授权--> ABNORMAL
任意在线状态 --节点失联/超时--> OFFLINE
OFFLINE --恢复新鲜采样或重连并同步完整快照--> 按载荷、预约与当前时限重新判定
```

失联或数据过期优先于到期释放。[D-024 课程演示规则](COURSE_PROJECT_SPEC.md#73-d1-课程演示规则) 采用预约 30 秒、暂离 20 秒。

### 按键交互建议（待实测）

先验证一个可靠的按键输入，OLED 提示当前可执行动作。每次稳定按下只提交一次事件，确认释放后才接收下一次按下。`FREE` 时按键预约，`RESERVED` 时按键签到，载荷仍未稳定时继续显示等待入座。`OCCUPIED` 时按键申请暂离。`ABNORMAL` 时须稳定空载后按键确认解除。`OFFLINE` 时提示数据过期，按键不能绕过采样检查。具体引脚和读取方式见[按键电路核对](HARDWARE_BUDGET.md)。

## 4. RTOS 任务划分建议

任务名只是逻辑建议，实际创建 API、优先级、栈大小和调度方式应以项目 SDK 示例为准。

### 座位检测节点

- `AdcSamplingTask`：定期/按需采集 FSR ADC，完成基础滤波。
- `SensorDecisionTask`：处理压力阈值、迟滞、时间窗口和可选 PIR 事件。
- `SleServerTask` 或事件回调：处理服务注册、连接状态和上报队列。
- `StatusLedTask`（可选）：本地状态指示。

### 管理网关

- `SleCentralTask`：发现、连接、断连和数据接收。
- 按键输入任务负责消抖并提交操作事件，`Seat_Manager_Task` 按当前状态决定操作与转换。
- `NfcTask`（后续扩展）核实子板角色、对端和驱动后提交匿名事件。
- `Seat_Manager_Task`：唯一写入座位状态的任务，消费事件消息并执行状态机。
- `DisplayTask`：根据状态快照刷新 OLED/LED。
- 计时任务：软件定时器回调释放信号量，任务复核预约、暂离、采样及心跳截止时间并入队。

## 5. 五项课程知识的设计用途

用户确认五项知识点按实际需要尽量采用。ADC 用于项目核心的载荷采集，其余机制根据任务间事件、计时和共享资源的实际需要实现。

| 课程知识 | 建议使用点 | 设计注意事项 |
|---|---|---|
| ADC | FSR 模拟量采集 | 核实 ADC 通道、输入范围、采样 API；不要在 ISR 中做复杂处理 |
| 定时器 | 预约超时、暂离计时、数据过期检查 | 软件定时器回调只唤醒任务，不读写 OSAL 消息队列 |
| 信号量 | 定时器到期唤醒计时任务 | 按单调时钟复核截止时间，处理合并唤醒 |
| 消息队列 | 将采样、按键和超时事件交给 `Seat_Manager_Task` | 定义队列深度、满队列策略、事件结构体和超时 |
| 互斥锁 | 多任务共享状态快照时保护复制过程 | `Seat_Manager_Task` 唯一写入，显示任务复制后释放锁再刷新屏幕 |

## 6. 事件模型与消息协议草案

### D1 本地事件

[SeatEvent](../src/common/sf_event.h) 按值传递。单座位用一个 [SeatMachine](../src/common/sf_seat_state.h)。初始化调用 `sf_seat_init`，后续由唯一写者串行调用 `sf_seat_apply`，读取或复制 `snapshot`。D1 用测试程序模拟该写者。

- 按消费顺序提供从 1 开始严格递增的 `sequence` 和单调不减的处理时间 `time_ms`。重复、倒序或非法事件头被拒。事件头通过后即推进处理时间与序号，动作被拒也可能触发过期，调用者每次均应检查快照。启动时原因是 `SF_STARTUP`，后续记录原因、触发事件及时间。
- `SAMPLE` 使用严格递增的采集时间 `measured_ms`，输入空载或有载分类。拒绝未来、重复及已过期样本。窗口切换时 `load=SF_LOAD_UNKNOWN`，保留先前业务状态并禁止新预约和释放。仅稳定结果刷新 `last_update_time`。失效用 `DATA_LOST`，恢复样本须晚于失效时刻。
- `RESERVE`、`CHECK_IN`、`LEAVE`、`ACKNOWLEDGE` 表达已识别的单次意图。计时开始时复制 `snapshot.timer`，`TIMEOUT` 同时核对预约号、计时启动序号和截止时间，避免同一预约两个截止时间重合。截止时间为 0 表示无需定时。
- 无采样时仍需定期发送 `TICK` 检查采样和业务时限。状态机自身不读时钟。漏投超时可由后续稳定采样或 `TICK` 复核，队列满时的计数与重投由后续任务层承担。

### 双板协议草案

以下为早期逻辑字段。双板短帧见[双板计划](SLE_DUAL_BOARD_TEST_PLAN.md)，业务字段与字节序见[课程规格](COURSE_PROJECT_SPEC.md)。

```text
protocol_version
node_id
seat_id
sequence_number
event_type
pressure_raw_or_level
pir_activity (optional)
node_local_state
uptime_ms
```

建议事件类型：

- `SENSOR_UPDATE`
- `SEAT_STATE_CHANGE`
- `NODE_HEARTBEAT`
- `NODE_STATUS`
- `CONFIG_REQUEST` / `CONFIG_RESPONSE`（后期）

网关至少应检查：

- node/seat 编号是否在配置表中；
- 序列号是否重复或出现缺口；
- 数据是否超时；
- 节点是否已经离线；
- 事件是否违反当前状态机规则。

若使用结构体直接发送，必须处理字节序、对齐、结构体版本与长度，不要直接把含编译器填充的 C struct 作为长期稳定协议而不定义序列化规则。

## 7. 通信可靠性策略

双板接入时最低要求

1. 连接成功/断开状态可观察。
2. 上报消息有序列号。
3. 定期心跳或由现有连接事件推断在线状态。
4. 超时后标记 `OFFLINE`。
5. 重连后发送全量/必要状态快照，避免仅靠增量事件导致网关状态永久不一致。
6. 重复包可被识别，过期包不覆盖新状态。

后续研究：不同 Server 数量下的事件延迟、有效收包率、断线发现时间、重连时间、队列积压和恢复一致性。

## 8. 单板课程目标与双板扩展

### 后续扩展：两块独立 WS63

- 网关一块：Central。
- 检测节点一块：Server。
- 先做一个逻辑座位和一路已验证的 FSR，多路输入留待硬件与采样时序验证。
- 最适合证明 SLE 双端链路。

### 当前路径：一块独立 WS63

- 验证启动和单板采集，接入座位状态机、按键、OLED、LED 和蜂鸣器。按实际实现展示 ADC 与任务协同。
- 不得把单板内部模块通信说成 SLE 多节点通信。
- 双端 SLE 验证前，不把星闪网络作为已实现功能写入总结。

## 9. 不在首版范围内

- 人脸识别、摄像头、AI 大模型；
- 云平台账号体系和远程部署；
- 手机原生 App；
- 复杂室内定位；
- SLE Mesh；
- 自动化商业预约/支付系统；
- 精确称重或真人身份识别。
