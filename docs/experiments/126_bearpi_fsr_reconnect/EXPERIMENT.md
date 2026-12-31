# 实验 126 · 断电复接、三轮响应和真实连续未定失效

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，D5.4 文档修改中，独立应用、测试与实验记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，CH340 COM7，用户确认断电后以两根母对母线直连 GP10、GND 与唯一 FSR402B 两端。HH-D01 COM6 保持 109，两板各自 USB，无板间信号线。固件 [118 SF-D5-BEARPI-FSR-01](../118_bearpi_fsr_build/EXPERIMENT.md)，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg，1312532 B，SHA-256 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a。

工作树根执行 .local/experiments/126_bearpi_fsr_reconnect/COM7-command.txt 内的 powershell.exe -NoProfile -NonInteractive 命令。Windows PowerShell 5.1.26100.10248 核对 CH340 COM7 后只读 115200 8N1、无流控、DTR/RTS 关。置顶弹窗记录提示、点击确认和关口时间。私有同编号目录执行 python3 analyze.py > analysis.txt，WSL2 Python 3.10.12 核对 UTC、10 MHz Stopwatch ticks、相对毫秒及连续字节偏移，共 3067 块。采用板端 S 行的采样时间，READY 取首次满足窗口的样本，人工点击与电平变化分别记录。

## 操作与结果

在私有目录用 wire-command.txt 所列命令运行 wire.txt，wire-log.txt 记录 21:56:13.675 确认拔小熊派 USB 及 POW 灭，核对 COM7 消失。21:56:53.402 确认母母线接 GND、GP10 且仍断电后才提示上电，21:57:14.575 确认，双口枚举正常。21:57:40.647–21:58:45.429 只读，21:57:52.588 收到启动，21:57:56.610 复位点击，21:58:43.407 结束点击。中间按实际连续 3 秒低或高自动确认，再观察 1 秒。关口正常。

复位后唯一标识、0/0/0 → 0/0/3、设置与任务返回 0。既有 Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警。2599 次有效电平，高 1696、低 903，READY 2371、WAITING 227、LOST 1，真实读错、注入、丢号、超过 80 ms 间隔均为 0。间隔 13–21 ms，平均 19.9977 ms，中位 20 ms。初始高 189→361 ms，172 ms 建立 EMPTY。

| 轮 | 低 → 有载 ms | 延迟 ms | 高 → 空载 ms | 延迟 ms |
| --- | --- | ---: | --- | ---: |
| 1 | 9261 → 9661 | 400 | 14362 → 14541 | 179 |
| 2 | 19422 → 19822 | 400 | 24542 → 24702 | 160 |
| 3 早段 | 29662 → 30062 | 400 | 31102 → 31262 | 160 |
| 3 再按 | 36262 → 36662 | 400 | 37282 起反复跳变 | 未稳定 |
| 3 最后 | 38183 → 38702 | 519 | 42643 → 42803 | 160 |

首轮另有 60 ms 短低被过滤。前两轮稳定低段持续 5101、5120 ms，第三轮准备期间高 4100 ms 已判空载，后有短低 180、60 ms。板时 37282 至 38283 ms 高低反复，无一连续段够长，达到 1000 ms 未定上限后触发 timing，seq 1906 输出 LOST 和 UNKNOWN。下一样本 38302 ms 从头建立候选，400 ms 后稳定。该次真实失效由持续未定触发，采样间隔正常。最后低段长 4460 ms。无法单凭电平区分按压位置、接头和施力变化。

## 归档

.local/experiments/126_bearpi_fsr_reconnect 和主树 .local/backups/20261231-seat-sle 同名目录各核对 12 项。清单 932 B，SHA-256 65df6e0686af82e84512fd4be8ccc5adceabe0ef1050b76d4bf44d7767cc1120。

| 私有文件 | B | SHA-256 |
| --- | ---: | --- |
| COM7.raw | 65832 | a4c016db0fce2e9c60982560bca0d7397f357b3de6e7a0fc8377f45068a44e73 |
| COM7.csv | 195278 | 4ed6538d25daff73fbc6419aebd6ba620d3ea8802049bdee1fa00c1eead14df8 |
| COM7-console.txt | 1952 | 2ada9ea3dee60d1c86677a77b35fd96febf938e27fc4b3fdcbb08dd97b40fb7f |
