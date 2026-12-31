# 实验 140 · 连续复位失败后仅复位 HH 恢复

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 532c4b6f7290067085858950b77804db071a1375，补测起始工作树干净，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。小熊派 CH340 COM7，HH-D01 CH340K COM6 使用 [109 SF-D5-HH-CLIENT-04](../109_sle_client_rebuild/EXPERIMENT.md) 产品 load_only 两项包，1387412 B，SHA-256 7ca07bc7e1f1741c324747b34bee9b52aefd14445a4e9519d34a118a209ca388。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。唯一 FSR402B 经两根母对母线直连 GP10 和 GND，圆片平放，无板间信号线。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 offset.py . 按双端原始字节起始偏移切分完整事务，复用 segment.py 验证六处帧长、内容、序号和确认。

延续 [139](../139_sle_consecutive_resets/EXPERIMENT.md)，小熊派持续运行。22:49:24.020–22:49:54.846，247/339 块，22:49:28.385 收到 HH 启动，22:49:29.784 点击，结束时双口释放。SF-D5-HH-CLIENT-04，早期 Flash、IRQ 53/46、thread[11]、优先级提示，未见访问异常。两轮配对、发现服务 0xABCD、属性 0x1122、订阅均成功。HH 1781 ms 完成首组，随后主动断开，1806→3831 ms 再完成一组。小熊派 62820→63580 ms 恢复广播。

完整帧核对 offset.py 参数 13679,14275,2675,3057 15824,29850,4792,20077，首组 85 ms，后 20 组均值 71.85 ms。1–21 写入、读回和通知均 21 次，无非零状态、错配和超时。完整批 1530 次全高，中位 20 ms，10–62 ms，平均 20.19032 ms。无漏批、读错、失效和超 80 ms。

## 归档

.local/experiments/140_sle_client_recovery 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1676 | 813219c3a2059d0495e71d464cba5c395be3b221f02caa3ecccc746fe71c687f |
| COM6.raw | 29911 | 94d90b1ad90928963e8362573be9859dfdad79cc2974c95619600b7eb113957f |
| COM6.csv | 15668 | d481293cf80925f924cb7fb1d306dccd512cbf6e62df7b340c5e405da0ed50dd |
| COM7.raw | 20077 | 26ecc961ceb0ef2c0da35d31a11d783f6ac852a5a28f37ae438d128231da1af7 |
| COM7.csv | 21418 | 3fff96d93991bf50c8e30fbf529e3623fe9f4a926e98c4bf3ec4825d53a14e41 |
