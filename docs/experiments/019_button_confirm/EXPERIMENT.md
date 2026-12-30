# 实验 019 · SF-014-01 板载 USER 单轮补采

2026-12-30 15:40:48.937–15:41:19.574（UTC+8）。[018](../018_button_guided/EXPERIMENT.md) 首轮第一个短按窗口超过长按门限。本次按同一提示方法补采一轮，与 018 第二轮组成相邻两次复位的对照。**两轮各 5 次短按、1 次长按，均有 6 对 PRESS/RELEASE 和 1 次 LONG，满足 [014](../014_button_build/EXPERIMENT.md) 的事件及时序判据。**

## 环境和方法

- 分支 feat/user-button，HEAD `a25e257dea2609ae69ebbf64d6b5f402c4b33241`，暂存为空。建档前用 `git status --short --branch -uall` 和两种 diff 统计，已有 6 份本任务文档修改，另有 015–018 未跟踪。
- 润和 HiHope HH-D01，WS63，规格书标称 4 MB Flash。沿用 [014](../014_button_build/EXPERIMENT.md) 的 OpenHarmony 5.1.0.108、nearlink_dk_3863、sdkv102 1.10.102、LiteOS 208.5.0、ohos-build 1.0.0、RISC-V GCC 7.3.0（ver105.010）。[015](../015_button_flash/EXPERIMENT.md) 所用副本包 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,836 字节，SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`。此次只读串口。
- Windows PowerShell 5.1.26100.10248，按本地 capture-invocation.txt 以 `powershell.exe -STA -NoProfile -NonInteractive -Command` 加载 capture-command.txt。脚本检查 BurnTool 已退出、CH340K COM6 正常，115200、8N1、无流控，DTR/RTS 关。保存原始字节、每块时间与偏移、17 个标记和会话元数据。串口关闭，脚本退出 0。
- 仅做一轮。保持 USER 释放，按一次 RST。READY 后静置，依次完成 5 次短按和 1 次长按。收到低 RAW 后等待 150 或 2700 ms 提示松开，松开后点击完成，动作间留至少 1.3 秒，最后静置。capture-output.txt 记录短按提示间隔 156–158 ms、长按 2702 ms。提示以首次低 RAW 为基准。按压持续时间按板端 PRESS 至 RELEASE 计算。
- 工作树执行 `python3 .local/experiments/019_button_confirm/verify.py`，保存 verification.txt，复跑 cmp 一致。相对 018 仅调整轮数和标记数。30.637 秒，103 个接收块完整覆盖 6,653 字节，偏移连续、时间有序。排除 boot. 前 1 条 STATUS。各次动作都在对应提示与完成点击之间收到。

## 实测结果

原始第 49 行 SF-014-01 USER 启动，pin=13、active=0、debounce_ms=30、long_ms=1000。调试 UART 初始化和调度器启动各一次。初始高，跨 2 个轮询间隔、50 ms 后 READY。seq 1–57 连续，poll 与 ms 递增。首末报告估算平均周期 20.008 ms。15 条 RAW、28 条 STATUS、1 次 READY、6 对按下和释放、1 次 LONG。12 个边沿均在对应 RAW 后 2 个轮询间隔、40 ms 确认。最短释放间隔 2180 ms。

| 复位轮次 | 短按 1–5 的确认时长（ms） | 长按时长（ms） | LONG 距 PRESS（ms） | 首尾静置（ms） |
| --- | --- | ---: | ---: | --- |
| 018 第二轮 | 380、360、400、360、200 | 3180 | 1000 | 5114 / 5205 |
| 019 唯一一轮 | 420、260、300、201、220 | 2420 | 1000 | 5105 / 5232 |

两轮均空闲高、按下低、释放高。短按无 LONG，长按仅一次 LONG，首尾静置无按键事件。019 长按窗口内有一次额外低候选，逐条核对如下。

| seq | poll | 板端 ms | raw | 事件及含义 |
| --- | --- | --- | --- | --- |
| 42 | 978 | 19727 | 0 | RAW，开始低候选 |
| 43 | 980 | 19767 | 1 | RAW，第 3 个采样点已高，低候选作废 |
| 44 | 1000 | 20167 | 1 | STATUS，继续处于释放态 |
| 45 | 1015 | 20467 | 0 | RAW，重新计时 |
| 46 | 1017 | 20507 | 0 | PRESS，跨 40 ms 确认 |
| 48 | 1067 | 21507 | 0 | LONG，距 PRESS 1000 ms |
| 50 | 1136 | 22887 | 1 | RAW，开始高候选 |
| 51 | 1138 | 22927 | 1 | RELEASE，跨 40 ms 确认 |

seq 47、49 为低 STATUS。核验脚本的两条 unconfirmed 对应 seq 42、43。低到高两条 RAW 相隔 40 ms，第 3 个样本已反转，同值样本数不足，未生成多余事件。下一次低 RAW 距回高 700 ms，无法把两次低候选归为同一次机械抖动。

## 跨实验结论和限制

- [016](../016_button_serial/EXPERIMENT.md) 至 019 共 7 次复位、42 个操作提示窗口。其中 40 对确认事件，按下、释放均跨 2 个轮询间隔，80 个边沿中 39、40、41 ms 分别为 2、77、1 次。32 次确认时长低于 1 秒，8 次超过 1 秒，后者各一次 LONG（7 次延迟 1000 ms、1 次 1001 ms）。016 首轮有一个窗口无 RAW，[017](../017_button_repeat/EXPERIMENT.md) 次轮有一个窗口仅一次低采样。018 首轮完成两次实际长按。各轮独立保留，无法用提示次数推算物理漏报率。
- 已验证受测条件下的逻辑电平、双边沿确认、短候选过滤、长按去重与重复响应。轮询及 GPIO V150 硬件去毛刺影响可见波形，未独立测量电压、机械抖动时长或软硬件各自的去抖比例。
- 本轮见早期 Flash Init Fail 0x80001341，随后 SSB Flash Init Succ 与 flashboot 1.10.102。IRQ 53、46 各一次 0x2000904，thread[11] func null 一次，LittleFS 格式化 -28、挂载 -84、fs init failed 各一次，打开失败三次，osal_kthread_set_priority 参数错误两次。Q-013 持续，未见按键配置失败、INVALID、读异常、任务创建失败或意外重启。
- 015–019 的本地证据另存共享仓库 `.local/backups/20261230-button/` 下同名目录，逐目录核对 checksums.sha256 与原件。007、011、014 的原件及产物清单复核通过。

## 本地证据

原件保存在 `.local/experiments/019_button_confirm/`，checksums.sha256 覆盖下列文件。公开摘要省略主机路径、设备标识、完整串口字节和操作记录。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-154048-918.csv | 5027 | `dbcfff37da06a997e5827086660ba1832a1eaf679afc3d45ffd54c76556cdfae` |
| 20261230-154048-918.events.csv | 1036 | `2adb2733c64944b898dead5a0a6da8ec1996e1e05373f2e645cfdb29e8da3717` |
| 20261230-154048-918.json | 327 | `058dfbcbc5437b5a80af9673d52cf53f75687d582e6217cc0312377fc05716ad` |
| 20261230-154048-918.raw | 6653 | `a92b55aa7f35b03271f73bac6a1bf1447fafc266cb9ab5f66a9adbe164e02af3` |
| capture-command.txt | 9092 | `574070e51262efae34506dd71829c5f7e60ca2ed85c2ed12466bfc644cf094fa` |
| capture-invocation.txt | 234 | `8bc1b5cfd60944ec07aeeabcf7bdb075a9b92acf7168cf5e26dfd27f269e5454` |
| capture-output.txt | 605 | `b0b212ef122ebb78d5e769697dc17efdbaf33b2684ec8ee50b4c5151b7e9ef1a` |
| initial-state.txt | 1073 | `70479b1b2903224a42f9f82ac0a2cc457eba515aa0a8e8a8dcd891a9457d99fb` |
| verification.txt | 3134 | `c61ca36d955ccaa3ae6ae03e3ec6262c5517256f934dc4b84df313f9e2ab686c` |
| verify.py | 6119 | `ba9393e6ba57ffb3d82b811082a6eb29acbb1ea8377864f24fca2fca6d1ba70e` |
