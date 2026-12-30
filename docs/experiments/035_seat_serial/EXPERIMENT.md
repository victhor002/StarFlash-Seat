# 实验 035 · HH-D01 单板 RTOS 六态串口验证

2026-12-30，UTC+8。在 [034 单次下载](../034_seat_flash/EXPERIMENT.md)成功并退出 BurnTool 后，按 [D-026](../../DECISIONS_AND_OPEN_QUESTIONS.md) 使用同一 HH-D01（WS63）验证板载 USER、四任务、消息队列与 D1 六态状态机。板端应用为 **SF-D2-01 SIMULATED**，载荷来自模拟任务。以下时限均按本轮复位后的板端毫秒计算。

## 输入、配置和操作

- 分支 `feat/seat-rtos-integration`，HEAD `5d98d9e2370fec16409212360445877f9713c09e`。采集开始时与本地远端跟踪分支一致，工作树和暂存区干净。WSL2、ohos-build 1.0.0、RISC-V GCC 7.3.0 ver105.010、nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app。[033 产品两项包](../033_seat_build/artifacts.sha256) 1,384,788 B，SHA-256 `cc84050cfca6d9371b9f946dfacf0e58d6e8160cd2aaae9b2e50462195e6d1a6`。
- Windows PowerShell 5.1.26100.10248，CH340K COM6，115200 8N1，无流控，DTR/RTS 关闭，接收缓冲 65536 B，读取超时 250 ms。通过 `System.IO.Ports.SerialPort` 只读接收，按提示手动复位及按键。每次退出都在 finally 释放端口，四个进程均已结束。
- 从 D2 工作树根以 `powershell.exe -STA -NoProfile -NonInteractive -Command` 分别加载本地 035 目录的 `capture-command.txt`、`supplement-command.txt`、`timing-command.txt` 和 `countdown-command.txt`，用 `& ([scriptblock]::Create([IO.File]::ReadAllText("<脚本的 Windows 路径>")))` 执行，标准输出重定向至各自同前缀 .log。私有目录保留入口、脚本和实际路径。窗口提示与匹配条件逐段调整，四段运行同一固件。
- [单键方案 A](../../DECISIONS_AND_OPEN_QUESTIONS.md) 按 GPIO13 消抖后的按下与释放时间分档。短于 1 s 按当前状态预约、签到、申请暂离或空载确认。1 s 至不足 3 s 切换空载与有载。至少 3 s 停采或恢复。等释放后查看串口结果再操作。演示切换载荷可按约 2 s，停采与恢复用可见倒计时，确认 `paused=1` 或 `paused=0`。串口只记录识别结果，无法还原物理按住时长。
- [任务与事件流](../../TECHNICAL_PLAN.md#d2-单板任务与事件流) 采用 250 ms 模拟采样、3 个同类样本稳定、3000 ms 过期，预约 30 s、暂离 20 s。`at` 是事件产生时间，`ms` 是管理任务处理时间，`id` 按来源递增，`seq` 按消费顺序生成。操作提示和接收时间由主机单独记录。

## 分段结果

| 段 | 主机接收窗口 | 时长 ms | 复位 | 采集脚本结果 |
| --- | --- | ---: | ---: | --- |
| A · capture | 20:59:31.806–21:00:10.657 | 38850 | 2 | 退出 1。暂离中 `USER no action` 被脚本误判为异常，中止于返回提示 |
| B · supplement | 21:01:23.546–21:02:27.199 | 63652 | 1 | 退出 1。完成返回和两类异常，随后等预约中停采超时 |
| C · timing | 21:05:31.054–21:06:05.628 | 34574 | 1 | 退出 1。增加手动倒计时，仍在预约中停采提示超时 |
| D · countdown | 21:07:13.611–21:08:20.919 | 67303 | 1 | 退出 0。自动倒计时，完成预约中停采与恢复、预约和暂离到期 |

按 `boot.` 划分，排除每段首次复位前的旧输出。A 第 5、81 行，B、C 各第 2 行，D 第 4 行开始，共五次。每次均见调试 UART、SeatManager / SeatUser / SeatSim / SeatClock 创建及优先级设置 OK（24 / 23 / 25 / 26，各 4096 B）、GPIO13、队列深度 16、消息 72 B、采样与计时均 250 ms、进入调度器。每次 189 ms 打印 `seq=0 OFFLINE`，757 ms 由第 3 个模拟空载样本 `seq=5` 进入 FREE。

| 场景与原始行号 | 板端观测（ms） |
| --- | --- |
| A 第二轮 154–177，签到与重复请求 | 7237 预约，8717 签到，10677 再次 CHECK_IN 返回 ok=0、rejected=1。三次的 ms + left_ms 均为 37237。16098 稳定有载入座，18478 暂离，21578 稳定空载，23558 无业务动作。暂离中短按无对应业务动作，后续脚本允许继续观察。 |
| B 70–94，完整入座与返回 | 3057 预约，4317 签到，7777 稳定有载入座，8817 暂离，11957 稳定空载，18728 稳定有载并 RETURNED，早于截止 28817。 |
| B 98–115，两类异常 | 22368 直接离座触发 UNEXPECTED_EMPTY，23438 确认回 FREE。26268 空闲时有载触发 UNAUTHORIZED_LOAD。29128 已稳定空载仍为 ABNORMAL，30258 确认回 FREE。 |
| B、C 停采提示偏离预期 | 两段均先收到切换为有载，尚未签到，分别在 35628、7517 进入 ABNORMAL。随后 B 在 56279、C 在 16938 停采，分别在 59249、19988 从 ABNORMAL 进入 OFFLINE。脚本等待的是 RESERVED → OFFLINE，故超时。 |
| D 71–108，预约中停采与恢复 | 2117 预约，9197 暂停，12238 DATA_STALE 进入 OFFLINE，19978 恢复采样，20518 稳定空载回 RESERVED，剩余 11599。停采操作到离线 3041，恢复操作到在线 540。过期按最后一次有效采样计算，日志未逐样打印。 |
| D 108，预约到期 | 原截止 32117，恢复后 20518 + 11599 仍为 32117。32218 由 SIMULATED SAMPLE 结算，空载回 FREE，晚于截止 101。 |
| D 112–151，暂离到期 | 35438 预约，36678 签到，38058 重复签到被拒，原截止 65438。43139 入座，44799 暂离，48609 稳定空载，64740 仍余 59。64990 由 TIMER TIMEOUT 结算回 FREE，晚于截止 64799 共 191。 |

D 的两次到期分别由样本和超时事件结算。以上差值是该次观察值，未测最坏调度延迟。A、D 各一次拒绝对应不同来源序号的新签到请求。相同事件重放、旧超时、队列饱和、采样过期与业务到期同刻冲突、启动失败注入的证据见 [032 主机验证](../032_seat_flow/EXPERIMENT.md)。异常确认回有效预约没有本次实板证据。

## 核验和限制

- 从工作树根执行 `python3 .local/experiments/035_seat_serial/verify.py > .local/experiments/035_seat_serial/verification.txt`。逐段核对原始长度、578 个接收块的连续偏移、主机单调时间、79 个事件标记及日志顺序，按启动核对任务、状态衔接、来源号、采集与处理时间、序号、拒绝计数和截止时间。五次启动分别有 10、26、74、34、72 条带来源的状态报告。观察到的序号递增。应用仅按动作、变化、异常和约每秒心跳输出，无法据此断言所有消息均送达。
- 观察窗口未见 SF-D2-01 写失败、read_miss、时钟唤醒失败、按键重置间隔告警、任务停止、Load access fault 或额外启动。未测栈峰值、堆余量、积压上限、真实 FSR、按键精确边界及长期稳定性。
- [Q-013](../../DECISIONS_AND_OPEN_QUESTIONS.md) 持续。每次均出现早期 Flash Init Fail 0x80001341 后 SSB Flash Init Succ，IRQ 53、46 各一次 0x2000904，LittleFS 6 条错误，thread[11] func null 1 条，设置优先级 parameter invalid 2 条。D2 四任务随后持续输出业务证据，告警根因及持久化影响待查。

## 私有证据

工作树 `.local/experiments/035_seat_serial/` 下保存每段 .raw、接收块 .csv、操作标记 .events.csv、配置及完成状态 .json、提示脚本与日志。manifest.tsv 记录绝对路径、大小和哈希。原件和私有备份分别按 checksums.sha256 执行 `sha256sum -c checksums.sha256`，均 32/32 一致。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| A · 20261230-205931-781.raw | 12113 | a5eec2bccb872af8e52a5c18d9acfbdf54119533b32ba7c9c5a22e5c46750f46 |
| B · 20261230-210123-528.raw | 16454 | b07b938ee9671242237cf34639a1240babd21e7997b4c1c6198d4fd4a838c182 |
| C · 20261230-210531-035.raw | 8877 | 2501ebad4e19b463fb43b8e021042d3c4ba0be172862baad82b3a42f33737d32 |
| D · 20261230-210713-594.raw | 15764 | 65bf3d4aad391c18753b226868e96d4aaa72d5641e0fbf6e2a6c377139c8c28c |
| verification.txt | 2406 | 2785a85515d3762b4f7e419d482dae8d8082453808e779b628d7f0522a54bb81 |
| checksums.sha256 | 2818 | 25262a90691fc517667f059b09cd25f8cf7be7abd049434f49f97af59b44a8e1 |
