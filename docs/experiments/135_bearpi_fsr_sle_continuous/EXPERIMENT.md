# 实验 135 · FSR 两轮按放及固定帧连续共存

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。唯一 FSR402B 经两根母对母线直连 GP10 和 GND，圆片平放，无板间信号线。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 segment.py 起始ticks 结束ticks 验证六处帧长、内容、序号和确认。

## 方法

运行私有 wire-command.txt，22:29:40.508 确认小熊派断电且 COM7 消失，22:30:21.516 确认复接并仍断电，随后提示上电，22:30:36.044 确认，两端枚举正常。双口重叠 22:31:00.054–22:33:23.631，143.58 s。COM6/7 分别 1263/1662 块。22:31:05.127 点击开始，指腹按圆心、保持、松手各两次。后续按每批十个电平全相同且连续至少 1600 ms 自动确认。两板全程运行。段校验 ticks 1241803074052–1243240000000。python3 phase.py 用 Server 板时划分接收、预期读值及通知。

## 结果

- 7090 个样本，seq 1481–8570，高 6133、低 957。10–51 ms，平均 20.2391 ms，中位 20 ms。无漏批、超 80 ms、可见读错或软件注入。142 条 H 从首条到末条均 lost=1，窗口内没有新增失效。开口时板时约 30 s，较早的失效原因不在该窗口内。
- 板时 ms 从首次低到有载、首次高到空载分别为 48909→49309（400）、62480→62640（160）和 76080→76491（411）、81850→82011（161）。第 2 次低的处理时刻为 76081。持续低 13.571、5.770 s，误释放 0；高 18.610、13.600、至少 91.924 s，额外有载 0。
- Client seq 121–249，Server 收写、预期读值和通知分别按最初松手、第一段稳定低、松手、再次按下待定、第二段稳定低、最终松手分为 17、12、12、1、5、82 组。各阶段合计 129 组全匹配。释放判定窗口短于发帧周期，窗口内无独立一组，前后连续。断链、错配、超时、非零返回均为 0。发帧间隔 1090–1140 ms，平均 1114.422 ms，写确认平均 21.605 ms，整组 51–99 ms，平均 72.233 ms，中位 72 ms。对照 [116](../116_sle_continuous/EXPERIMENT.md) 217/217 和整组 70.452 ms，均值差 1.781 ms。仅限本次应用观察，未测射频功率、误码率或天线选路波形。

## 归档

.local/experiments/135_bearpi_fsr_sle_continuous 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 2215 | 0f906a80c499522c1ba3e8048ed73cca3076d5a53efdf92f8533097ed8c3fc5b |
| COM6.raw | 94564 | e991c8e6c9aa9f8e360f740a48163e033a07ea7615aa0a7ec74d1542971b694b |
| COM6.csv | 81298 | fb4966e68013e46da313eefeb67d1b9565ff9c1ac7cee2ce3ccde2db61afb8e4 |
| COM7.raw | 101472 | cea6b7a2f64e1a9796c29c34bdd400f75a1ce726a2e48d85195caf56b148699a |
| COM7.csv | 106815 | baba036fb8012d1242380621bfc21e6373d1c17315b70719c00b14cb59aed1b6 |
