# 实验 138 · HH 复位恢复接片共存与最终运行状态

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。唯一 FSR402B 经两根母对母线直连 GP10 和 GND，圆片平放，无板间信号线。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 segment.py 起始ticks 结束ticks 验证六处帧长、内容、序号和确认。

[137](../137_bearpi_fsr_sle_gen8/EXPERIMENT.md) 后小熊派持续运行，仅复位 HH。22:36:17.247–22:37:10.216，396/564 块，22:36:33.839 收到启动，22:36:35.144 点击。HH 唯一 SF-D5-HH-CLIENT-04，保留 Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警。无访问异常。小熊派完整批 2620 次全高，10–63 ms、均值 20.14624 ms、中位 20 ms，无漏批、读错、失效、超 80 ms 和误有载。末条 H 开机累计 5106 高，EMPTY。

两次配对、发现服务 0xABCD 与属性 0x1122、ops=0xD、订阅均成功。HH 2131 ms 完成首组后按原设计主动断开，2156→4181 ms 重新完成一组。Server 69820→70600 ms 恢复广播。ticks 1245168900000–1245170150000 和 1245189700000–1245502000000 分别验证 1 和 29 组，整组首轮 74 ms、第二轮平均 67.517 ms。全窗 seq 1–30，数据写确认、读回、通知和完整组均 30，另有订阅确认 2 次。无错配、超时、配对拒绝或其它非零返回。结束时固定帧通信正常，双口已关闭。

## 归档

.local/experiments/138_bearpi_fsr_sle_restore 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1674 | 83207fa80976a6a38d7eb66a247f061e58ff4d6c64759119bf4303cc7eb51894 |
| COM6.raw | 34389 | ecfef901510adbe8a3fbc471a1d3017ecf476fef706293e04f92d779e1e16f40 |
| COM6.csv | 25374 | 849b68db7aeb39a0b4c59eccba3b6d6d768abdf18ecac44d49071f110d5e209e |
| COM7.raw | 31117 | 0324e1cb6189819907ab7c4eaa7751b905b7a1cf9776ac6e524cdb46d341c70b |
| COM7.csv | 35847 | 55e96c485434b591796269975f48dcf4edd7f00611c199f111a6e4bce7e2897a |
