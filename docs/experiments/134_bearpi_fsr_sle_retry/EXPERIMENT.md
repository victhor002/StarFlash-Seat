# 实验 134 · HH 已复位后复测小熊派 RST 自动恢复

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。 小熊派 CH340 COM7，HH-D01 CH340K COM6 保持 109。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。FSR 断开，GP10 空脚。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 segment.py 起始ticks 结束ticks 验证六处帧长、内容、序号和确认。

22:28:30.336–22:29:10.022，293/319 块。小熊派 22:28:36.996 收到重启，22:28:37.957 点击，HH 持续运行。启动标识和 0/0/0 → 0/0/3 正常，配置与任务返回 0。既有 Flash Init Fail、IRQ 53/46、thread[11] 及两条优先级告警，HH 停启报 IRQ 46。板时 318→498 ms 建立 EMPTY，180 ms。复位前 320 次全高，10–40 ms、均值 20.21944 ms。复位后完整批 1580 次全高，10–52 ms、均值 20.18429 ms，另见 H 行累计 1583 高。中位均 20 ms，无漏批、读错、过期、超 80 ms 和误有载。

- 复位前 seq 43–48 共 6 组，整组均值 71 ms。首次发 49 在小熊派复位后未获确认。HH 板时 60228 ms 收到断开，61988 ms 一次配对拒绝，停启和补注册后 63868 ms 配对成功，服务发现及订阅恢复，64154 ms 完成重发 49，耗时 3926 ms。小熊派 227 ms 及 6778 ms 广播回调成功。恢复段 49–70 共 22 组，平均写确认 20.091 ms、整组 70.227 ms。总计发 29，服务端收 28，数据写确认、读回、通知、完成各 28，另有订阅确认 1 次。无错配和应用超时。
- 首次按主机 ticks 切段 0–1240371000000、1240459500000–1240694000000，帧数与内容一致，但脚本在排除启动、断开行处断言失败。末条通知和残缺的启动前日志同块，COM7 的多个连接事件亦在同一块内。保留首轮输出，按各端原始字节偏移复核。135 私有目录执行 python3 offset.py ../134_bearpi_fsr_sle_retry 0,4235,0,4571 7765,23298,11865,28647，沿用原帧断言，两段均通过，结果见 134-followup.txt。

## 归档

.local/experiments/134_bearpi_fsr_sle_retry 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1674 | c6fb559a5702eb53bac4eba36c192cca7009c316a65ba98493f386178d772286 |
| COM6.raw | 23359 | cb6ad55a6948280c42e707a9819570c45d02e4a54eab95266558c298aea78dde |
| COM6.csv | 18626 | 5e1333288e6adab4b682ad839dd3d24661cd53423192e0fd4c7b2dc459137638 |
| COM7.raw | 28647 | c58076268328202f1281ee8bb9d22d73779a01a87a402d5032d23fe622c1fd71 |
| COM7.csv | 20142 | 365e5ec9375e89e531cadd78a08fc555b1f9860b630b0d033feb2ad585320aa8 |
