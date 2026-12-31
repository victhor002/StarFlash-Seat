# 实验 131 · 共存空脚，首次小熊派复位后配对达重试上限

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。FSR 断开，GP10 空脚。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 segment.py 起始ticks 结束ticks 验证六处帧长、内容、序号和确认。

22:25:17.790–22:26:50.104，最后下载见补登的 [132](../132_bearpi_fsr_sle_second_flash/EXPERIMENT.md)。小熊派 22:26:12.964 启动，22:26:15.036 点击，HH 持续运行。COM6/7 分别 610/1056 块。COM7 唯一标识、0/0/0 → 0/0/3、设置与任务返回 0，初始 UNKNOWN，板时高 298→478 ms 确认 EMPTY。保留 Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警，HH 停启又报 IRQ 46。未见异常崩溃。

- 复位前后均全高，分别 2720 次、10–41 ms、均值 20.24568 ms，以及 1780 次、14–63 ms、均值 20.22541 ms。中位 20 ms，无漏批、超 80 ms、读错、失效和误有载。复位后 226 ms 首次广播成功，共 11 次广播确认。
- 全窗写入与确认 50 次，读回、通知、完成各 49。复位前 ticks 0–1238929000000，seq 16–64 全部通过，平均写确认 21.857 ms、整组 71.612 ms。seq 65 读请求在途时复位，Server 请求行中断，未收到对应读回和通知。
- HH 板时 7724615 ms 断开，gen 9–18 十次 pair_cb 0x8000600F，首次拒绝后观察到一次停启与补注册，gen 11 另有 disconnect 0x8000600A。7743526 ms 达到 retry limit，未见帧错配或应用超时。与 [113](../113_sle_server_recovery/EXPERIMENT.md) 有差异。此时 GP10 空脚，HH 已运行约 7725 s，gen 8 进入本次断链，先复位 HH 比较。

## 归档

.local/experiments/131_bearpi_fsr_sle_open 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1600 | 085632ea450d21f272f11c97c1d9ca2001a622a45eb04a0ff0885ab929b905a8 |
| COM6.raw | 45019 | 2ae55cd3a1245f760e33f1884df657d4c58ec104e11afba2afa92a6283054c70 |
| COM6.csv | 38940 | 371cc425b6357d6378c5ed71a45d1c3b84a076ce58e5777b27fd582db89bd05b |
| COM7.raw | 62760 | 05fe77ecb68beafc0cf78e48fa37b0821e1d3f0767c6948179182b1fd326c026 |
| COM7.csv | 67417 | 2fe5ac50dd3256949d90a334b71bbc85a6c3762993401e8f409da7c3e9cdaf28 |
