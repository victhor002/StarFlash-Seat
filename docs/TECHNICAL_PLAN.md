# 技术方案草案

本文件描述建议架构，不代表硬件引脚、API 或 SDK 配置已经验证。Codex 在编写驱动前必须先检查实际板卡原理图、SDK 版本、示例和头文件。

## 1. 总体架构

首版采用星形结构：

- 管理网关：WS63，角色为 SLE Central；处理预约、NFC、状态汇总、OLED/LED。
- 座位检测节点：独立 WS63，角色为 SLE Server；采集 FSR 压力信号，必要时连接 PIR，完成本地预处理并上报事件。
- 扩展节点：后续增加独立 WS63 Server，管理网关连接多个节点。

```mermaid
flowchart TB
  subgraph Gateway[管理网关 WS63 / SLE Central]
    NFC[NFC / 按键输入]
    RX[SLE 接收与连接管理]
    SM[Seat Manager / 状态机]
    UI[OLED / LED / 蜂鸣器]
    RTOS1[OpenHarmony / LiteOS 任务协同]
    NFC --> SM
    RX --> SM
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

- FSR 与固定电阻构成分压电路。
- 中间节点接入 WS63 ADC 输入。
- 供电和 ADC 输入必须遵循 WS63 ADC 允许范围及开发板电气设计；先用万用表和低风险测试电路确认。
- 记录无载荷、轻载荷、典型载荷、物品载荷下的原始 ADC 值。
- 建议采用滑动平均/中值滤波、阈值迟滞和连续样本确认，避免瞬时抖动反复切换状态。
- FSR 不用于准确称重；不将压力值直接换算为人体体重。

### PIR 人体红外（可选）

- 用户套件的智能炫彩灯板说明含人体红外传感器，但该板目前属于套件子板，不确定能否直接接到独立座位节点。
- 只有在接口、电压、信号输出和安装位置确认后才接入。
- PIR 只表示一定时间窗口内检测到活动，不表示人体持续存在；无触发不等于无人。

## 3. 座位状态机

建议业务状态：

- `FREE`：可预约/空闲；
- `RESERVED`：已预约、等待签到或到场确认；
- `OCCUPIED`：已确认使用中；
- `TEMP_LEAVE`：临时离座、处于保留倒计时；
- `ABNORMAL`：物理载荷/预约/身份状态不一致，等待确认；
- `OFFLINE`：对应检测节点失联或数据已过期。

状态转换必须基于事件和条件，而不是单次 ADC 采样。例子：

```text
FREE --预约成功--> RESERVED
RESERVED --到场签到 + 压力稳定--> OCCUPIED
RESERVED --预约时限届满--> FREE
OCCUPIED --用户申请暂离--> TEMP_LEAVE
TEMP_LEAVE --重新检测到持续压力/用户确认--> OCCUPIED
TEMP_LEAVE --暂离超时--> FREE（策略需用户/项目需求确认）
FREE/RESERVED --检测到持续载荷但无有效授权--> ABNORMAL
任意在线状态 --节点失联/超时--> OFFLINE
OFFLINE --重新连接 + 新鲜状态同步--> 恢复到经确认的状态，不直接默认 FREE
```

暂离超时策略、预约到场确认规则、异常解除方式均为产品决策，应在实现前确定。

## 4. RTOS 任务划分建议

任务名只是逻辑建议，实际创建 API、优先级、栈大小和调度方式应以项目 SDK 示例为准。

### 座位检测节点

- `AdcSamplingTask`：定期/按需采集 FSR ADC，完成基础滤波。
- `SensorDecisionTask`：处理压力阈值、迟滞、时间窗口和可选 PIR 事件。
- `SleServerTask` 或事件回调：处理服务注册、连接状态和上报队列。
- `StatusLedTask`（可选）：本地状态指示。

### 管理网关

- `SleCentralTask`：发现、连接、断连和数据接收。
- `NfcTask`：处理 NFC 读卡事件（如实际驱动可用）。
- `SeatManagerTask`：唯一写入座位状态的任务，消费事件消息并执行状态机。
- `DisplayTask`：根据状态快照刷新 OLED/LED。
- `Timer/EventTask`：预约、暂离、心跳超时等计时与事件处理；实际可以使用 SDK 软件定时器回调。

## 5. 五项课程知识的设计用途

| 课程知识 | 建议使用点 | 设计注意事项 |
|---|---|---|
| ADC | FSR 模拟量采集 | 核实 ADC 通道、输入范围、采样 API；不要在 ISR 中做复杂处理 |
| 定时器 | 采样周期、预约超时、暂离计时、节点心跳超时 | 定时器回调尽量只发事件，不执行耗时业务 |
| 信号量 | 传感器数据就绪/通信事件唤醒任务 | 避免轮询空转；区分二值/计数语义 |
| 消息队列 | 传递 `SeatEvent`、NFC 事件、SLE 连接事件 | 定义队列深度、满队列策略、事件结构体和超时 |
| 互斥锁 | 保护共享状态快照、显示读取结构 | 尽量让 Seat Manager 成为唯一写者，减少锁范围和持锁时间 |

## 6. 事件模型与消息协议草案

协议需版本化。下面是逻辑字段，不代表最终 C 结构体或 SSAP 属性布局。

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

首版最低要求：

1. 连接成功/断开状态可观察。
2. 上报消息有序列号。
3. 定期心跳或由现有连接事件推断在线状态。
4. 超时后标记 `OFFLINE`。
5. 重连后发送全量/必要状态快照，避免仅靠增量事件导致网关状态永久不一致。
6. 重复包可被识别，过期包不覆盖新状态。

后续研究：不同 Server 数量下的事件延迟、有效收包率、断线发现时间、重连时间、队列积压和恢复一致性。

## 8. 首版硬件拓扑的两种可交付方案

### 方案 A（推荐）：两块独立 WS63

- 网关一块：Central。
- 检测节点一块：Server。
- 节点用两路 ADC/两个 FSR 测两个模拟座位点；如果硬件布置不合理，也可以先做一个座位，保留第二路输入作对照。
- 最适合证明 SLE 双端链路。

### 方案 B：当前只有一块独立 WS63

- 先做单板本地传感器采集、座位状态机、OLED/NFC 与 RTOS 五种机制。
- 同步验证是否能借到/拿到另一块兼容 SLE 设备。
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
