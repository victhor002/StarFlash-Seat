# 实验 018 · SF-014-01 屏幕提示松开的 USER 两轮验证

2026-12-30 15:38:15.844–15:39:45.824（UTC+8）。[017](../017_button_repeat/EXPERIMENT.md) 出现单个低样本，本次引导按住后再释放，验证稳定按压重复性。**两轮均有 6 对按下和释放。首轮有两次超过 1 秒的按压，各报一次 LONG。第二轮符合 5 短 1 长计划。**

## 环境和方法

- 分支 feat/user-button，HEAD `a25e257dea2609ae69ebbf64d6b5f402c4b33241`，暂存为空。建档前用 `git status --short --branch -uall` 和两种 diff 统计，已有 5 份本任务文档修改，另有 015–017 未跟踪。
- 润和 HiHope HH-D01，WS63，规格书标称 4 MB Flash。沿用 [014](../014_button_build/EXPERIMENT.md) 的 OpenHarmony 5.1.0.108、nearlink_dk_3863、sdkv102 1.10.102、LiteOS 208.5.0、ohos-build 1.0.0、RISC-V GCC 7.3.0（ver105.010）。[015](../015_button_flash/EXPERIMENT.md) 所用副本包 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,378,836 字节，SHA-256 `6bc7fa3eb54a5f429422c87b4ae5b1f945eb93d5fec4d8d83cb2e970d69f711b`。此次只读串口。
- Windows PowerShell 5.1.26100.10248，按本地 capture-invocation.txt 以 `powershell.exe -STA -NoProfile -NonInteractive -Command` 加载 capture-command.txt。脚本检查 BurnTool 已退出、CH340K COM6 正常，115200、8N1、无流控，DTR/RTS 关。保存原始字节、每块时间与偏移、33 个标记和会话元数据。串口关闭，脚本退出 0。
- 两轮均按 [016](../016_button_serial/EXPERIMENT.md) 的 RST、READY、空闲、5 短 1 长、尾部静置顺序执行，屏幕提示按住左侧 USER。主机收到低 RAW 完整行后，短按等待 150 ms、长按等待 2700 ms 再提示松开，松开后点击完成。等待低 RAW 的上限为 16 秒。12 次均触发提示，capture-output.txt 中提示与收到低 RAW 的间隔为 155–160、2708–2710 ms。提示依赖串口，无法独立测量物理按压时长。
- 工作树运行 `python3 .local/experiments/018_button_guided/verify.py`，输出 verification.txt，复跑 cmp 一致。89.979 秒，238 块连续覆盖 15,557 字节，时间有序。两次 boot. 前各排除 3、1 条 STATUS。沿用 016 的分段、主机操作窗口与板端 ms 差判据。

## 实测结果

原始第 51、198 行各有一次 SF-014-01 USER 启动，pin=13、active=0、debounce_ms=30、long_ms=1000。各有一次 UART 初始化和调度器启动。初始高，跨 2 个轮询间隔、50 ms 后 READY。seq 连续，poll、ms 递增，首末报告估算平均周期分别为 20.005、20.007 ms。

| 轮次 | seq | RAW / STATUS | PRESS / RELEASE / LONG | 前五次确认时长（ms） | 第六次确认时长（ms） | 首尾静置（ms） |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | 1–80 | 13 / 52 | 6 / 6 / 2 | 3821、960、860、480、380 | 3040 | 5108 / 5206 |
| 2 | 1–58 | 13 / 31 | 6 / 6 / 1 | 380、360、400、360、200 | 3180 | 5114 / 5205 |

- 第一轮首个短按提示窗口内，seq 14 PRESS 在 10306 ms，seq 16 LONG 在 11306 ms，seq 20 RELEASE 在 14127 ms。实际确认持续 3821 ms，另一次长按在第六个窗口。三次超过门限的按压均只报一次 LONG，距 PRESS 均为 1000 ms。960、860 ms 两次均无 LONG。第一轮未按原计划完成 5 短 1 长，另记[实验 019](../019_button_confirm/EXPERIMENT.md)单轮补采。
- 12 对均在各自提示与完成点击之间。按下低、释放高，24 个确认事件相对最近 RAW 跨 2 个轮询间隔，22 次为 40 ms，另各一次 39、41 ms。两轮最短释放间隔为 3680、2320 ms，静置无按键事件。无额外 RAW 反转，未测量电压和机械抖动波形。
- 两轮各见早期 Flash Init Fail 0x80001341，随后 SSB Flash Init Succ 与 flashboot 1.10.102。每轮 IRQ 53、46 各一次 0x2000904，thread[11] func null 一次，LittleFS 格式化 -28、挂载 -84、fs init failed 各一次，打开失败三次，osal_kthread_set_priority 参数错误两次。Q-013 持续，未见按键配置失败、INVALID、读异常、任务创建失败或意外重启。

## 本地证据

原件保存在 `.local/experiments/018_button_guided/`，checksums.sha256 覆盖下列文件。公开摘要省略主机路径、设备标识、完整串口字节和操作记录。

| 原件 | 字节 | SHA-256 |
| --- | ---: | --- |
| 20261230-153815-823.csv | 11736 | `915861c0d4be9a51baef189e63603da909d335e43a2cdf593ef6ac13b9301ce6` |
| 20261230-153815-823.events.csv | 2018 | `f6e3c9193693316c4be36a77cf5dfed90056a7853e7010ff8f4d8c730064ed34` |
| 20261230-153815-823.json | 327 | `0b48215428ffcba84a87ee24d0ae656aef8b8d0759b670b49677cf76439fb83a` |
| 20261230-153815-823.raw | 15557 | `932a4bac0cb48313a32f847979e055d063a833fc762993992b8bb400db799e60` |
| capture-command.txt | 9084 | `d44cc4dca8ed32cb334bcfbd31792750948bf6c39205c4ac750ecd7abe51d27b` |
| capture-invocation.txt | 233 | `8ee0683678a18100b5dc6cc42b161a0a646117d8fcf99f7db0baae48201e4ead` |
| capture-output.txt | 1194 | `98448b6ea34b1686e558eaa3e0e445cf10928722a85cda6a538b7399cd5ad694` |
| initial-state.txt | 928 | `22f45a3c6a54d4291f63628c8109c44fd2a634e9603232030be0c4acc4a4b60d` |
| verification.txt | 5465 | `ee4eb383d1d890d07141f5ad63cec0d35f3e86218d81ef73a8a4f486a16c8d48` |
| verify.py | 6120 | `4c91cc31868259aff7f2084b24985dcf87bec0532968eec2d3a7f599553d985a` |
