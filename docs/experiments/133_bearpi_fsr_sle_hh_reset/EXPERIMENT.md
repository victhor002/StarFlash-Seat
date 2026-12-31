# 实验 133 · HH-D01 复位恢复配对与原固定帧

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。FSR 断开，GP10 空脚。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 segment.py 起始ticks 结束ticks 验证六处帧长、内容、序号和确认。

针对 [131](../131_bearpi_fsr_sle_open/EXPERIMENT.md) 的重试上限，22:27:06.124–22:28:12.905 双口记录，365/626 块。22:27:40.872 收到 HH 启动，22:27:42.839 点击。唯一 SF-D5-HH-CLIENT-04，Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警后有 rf cali OK。小熊派保持运行，3310 次全高，10–63 ms、均值 20.13962 ms、中位 20 ms，无超 80 ms、漏批、读错、失效、误有载。

两轮配对成功，服务 0xABCD、属性 0x1122、ops=0xD、CCCD=1。HH 板时 2131 ms 首组完成，随后按原设计主动断开，Server 90181→90941 ms 恢复广播，HH 2156→4281 ms 重新完成一组。ticks 1239839500000–1239840400000 与 1239860800000–1240130296882 分别验证 1 和 25 组，数据写确认 26 次，另有 CCCD 确认 2 次。读回、通知、完整组均 26，序号 1–26。整组首轮 66 ms，第二轮平均 66.8 ms。无配对拒绝、错配和超时。

## 归档

.local/experiments/133_bearpi_fsr_sle_hh_reset 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1674 | eba1fed661df69c5e44b20931e2c061f1049395feba756f3600e381cee7cb905 |
| COM6.raw | 32110 | cb99a2ec54e3ae38eabdc0b549327e938d5460cfddd9232086d57c6cdac842e0 |
| COM6.csv | 23381 | 36ae46d4a8e96db1be28681b540ac04297e9077014687231f54c42e66a7f44f8 |
| COM7.raw | 34069 | 9d335f2cf04d63d006bc8646cff23eca0787f3cd6f29792476ced9dbb688bc9c |
| COM7.csv | 39783 | 348a6f55d002d9ff190dbe712257e3aa88bea57dd846648dd7b0e081a91769f8 |
