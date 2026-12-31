# 实验 137 · 接片复测 HH 从 gen=8 断开后达重试上限

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。唯一 FSR402B 经两根母对母线直连 GP10 和 GND，圆片平放，无板间信号线。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 segment.py 起始ticks 结束ticks 验证六处帧长、内容、序号和确认。

针对 [131](../131_bearpi_fsr_sle_open/EXPERIMENT.md)，保持同一 HH 开机，再次从 gen=8 对小熊派 RST。22:35:18.130–22:36:04.135，194/488 块，22:35:26.288 收到启动，22:35:28.079 点击。小熊派唯一标识，0/0/0 → 0/0/3，配置和任务返回 0，Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警，HH 停启报 IRQ 46。无访问异常。

复位前 390 次高，10–39 ms、平均 20.18252 ms。复位后完整批 1810 次高，16–68 ms、平均 20.22167 ms，末条 H 累计 1816 高。348→528 ms 用 180 ms 建立 EMPTY。中位 20 ms，漏批、超过 80 ms、读错、失效和误触发均为 0。复位前 ticks 0–1244462500000，seq 89–95 七组全匹配，写确认均值 20.143 ms，整组 67.286 ms。第八次发送 96 未确认，读回及通知各七次。

小熊派 227 ms 广播成功，共 11 次广告确认，10 次连接后断开。HH 板时 469505 ms 断开，gen 9–18 均配对拒绝 0x8000600F。471529 ms 停用回调成功，471539 ms 启用成功，471541 ms 请求传输回调补注册。继续拒绝，488335 ms 达 retry limit。未到发现和数据传输，无应用超时或错配。与 131 一样停在配对阶段，此次 HH 仅运行约 470 s。link.c 的 generation 用于记录，client.c 的 role_reset 每次故障仅允许一次停启，完整组成功后清失败预算。两例不能证明代次本身导致失败，重试上限按原设计保留。

## 归档

.local/experiments/137_bearpi_fsr_sle_gen8 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1599 | 21c9bddfb79fc0fba4be9fce6b3bfbbf30bf174a5b9b0e3c61b27ab95ea9e9a2 |
| COM6.raw | 13307 | 273dc1519fe5fe20f5405bf1eceb3b771f72aa14cd3d5fc8fd53e2e42933a2b7 |
| COM6.csv | 12245 | 7c326f42c88281b213113c0bc799feb2d82af9f9c76b207ffe3759bc10b0abe1 |
| COM7.raw | 29712 | 5325b64dcb56997d58b0ee044e342db815c06715feae5da3ac7eec543be05a7a |
| COM7.csv | 31023 | c27451886a0c0fae8ece147feb6181f3dfc029ca5d3bfcdd164f4ac6582236c2 |
