# 实验 125 · 实片断电拆离后开路对照

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，D5.4 文档修改中，独立应用、测试与实验记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，CH340 COM7，用户确认断电后已从 GP10、GND 取下两根母对母线，FSR402B 与小熊派隔离。HH-D01 COM6 保持 109，两板各自 USB，无板间信号线。固件 [118 SF-D5-BEARPI-FSR-01](../118_bearpi_fsr_build/EXPERIMENT.md)，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg，1312532 B，SHA-256 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a。

工作树根执行 .local/experiments/125_bearpi_fsr_disconnect/COM7-command.txt 内的 powershell.exe -NoProfile -NonInteractive 命令。Windows PowerShell 5.1.26100.10248 核对 CH340 COM7 后只读 115200 8N1、无流控、DTR/RTS 关。置顶弹窗记录提示、点击确认和关口时间。私有同编号目录执行 python3 analyze.py > analysis.txt，WSL2 Python 3.10.12 核对 UTC、10 MHz Stopwatch ticks、相对毫秒及连续字节偏移，共 1110 块。采用板端 S 行的采样时间，READY 取首次满足窗口的样本，人工点击与电平变化分别记录。

## 操作与结果

先按私有目录 wire-command.txt 的 PowerShell 命令运行 wire.txt。21:54:16.352 确认只拔小熊派 USB、POW 灭，检查 COM7 消失。21:54:41.822 确认 GP10、GND 已拔且仍断电，随后提示插回 USB，21:54:52.002 确认，双 CH340 枚举正常。人工确认和端口观察见 wire-log.txt。

21:55:25.070–21:55:51.513 只读，21:55:30.555 收到 RST 启动，21:55:33.488 点击。上电至开口间未采集，统计从本次复位开始。唯一标识，0/0/0 → 0/0/3，方向上拉及两任务返回 0。见既有 Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警。COM7 正常关闭。

板时 188–20282 ms，1006 次真实读数，高 1006、低 0，READY 997、WAITING 9，读错、过期、漏号、超过 80 ms 间隔均为 0。间隔 14–21 ms，平均 19.9940 ms，中位 20 ms。首样高到 361 ms EMPTY 用 173 ms，此后无误有载。与 [120 空脚](../120_bearpi_fsr_open/EXPERIMENT.md) 和 [124 接片松手](../124_bearpi_fsr_trigger/EXPERIMENT.md) 同为高。开路时采样仍新鲜，过期机制无法识别该断线。

## 归档

.local/experiments/125_bearpi_fsr_disconnect 和主树 .local/backups/20261231-seat-sle 同名目录各核对 12 项。清单 932 B，SHA-256 b4c2cf99a436bee0cc0e3e8656a798384065a929b08e00da06c802ee50ceaef3。

| 私有文件 | B | SHA-256 |
| --- | ---: | --- |
| COM7.raw | 25449 | 1f314172841e100c5416226985860a8c4bdfc75bb8583e47f4d30d55ea4c9c25 |
| COM7.csv | 70116 | 30326db476ddfc500d4e996f05cbbcbc9eae42c1b3891859fdc002d7358f53b9 |
| COM7-console.txt | 557 | 2bfdd68039deb36485055aad4466081c413ad7328472b73d29ee737c89e5196a |
