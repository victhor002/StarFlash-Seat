# 实验 017 · SF-014-01 板载 USER 重复性复测

2026-12-30 15:35:37.316–15:37:04.274（UTC+8）。[016](../016_button_serial/EXPERIMENT.md) 首轮短按计数不足，复核人工标记、GPIO13 响应和软件消抖。**首轮 6 对，次轮 5 对。观察到一个只有一次低采样的候选被软件过滤。** 两轮各 6 对的目标仍有缺口，另在[实验 018](../018_button_guided/EXPERIMENT.md)引导按住后松开。

## 环境和方法

- 分支 feat/user-button，HEAD `a25e257dea2609ae69ebbf64d6b5f402c4b33241`，暂存为空。建档前用 `git status --short --branch -uall` 和两种 diff 统计，已有 5 份本任务文档修改，另有 015、016 未跟踪。
- 润和 HiHope HH-D01，WS63，规格书标称 4 MB Flash。沿用 [014](../014_button_build/EXPERIMENT.md) 的 OpenHarmony 5.1.0.108、nearlink_dk_3863、sdkv102 1.10.102、LiteOS 208.5.0、ohos-build 1.0.0、RISC-V GCC 7.3.0（ver105.010）。[015](../015_button_flash/EXPERIMENT.md) 所用副本包 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,836 字节，SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`。此次只读串口。
- Windows PowerShell 5.1.26100.10248，按本地 capture-invocation.txt 以 `powershell.exe -STA -NoProfile -NonInteractive -Command` 加载 capture-command.txt。脚本检查 BurnTool 已退出、CH340K COM6 正常，115200、8N1、无流控，DTR/RTS 关。保存原始字节、每块时间与偏移、33 个标记和会话元数据。串口关闭，脚本退出 0。
- 复用 016 的两轮 RST、READY、空闲、5 次短按、1 次长按和尾部静置程序。屏幕提示每次先按左侧 USER 约 0.3–0.5 秒或长按约 3 秒，完全松开再确认，每次只做一次。每轮目标为 6 对 PRESS/RELEASE 和一次 LONG。
- 工作树运行 `python3 .local/experiments/017_button_repeat/verify.py`，输出 verification.txt，复跑 cmp 一致。86.957 秒，223 个接收块完整覆盖 14,903 字节，时间有序，偏移连续。沿用 016 分段与逐次比对方法，两次 boot. 前各排除 1 条 STATUS。板端 ms 差用于计算确认时长。

## 实测结果

两轮各有一次 UART 初始化、调度器启动和 SF-014-01 USER 启动（原始第 49、190 行），pin=13、active=0、debounce_ms=30、long_ms=1000。初始高，跨 2 个轮询间隔、50 ms 后 READY，seq 连续，poll 与 ms 递增。首末报告估算周期分别 20.005、20.007 ms。

| 轮次 | seq | RAW / STATUS | PRESS / RELEASE / LONG | 短按 1–5 的确认时长（ms） | 长按时长 / LONG 距 PRESS（ms） | 首尾静置（ms） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1–75 | 13 / 48 | 6 / 6 / 1 | 180、260、240、220、220 | 2701 / 1000 | 5119 / 5217 |
| 2 | 1–57 | 13 / 32 | 5 / 5 / 1 | 仅 RAW、180、180、180、260 | 2320 / 1000 | 5107 / 5207 |

- 第二轮第 1 次提示在主机 58621–62028 ms。seq 9 为 poll 341、6986 ms、RAW 低，seq 10 为 poll 342、7006 ms、RAW 高。seq 11–14 均为高 STATUS。直至下一次操作均无 PRESS、RELEASE 或 LONG。低样本只有一个，未达到连续 3 次且跨度至少 30 ms 的门限。脚本标出的两条 unconfirmed 是这一次低候选和返回原有释放态的高 RAW。20 ms 是相邻采样间隔，触点实际闭合时长与反转原因未知。
- 其余 11 对均在提示与确认点击之间，按下低、释放高。22 次确认距最近 RAW 均跨 2 个轮询间隔，其中 21 次 40 ms、一次 39 ms。最短释放间隔分别为 4280、3241 ms。各长按仅一次 LONG，首尾静置无按键事件。实际短按确认时长均低于提示参考值。未测量电压或硬件去毛刺前的波形。
- 两轮各见早期 Flash Init Fail 0x80001341，随后 SSB Flash Init Succ 与 flashboot 1.10.102。每轮 IRQ 53、46 各一次 0x2000904，thread[11] func null 一次，LittleFS 格式化 -28、挂载 -84、fs init failed 各一次，打开失败三次，osal_kthread_set_priority 参数错误两次。Q-013 持续，未见按键配置失败、INVALID、读异常、任务创建失败或意外重启。

## 本地证据

原件保存在 `.local/experiments/017_button_repeat/`，checksums.sha256 覆盖下列文件。公开摘要省略主机路径、设备标识、完整串口字节和操作记录。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-153537-296.csv | 11014 | `53512d2a4f1a009baa8016d37dff853c5ab4d967ac0850be25a0cfd46557d54b` |
| 20261230-153537-296.events.csv | 2018 | `e465725f75c5e14fe9a3c93f97e397ffec8a8f18f627f2e78f6cd021154ecee6` |
| 20261230-153537-296.json | 327 | `ac329106a3545f1142cf2a06564507e0de76ae65622f09f0d8ebe99fe0f95a4e` |
| 20261230-153537-296.raw | 14903 | `1dc41212f081b871cab9fee328af892ca8d3c253bd5938c7ad73158e66b0bd1b` |
| capture-command.txt | 8337 | `9a7de03d0a4fde9a2d5c5d5bf50ffdf37014a7d27d3e89657fc3464bde141b05` |
| capture-invocation.txt | 233 | `f79d4873a9a6e41dcc17ce4dbfcad676b6348ef1aa49dd6a5f6371e630adfabe` |
| capture-output.txt | 706 | `668be04b683433a01032344d7b2e98efb0d76838192f938e92096a334e0d69d3` |
| initial-state.txt | 876 | `47abcdb50cacf6af9f47f72b599de4057cfb5be7c65b1c1eb7ed5073152aa531` |
| verification.txt | 5510 | `1bbfb9f992ef044d6ddce7121e781be6ebe9e1b761e4554d57b82045c1ce4f5f` |
| verify.py | 6120 | `4c91cc31868259aff7f2084b24985dcf87bec0532968eec2d3a7f599553d985a` |
