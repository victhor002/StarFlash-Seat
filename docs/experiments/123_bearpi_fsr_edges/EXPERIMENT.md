# 实验 123 · 短触与带载复位首轮未捕获目标低电平

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，D5.4 文档修改中，独立应用、测试与实验记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，CH340 COM7，用户确认断电后以两根母对母线直连 GP10、GND 与唯一 FSR402B 两端。HH-D01 COM6 保持 109，两板各自 USB，无板间信号线。固件 [118 SF-D5-BEARPI-FSR-01](../118_bearpi_fsr_build/EXPERIMENT.md)，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg，1312532 B，SHA-256 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a。

工作树根执行 .local/experiments/123_bearpi_fsr_edges/COM7-command.txt 内的 powershell.exe -NoProfile -NonInteractive 命令。Windows PowerShell 5.1.26100.10248 核对 CH340 COM7 后只读 115200 8N1、无流控、DTR/RTS 关。置顶弹窗记录提示、点击确认和关口时间。私有同编号目录执行 python3 analyze.py > analysis.txt，WSL2 Python 3.10.12 核对 UTC、10 MHz Stopwatch ticks、相对毫秒及连续字节偏移，共 3967 块。采用板端 S 行的采样时间，READY 取首次满足窗口的样本，人工点击与电平变化分别记录。

## 操作与结果

21:32:28.963–21:33:52.985，提示松手复位、短触、快速按放、持续按住并复位、松手及再次按放。两次启动块于 21:32:38.251、21:33:25.456 收到，复位点击确认于 21:32:40.489、21:33:22.866。第二次确认早于实际启动。关口正常。每次启动均只有一个应用标识，配置 0/0/0 → 0/0/3，两任务返回 0。保留 Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警。均从 189 ms 首样高到 361 ms EMPTY，用时 172 ms。

| 复位段 | 样本 | 高 / 低 | READY / WAITING | 间隔范围 / 均值 / 中位 ms |
| --- | ---: | --- | --- | --- |
| 1 | 2309 | 2309 / 0 | 2300 / 9 | 13–21 / 19.9974 / 20 |
| 2 | 1334 | 1147 / 187 | 1269 / 65 | 13–21 / 19.9947 / 20 |

两段真实读错、漏号、失效、超过 80 ms 间隔均为 0。短触、快按及复位前保持提示期间全高，短触过滤和带载启动缺少目标输入。第二段末尾按住提示中有两次完整响应，板时 ms 分别为低 16262→16662、高 17762→17922，低 18002→18402、高 20242→20402。低均用 400 ms，高均用 160 ms，中间高 240 ms。无法根据点击区分施力变化与接触变化。后续按实际信号触发复验。

## 归档

.local/experiments/123_bearpi_fsr_edges 和主树 .local/backups/20261231-seat-sle 同名目录各核对 9 项。清单 698 B，SHA-256 7075f6c1910cb1c954c5d0bbb204f411b03634b9ce73bad14b250e60b611f94b。

| 私有文件 | B | SHA-256 |
| --- | ---: | --- |
| COM7.raw | 82649 | 63e4eb0ee0f24081edb8ca9e1236de9bc41b7180a09285efbfaa1686138e3f75 |
| COM7.csv | 252952 | a67c3e22c64dd2966da56f1754a00b16785ac72cb269f46596e552b2a705eaf3 |
| COM7-console.txt | 1952 | 03443bd09b4b352578a3fc79ca4e334452956242d714234f557bed6443815f3e |
