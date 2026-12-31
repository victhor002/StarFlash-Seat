# 实验 136 · 实片松手，复位后重建采样和自动重连

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。唯一 FSR402B 经两根母对母线直连 GP10 和 GND，圆片平放，无板间信号线。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 segment.py 起始ticks 结束ticks 验证六处帧长、内容、序号和确认。

22:33:55.304–22:34:42.293，COM6/7 各 352/540 块，HH 持续运行。22:34:03.168 收到小熊派启动，22:34:04.228 点击。唯一标识，32 ms 读回 0/0/0，39 ms 为 0/0/3，方向上拉及两任务返回 0。既有 Flash Init Fail、IRQ 53/46、thread[11] 与两条优先级告警，HH 停启报 IRQ 46，未见崩溃。

复位前 380 次全高，10–40 ms，均值 20.1847 ms，延续 135 的 lost=1。复位后 1880 次全高，10–62 ms、均值 20.19212 ms，首样 388→548 ms，160 ms 判 EMPTY。两段中位 20 ms，超 80 ms、漏批、读错、误有载和新增失效均为 0。

- 复位前 ticks 0–1243633000000，seq 22–28 通过 7 组，均值 59.429 ms。首次发 29 未完成。小熊派板时 227、6748 ms 广播回调成功。HH 386381 ms 断开，388161 ms 配对拒绝，停启补注册后 389871 ms 配对成功。发现 0xABCD、0x1122、ops=0xD，订阅确认后重发 29，在 390117 ms 完成，断开至首组 3736 ms。
- 恢复段 ticks 1243719300000–1244025000000，seq 29–56 共 28 组，写确认均值 18.679 ms，整组 66 ms。全窗发 36、服务端收 35，数据写确认、读回、通知、完成各 35，另有一次订阅确认。无错配和应用超时。

## 归档

.local/experiments/136_bearpi_fsr_sle_wired_reset 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1674 | 2bd39b88626d5d48e08db3f24295524e9b70d0b909d4fa004cede86fdcbc9958 |
| COM6.raw | 28938 | 6600e20dcd955d1ea0bddc5eba8d964f118b510cdefaa18c70522dcafbc3549c |
| COM6.csv | 22453 | 1bc64d8bb8ef84524b73e0c054d07a41ecb5a4705eb69aa19e9f5f1c2253c062 |
| COM7.raw | 34770 | 22cd9d0eb85b05ebda2610ba1e23b547b3c8a072ad3eee85c797049cbeaefb71 |
| COM7.csv | 34336 | 2dd3994530e7d2dd6ab4e88b1ed49393e79e8a1cea514b227a9ed48eb4d1ef2f |
