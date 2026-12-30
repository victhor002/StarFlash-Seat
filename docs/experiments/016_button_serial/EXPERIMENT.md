# 实验 016 · SF-014-01 启动与板载 USER 两轮验证

2026-12-30 15:32:34.971–15:34:14.120（UTC+8）。**启动和长按均正常，首轮短按计数不足，两轮重复性验收未通过。** 本次按 [014 计划](../014_button_build/EXPERIMENT.md)核对 USER 高低电平、按下与释放、消抖时序和长按去重。另做[实验 017](../017_button_repeat/EXPERIMENT.md)复测。

## 环境和方法

- 分支 feat/user-button，HEAD `a25e257dea2609ae69ebbf64d6b5f402c4b33241`，暂存为空。建档前用 `git status --short --branch -uall` 和两种 diff 统计，已有 5 份本任务文档修改，另有 015 未跟踪。
- 润和 HiHope HH-D01，WS63，规格书标称 4 MB Flash。沿用 [014](../014_button_build/EXPERIMENT.md) 的 OpenHarmony 5.1.0.108、nearlink_dk_3863、sdkv102 1.10.102、LiteOS 208.5.0、ohos-build 1.0.0、RISC-V GCC 7.3.0（ver105.010）。[015](../015_button_flash/EXPERIMENT.md) 所用副本包 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,836 字节，SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`。此次只读串口。
- Windows PowerShell 5.1.26100.10248，按本地 capture-invocation.txt 以 `powershell.exe -STA -NoProfile -NonInteractive -Command` 加载 capture-command.txt。脚本检查 BurnTool 已退出、CH340K COM6 正常，115200、8N1、无流控，DTR/RTS 关。保存原始字节、每块时间与偏移、33 个标记和会话元数据。串口关闭，脚本退出 0。
- 提示仅用 USB 接主控。每轮松开 USER，按一次 RST，自动等 READY，静置约 5 秒。依次提示 5 次短按（约 0.2–0.5 秒）、一次长按（约 3 秒），每次松开后点击完成，间隔至少 1.3 秒，尾部静置约 5 秒。目标每轮 6 对事件、1 个 LONG。
- 在工作树执行 `python3 .local/experiments/016_button_serial/verify.py`，保存 verification.txt，再次运行用 cmp 比对一致。99.149 秒，244 个接收块完整覆盖 15,872 字节，偏移连续、时间有序。以每轮 boot. 至结束标记分段，排除两次复位前分别 1、3 条 STATUS。用 SF 标识所在接收块时间匹配从本次提示到下个提示或轮末的窗口。时长取板端确认事件 ms 差。人工点击和主机接收时间无法标定触点动作时刻。

## 实测结果

两轮均各有一次调试 UART 初始化、调度器启动、`SF-014-01 USER started pin=13 active=0 debounce_ms=30 long_ms=1000`（原始第 49、191 行）。首次 RAW 高，跨 2 个轮询间隔、50 ms 后 READY。seq 连续，poll、ms 严格递增。每轮首末报告的 ms 差除以 poll 差，平均周期分别为 20.005、20.006 ms。

| 轮次 | seq | RAW / STATUS | PRESS / RELEASE / LONG | 短按 1–5 的确认时长（ms） | 长按时长 / LONG 距 PRESS（ms） | 首尾静置（ms） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1–73 | 11 / 50 | 5 / 5 / 1 | 181、缺、200、240、220 | 4221 / 1001 | 5116 / 5211 |
| 2 | 1–68 | 13 / 41 | 6 / 6 / 1 | 280、340、140、280、280 | 2820 / 1000 | 5117 / 5218 |

- 第一轮短按 1 和 3 的首个低 RAW 分别在完成标记后 722、451 ms 收到。短按 2 从主机相对时间 18482 到 24534 ms（完成标记 23215 ms）未见 RAW 或确认事件。首轮仅能按提示区间统计，无法区分实际操作差异、标记错位或未采到的短脉冲。第二轮 6 对均在对应提示和完成标记之间，首轮第 1、第二轮第 3 个短按确认时长低于提示参考值。
- 11 对事件均按下低、释放高，22 次边沿确认距最近 RAW 均为 2 个轮询间隔、40 ms，符合至少 3 次采样、跨度至少 30 ms。两轮最短释放间隔 3900、3960 ms，首尾静置无按键事件，长按各报一次。未捕获未确认即反转的 RAW，无法量化真实触点抖动与硬件去毛刺、软件消抖的独立贡献。
- 两轮各见早期 Flash Init Fail 0x80001341，随后 SSB Flash Init Succ 与 flashboot 1.10.102。每轮 IRQ 53、46 各一次 0x2000904，thread[11] func null 一次，LittleFS 格式化 -28、挂载 -84、fs init failed 各一次，打开失败三次，osal_kthread_set_priority 参数错误两次。Q-013 持续，未见按键配置失败、INVALID、读异常、任务创建失败或意外重启。

## 本地证据

原件保存在 `.local/experiments/016_button_serial/`，checksums.sha256 覆盖下列文件。公开摘要省略主机路径、设备标识、完整串口字节和操作记录。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-153234-950.csv | 12051 | `d454e762b3dfb1c8afab0c99095e42509d26cc991ecdbfdbac524733d6f74d66` |
| 20261230-153234-950.events.csv | 2018 | `4c345a7fc94ae34aceeca31c5c930f9ef38c652301652cc16768dd895b4b4ae8` |
| 20261230-153234-950.json | 327 | `edbeba998edda353561fc3f173491d43c889e24e124469b87911f793c203d181` |
| 20261230-153234-950.raw | 15872 | `d98ddbeb29597713b79213fb87fb360ceffd0119932ed239462ac5caef39aed3` |
| capture-command.txt | 8291 | `7278e7d6df563b8db7f51721eb62b0bbd514a78f72406b78e5211cc9daef85d4` |
| capture-invocation.txt | 232 | `c900e2e9bb0c96763415f64bc5c735883d7392c3028d79e528e34114cb3df5dd` |
| capture-output.txt | 706 | `ef95bbdbcd3c9731cb5d2fad98748eb41c534b03ba2e6805735d14052b2f77a6` |
| initial-state.txt | 824 | `f94e2e52dc7681aa932c856ca58f1c2a21ef872db787c4c5d22b0a8c74d1ab71` |
| verification.txt | 5278 | `3720016cf0b8c59e0b093b5fd3cd3504727948585480ebbe71a89a423c423833` |
| verify.py | 6120 | `4c91cc31868259aff7f2084b24985dcf87bec0532968eec2d3a7f599553d985a` |
