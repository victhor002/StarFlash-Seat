# D3 · 独立采样、标定和业务接入计划

2026-12-31。[D-028](DECISIONS_AND_OPEN_QUESTIONS.md) 优先开展独立数字采集，[036](experiments/036_fsr_gpio_host/EXPERIMENT.md) 主机模拟和目标语法检查已通过。[037](experiments/037_fsr_gpio_build/EXPERIMENT.md) 正式构建通过。[038](experiments/038_fsr_gpio_flash/EXPERIMENT.md) 单次下载成功，[039](experiments/039_fsr_gpio_serial/EXPERIMENT.md) 两轮空引脚启动通过。[040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 已完成数字手按实测。[041](experiments/041_fsr_load_host/EXPERIMENT.md) 已完成 D3.3 数字判定与主机回放。[042](experiments/042_seat_real_host/EXPERIMENT.md) 已通过 D3.4 六态业务接入主机测试。[043](experiments/043_seat_real_build/EXPERIMENT.md) 已构建真实业务版。[044](experiments/044_seat_real_flash/EXPERIMENT.md) 单次下载成功，[045](experiments/045_seat_real_serial/EXPERIMENT.md) 两次复位均在 447 ms 进入 FREE。[046](experiments/046_seat_real_press/EXPERIMENT.md) 手按六态闭环通过，[047](experiments/047_seat_real_edges/EXPERIMENT.md) 分段补测按住复位、点按、恢复原预约及暂离有载到期。

## 基线与回退

- `1efd4b7` → `6505018` → `5d98d9e` → `9091033`。D2 本地与远端同一 HEAD，034、035 已入库。D3 自此建立，保留 D2 工作树和忽略目录。[035](experiments/035_seat_serial/EXPERIMENT.md) 记录 D2 实板版本 SF-D2-01 SIMULATED。五次复位四任务初始化成功，预约、暂离超期分别晚 101、191 ms，停采到离线 3041 ms、恢复到在线 540 ms。Q-013 仍在。
- 切换前核对副本 nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app。产品应用 GN 和 SDK 两份库清单均为 starflash_seat。应用四文件和 common 三文件一致，[033](experiments/033_seat_build/EXPERIMENT.md) 输入输出 66/66、[构建清单](experiments/033_seat_build/artifacts.sha256) 9/9、原件和备份各 74/74。产品 load_only 两项包 1,384,788 B，SHA-256 `cc84050cfca6d9371b9f946dfacf0e58d6e8160cd2aaae9b2e50462195e6d1a6`。028 归档 9/9。034 四个子目录及 035 本地校验清单通过。
- 037 按[构建计划 §6.10](BASELINE_BUILD_PLAN.md) 隔离 033 的三处输出并备份 14 份配置、七版应用及 common。D3 私有恢复目录为 `.local/experiments/037_fsr_gpio_build/previous-033/`。当时三处选择为 `starflash_fsr_gpio`。
- 037 已核对唯一入口、GPIO10 上拉和[九项产物](experiments/037_fsr_gpio_build/artifacts.sha256)。产品 load_only 两项包 1,379,220 B。回退先隔离新输出，再按同一归档成套恢复 D2 配置、应用及输出并逐项验哈希。恢复实板须另核板型、端口、镜像、启动区、擦写范围、NV 及恢复包，按[烧录准备](experiments/002_baseline_flash/FLASH_PREPARATION.md)取得当次授权。D-026、D-030 已使用，禁止全片擦除、额外 NV 写入、独立 eFuse 操作及任何 eFuse 写入。失败即停。
- 043 按[构建计划 §6.11](BASELINE_BUILD_PLAN.md) 归档 037 至 `.local/experiments/043_seat_real_build/previous-037/`，副本三处选择现为 `starflash_seat`。真实业务版[两项包](experiments/043_seat_real_build/artifacts.sha256) 1,386,196 B。044 已下载并使用 D-035 的单次写入授权。

## D3.2 独立数字输入

[starflash_fsr_gpio](../src/platform/ws63v102/starflash_fsr_gpio/) 单任务 SeatFSR 读取 GPIO10，标识 `SF-D3-GPIO-01 FSR_DIGITAL`。039 已核启动行 pull=UP、active=0，两轮都在 226 ms 报告 RELEASED。请求休眠 10 ms，按计数和时间戳实测平均 20 ms 一次。040 按[两线接法](D3_FSR_HARDWARE.md)验证松手 raw=1 / RELEASED，按住 raw=0 / PRESSED。

### 独立 ADC 预案（待电测）

前提为同款额定及电路、实际电压、接入条件均已确认，另获开发授权。建议独立目标标识 `SF-D3-ADC-01 FSR`。依据 [011](experiments/011_ldr_build/EXPERIMENT.md)、[ldr.c](../src/platform/ws63v102/starflash_ldr/ldr.c)、[SDK 复核](WS63V102_SDK_AUDIT.md) 与 [013](experiments/013_ldr_serial/EXPERIMENT.md)。013 有 336 窗 IRQ 活性，两轮遮挡响应，其他六段低于量测下限。绝对精度与两槽独立新鲜度仍待验证。

1. 复用 SF-007-01 锁调度、创建、设优先级、释放句柄、解锁，失败也解锁。按 011 给目标显式定义 CONFIG_ADC_SUPPORT_AUTO_SCAN=1，对照生成的 CONFIG_ADC_USING_V154。核对 include/driver/adc.h、drivers/chips/ws63/porting/adc、drivers/drivers/driver/adc、drivers/drivers/hal/adc/v154、application/samples/peripheral/adc/adc_demo_inc.c。V154 手动采样固定 0。官方示例立即停扫取末项，可能读到旧值。
2. 单采集任务独占资源。`uapi_adc_init(ADC_CLOCK_NONE)`、核 IRQ 72 注册日志、`uapi_adc_is_using`、`uapi_adc_open_channel`，回读模式 0、输入及关闭上下拉。先独立打开以捕获配置失败，HAL 启扫内部忽略设脚错误。占用时退出并避免释放其他使用者资源。
3. 每次清应用结果，`uapi_adc_power_en(AFE_GADC_MODE, true)`，记录 64 位 TCXO 窗口起点和 `LOS_HwiRespCntGet`，再 `uapi_adc_auto_scan_ch_enable`。以 011 零初始化配置和请求 20 ms 窗口做对照起点。复读 IRQ 计数，`uapi_adc_auto_scan_ch_disable`，记回调、结束时间和停扫状态。V154 忽略 config，adc_port_init_clock 忽略参数，寄存器选择八次平均。窗口周期、IRQ 速率和有效报告速率分别实测。
4. IRQ 从槽 0 起填最多两个 RAM 槽，余项可能被丢弃。当前单通道路径在关闭调用内同步换算并分组回调，停扫有时序边界。`adc_callback_t` 只校验 channel、非空、length=2、次数并复制两个 uint32_t mV 到固定区，越界先拒绝并计数。禁止保存驱动指针。next 未控制扫描。回调和中断均不打印、阻塞、操作队列或改业务状态。当前路径在任务返回后处理，若 SDK 改为异步，先复核 IRQ 安全临界区和信号量，再用固定双缓冲、序号、短临界区交换及任务唤醒。
5. 仅当计数读取成功、IRQ 差为正、时钟推进、通道和长度正确、仅一次回调、引脚配置正确、停扫成功、数值合理才考虑有效。工厂 S/B/K 由原厂 HAL 内部读取，换算用 B/K，执行前核对许可。读取失败仍可能回调，驱动日志出现 `efuse read failed!` 时整段作废。回调无校准错误位，不能承诺自动识别全部失败。两槽间可能夹旧值，以整窗最多一次证据计，保留两槽作对照，优先评估先写槽 0。用已知电阻和外部阶跃对照验证，连续相同值也可能真实。若无法证明窗口对变化有响应，停止推进业务接入。
6. 停扫失败或仍启用时执行 `uapi_adc_auto_scan_disable` 并检查，逐轮请求下电。V154 的 false 路径无硬件断电保证。失败窗口标无效，无法恢复时终止，按资源所有权关闭通道、deinit 并记录返回值。不能把失败转换为零载荷。
7. 限频批量输出，保留逐窗序号和原始回调 mV 对、数量、最小/最大、均值、极差、IRQ 增量、回调数、起止/回调/最近有效时间、通道与模式、超时/失效/缓冲越界/丢窗计数。硬件 FIFO 实际丢样数无法从此接口得知，标未知。记录请求周期和间隔分布，比较开关详细日志的调度开销。115200 8N1 理论上限约 11520 B/s，按实际行长核算并检查序号缺口。

### 裸片手按演示（D-027）

课设使用一片裸露 FSR，平放桌面，指腹按感应区。[040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 三轮按放及复验均完整，最长按下 10.421 s。轻压和复位准备阶段有 60–80 ms 的短暂释放，点按窗口有 160、220、340 ms 的按下段。041 已回放这些实测片段，区分原始电平和已确认状态。日志按事件和周期输出，仅可回放已记录的报告。实座安装、物品分类与人体测试移出本次演示，证据仅支持手按载荷响应。

业务脚本沿用 D-024，载荷由手指提供。验收时记录每次操作与状态变化的时间差。

| 操作 | 期望结果 |
| --- | --- |
| 松手启动 → USER 短按两次 → 按住 FSR | OFFLINE → FREE → RESERVED → 签到保留原截止 → 期内稳定受力 OCCUPIED |
| 继续按住时短按 USER → 松开 FSR → 20 秒内重新按住 | TEMP_LEAVE → 确认稳定空载 → OCCUPIED |
| 未申请暂离直接松手 → 稳定空载后短按 USER | ABNORMAL → FREE |
| 空闲直接按住 FSR → 松开 → 短按 USER | ABNORMAL → FREE |

当前缺独立电阻和万用表，ADC 实物流程待电测。模拟版按 D-025 单独演示。

## D3.3 判定和主机验证

### GPIO10 手按模式

[接口](../src/common/sf_fsr_load.h)和[实现](../src/common/sf_fsr_load.c)复用 SeatLoad。一次启动清零一个 FsrLoad，由单个采集任务独占。直接向 `sf_fsr_update` 输入原始 GPIO 电平、实际采集时刻和当前单调毫秒。驱动失败或配置异常传 -1。任务有机会执行而没有新读数时调用 `sf_fsr_check` 检查失效。检查调用不产生新样本。

| 情形 | 处理 |
| --- | --- |
| 连续低 400 ms / 高 160 ms | 分别确认 PRESENT / EMPTY。仅新读数返回 READY 才能用 stable 和 confirmed_ms 产生 SAMPLE |
| 起步、切换或短脉冲 | 候选起点随电平变化重置。WAITING 时 stable 仅供查看历史，禁止用旧值续鲜。恢复原电平也须连续满足时长 |
| 非法电平、时钟回退、重复或逆序采样、未来时间、样本年龄或间隔超过 80 ms | LOST，清空窗口和结论。处理异常的这一读数舍弃。恢复要求采集时刻晚于截止并重新确认 |
| 连续跳变无法稳定满 1000 ms | LOST。D3.4 发送 DATA_LOST 并在投递失败后优先补发。整个任务停摆时，由管理端按最后稳定采集时间执行过期检查 |

040 的输入只有高低两值。均值和一阶低通会把多次短按累加为占空比，中值与截尾均值依赖完整等间隔窗口，原始报告无法重建这些窗口。电压双阈值需要模拟读数。采用单一连续时长规则，规避按次数时调度间隔变化的影响。手按试验值依据与回放局限见 [041](experiments/041_fsr_load_host/EXPERIMENT.md)。80 ms 沿用独立任务的断档保护，1000 ms 是限制持续抖动的试验上限，均待联调复核。数字高也可能是断路，低也可能是短路，无法检测电阻漂移或识别物体类别。

**响应预算**。采集端直接用原始电平，跳过 036 的独立消抖。主机用 D1 最少的 2 次同类样本确认，连续满足条件后每次采样均可输出。若采样固定为 20 ms，首个电平样本至 D1 转换需按下 420 ms、松开 180 ms。计入等待首个样本，分别至多 440、200 ms，另加机械响应和排队处理时间。若每次间隔至多 T，持续稳定且无失效或丢样，保守上界为机械响应 + 门限 + 3T + 处理及排队上界（首次采样、跨过门限和 D1 再确认各至多一个间隔）。停采离线最迟在最后有效采集时间加 stale_ms 和管理端最大复核延迟后可见。主机契约测试取 stale_ms=1000。046 实测首次候选采样到业务确认，四次按住 420、640、420、420 ms，四次松开均 180 ms。

### ADC 预案（待电测和标定）

拟做独立 C11 判定模块，输入窗口时间、两槽 mV、有效性和序号，输出指标、候选 SeatLoad、有效性及原因。复用 [sf_event.h](../src/common/sf_event.h) 和 [sf_seat_state.c](../src/common/sf_seat_state.c)。

| 选项 | 适用情况及代价 |
| --- | --- |
| 窗均值 / 中值 | 均值抑制随机噪声但受尖峰拖动，中值抗孤立尖峰。仅对跨窗有效指标比较，双槽均值可能混入旧值 |
| 截尾均值 / 一阶低通 | 前者需较多窗口及排序，后者状态小但引入滞后，间隔不匀时需按时间调整 |
| 双阈值 / 连续次数 / 持续时间 | 迟滞抑制阈值抖动，规则节拍优先复用 D1 连续次数，抖动大时比较按持续时间替换确认的收益 |

先比较无额外平滑、迟滞加 D1 单次连续确认，再以回放的误报、漏报和响应时间决定是否增加一种滤波。高阈值进入 PRESENT，低阈值进入 EMPTY，中间带只保留有依据的有效候选。上电和失效后清历史，中间带无先验时保持 UNKNOWN。对长期模糊信号设待标定的最长保持时间，防止旧判断无限续鲜。

- D1 的 SAMPLE 只接受 SF_LOAD_EMPTY/PRESENT，stable_samples 至少 2。由 D1 管理连续性、切换时 SF_LOAD_UNKNOWN 和稳定快照。初始无依据时不投 SAMPLE，保持 OFFLINE。已在线后缺证据或失效时投 SF_EVENT_DATA_LOST，打断连续性，禁止跨缺口拼接。管理任务按消费时间设置失效截止，恢复只收更晚的采样。采样任务静默由 TICK 和管理任务读超时复核。采样活跃、传感器物理连通、稳定空载分别记录。
- 延迟预算设 T 为最大窗起点间隔，W 为采集到回调结束耗时，K 为阶跃后滤波达到阈值所需有效窗数，N 为 D1 连续次数，P 为判定、排队及处理耗时，M 为机械响应。稳定阶跃、无丢窗且每窗一次投递时，若抖动及调度均有界，延迟上界 M + (K+N−1)T + W + P（含最坏等待一周期）。纯演算示例 M=50、T=100、W=25、P=20 ms，K=1、N=2 时为 295 ms。独立滤波和手按的慢变跨阈时间另测。停采按最后稳定采集时间加 stale_ms，再加最大复核间隔与排队调度抖动。恢复按重新建窗预算。真实数值待标定，D2 的 250 ms、3 次、3000 ms 仅用于模拟。
- 保留 [D1 11 组](../tests/test_seat_state.c)、[D2 8 组](../tests/test_seat_flow.c) 和入口模拟，优化版、ASan、UBSan 回归。新增阈值上下抖动、尖峰、姿势短时减载、慢升降、基线与持续漂移、初始已加载、断短路等价、越界、零 IRQ、旧槽、停采/恢复、连续丢窗和队列满。覆盖重复/倒序/未来时间、低 32 位回绕、64 位边界及复位分段。真实回放保留相对时间、序号、原始 mV、有效性、人工标签和预期转换，按独立轮验证。

## D3.4 单板 RTOS 设计

```mermaid
flowchart LR
    P[GPIO10 原始电平] --> R[SeatFSR 判定任务]
    R -->|REAL| X{构建互斥}
    S[SeatSim] -->|SIMULATED| X
    X -->|SAMPLE / DATA_LOST / 真实模式 LOAD_PENDING| Q[OSAL FIFO]
    U[GPIO13] --> B[SeatUser]
    B -->|仅模拟手势| S
    B -->|业务意图| Q
    T[单次定时器] -->|osal_sem_up| H[SeatClock]
    H -->|TICK / TIMEOUT| Q
    Q --> G[Seat_Manager_Task]
    G --> D[sf_seat_apply]
    D --> V[SeatSnapshot]
    V --> B
    V --> H
    V --> L[日志及后续只读端]
```

```mermaid
sequenceDiagram
    participant R as SeatFSR
    participant A as GPIO10
    participant Q as OSAL FIFO
    participant G as Seat_Manager_Task
    participant D as D1
    R->>A: 校验复用方向和上拉，记录 measured_ms 后读取
    A-->>R: 原始电平
    R->>R: 检查间隔和稳定时长，记录 decision
    alt 有效分类
        R->>Q: SAMPLE，measured_ms 与 source_id
    else 从稳定转为等待
        R->>Q: LOAD_PENDING，撤回旧载荷结论
    else 失效或前次投递缺口
        R->>Q: DATA_LOST，失败继续重投
    end
    Q->>G: 与按键和时钟事件串行消费
    G->>D: sequence，time_ms=t_consume
    D-->>G: 状态、原因、截止和稳定窗口
    G->>G: 短锁发布快照，锁外输出
```

- [seat_app.c](../src/platform/ws63v102/starflash_seat/seat_app.c) 通过[构建选项](BASELINE_BUILD_PLAN.md)在 `SF-D3-REAL-01 FSR`、附带 FAULT 标识的停采版、`SF-D2-01 SIMULATED` 中选择一种。真实版仅启动 SeatFSR，检查 GPIO10 为普通输入并设置上拉，配置失败保持 OFFLINE，运行中配置丢失则报告失效并停采。模拟版仅启动 SeatSim。[seat_flow.c](../src/platform/ws63v102/starflash_seat/seat_flow.c) 核验事件来源。
- SeatFSR 每轮请求休眠 10 ms，直接读取原始电平。用读取起点 measured_ms 计龄，读后核对延迟与断档，判定结束记 decision 并作为入队前 captured_ms。FSR 日志用 id 关联管理端的 id、at、消费时刻 ms 和全局 seq。稳定时持续投递，每秒及状态变化时输出摘要。last_ms 表示最近稳定采集时刻。
- 稳定电平开始变化时投递一次 LOAD_PENDING，清零连续次数，载荷置 UNKNOWN，保留业务态、计时器和上次稳定采集时刻。避免沿用旧载荷结算截止事件。新分类须连续两次才生效。FSR 写失败后先重投 DATA_LOST，再从新窗口恢复。管理端拒绝重复、乱序、过时按键及过期样本，超时核对预约号、启动序号和截止。失效和过期优先 OFFLINE。
- 沿用启动调度保护。SeatUser、SeatManager、SeatFSR、SeatClock 优先级依次 23/24/25/26，每栈 4096 B。16×72 B 队列按值投递。单次定时器回调仅释放信号量，SeatClock 重启并按 250 ms 节拍投递。管理任务读等待 500 ms，超时复查过期和截止，仅该任务调用 D1 并在互斥锁内发布快照。板端复测栈峰值、堆余量、队列积压、锁等待和日志开销。

### USER 方案 C（D-027 已确认）

REAL 模式消抖释放后短于 1 s 触发业务，长按和超长按预留、无动作。停采使用明确标识的独立故障测试配置，采集启动约 10 s 后暂停一次 2 s。模拟版继续 D-025。按键轮询 10 ms、至少 30 ms 且 3 样本消抖，测试 1 s、3 s 两侧及启动按住。

## 验收取证和倒排

按来源分栏记录实际结果、证据链接及未测项，避免用 D2 记录代替真实载荷验证。

| 证据 | 进度与待验内容 |
| --- | --- |
| 主机合成 | [042](experiments/042_seat_real_host/EXPERIMENT.md) 通过六态、旧超时、重复、满队列、丢样恢复、部分初始化失败、采样过期和业务到期同刻优先 OFFLINE，模式互斥 |
| 主机真实回放 | [041](experiments/041_fsr_load_host/EXPERIMENT.md) 两段 97 条报告和 23 个完整区间已核对。逐次时序与异常由合成测试覆盖 |
| SDK 构建与静态 | 037 已构建独立版。042 通过目标 GCC 语法、依赖和独立 GN 选版检查。[043](experiments/043_seat_real_build/EXPERIMENT.md) 已核业务固件入口、库、MAP、真实模式和两处固件包 |
| 独立 GPIO 实板 | [040](experiments/040_fsr_gpio_press/EXPERIMENT.md) 松手和按住复位、常规按放、10 秒保持、点按及复验已记录。带载冷启动待测 |
| 独立 ADC 实板 | 电测后比表、启动已按住、松手与按压、停扫/复位、丢窗 |
| RTOS 实板业务 | 045 空引脚两轮启动，046 验证 OFFLINE → FREE → 预约 → 签到 → 稳定有载入座，申请暂离后先空再返回。空载预约及暂离到期各晚 1 ms，未授权加载、未申请离座均异常，可空载确认解除 |
| RTOS 实板边界 | 047 分段验证按住复位直接转异常、短触不改变 FREE、解除异常恢复未到期预约、暂离有载到期晚 11 ms 转异常。三段未完成预定操作，末段完成并回到 FREE |
| 待补证据 | 真实版故障注入、同刻冲突、持续运行、带载冷启动及预约有载到期未在板端验证。队列满、过期优先和初始化失败见 042。跟踪 Q-013，独立 ADC 待电测，手按结果只支持课设演示 |

12 月 31 日已完成单板数字手按闭环。后续按课程规格核对本地反馈与答辩证据，1 月 8 日断电重启与完整彩排，2027-01-09 提交答辩。

正式电测、构建、下载、串口及标定按当时最新编号分别建档，更新[实验总表](EXPERIMENT_LOG.md)。私有同编号目录保留实际命令、版本、Git 状态、日志、配置、原始样本、字节数和 SHA-256，公开目录只存脱敏证据与限制。
