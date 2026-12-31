# 实验 127 · 复接后三轮手按与释放一致性

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，D5.4 文档修改中，独立应用、测试与实验记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，CH340 COM7，用户确认断电后以两根母对母线直连 GP10、GND 与唯一 FSR402B 两端。HH-D01 COM6 保持 109，两板各自 USB，无板间信号线。固件 [118 SF-D5-BEARPI-FSR-01](../118_bearpi_fsr_build/EXPERIMENT.md)，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg，1312532 B，SHA-256 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a。

工作树根执行 .local/experiments/127_bearpi_fsr_stable/COM7-command.txt 内的 powershell.exe -NoProfile -NonInteractive 命令。Windows PowerShell 5.1.26100.10248 核对 CH340 COM7 后只读 115200 8N1、无流控、DTR/RTS 关。置顶弹窗记录提示、点击确认和关口时间。私有同编号目录执行 python3 analyze.py > analysis.txt，WSL2 Python 3.10.12 核对 UTC、10 MHz Stopwatch ticks、相对毫秒及连续字节偏移，共 2183 块。采用板端 S 行的采样时间，READY 取首次满足窗口的样本，人工点击与电平变化分别记录。

## 操作与结果

21:59:11.337–21:59:57.826，针对 [126](../126_bearpi_fsr_reconnect/EXPERIMENT.md) 再次提示圆片平放、指腹稳压圆心、导线留松。21:59:17.618 收到启动，21:59:18.849、21:59:55.801 为首尾点击，中间按实测连续低或高 3 秒自动确认，再观察 1 秒。正常关口。唯一启动标识，0/0/0 → 0/0/3，配置与任务返回 0。既有 Flash Init Fail、IRQ 53/46、thread[11]、两条优先级告警。

1969 次，高 1367、低 602，READY 1862、WAITING 107，无读错、过期、漏号、间隔超过 80 ms。间隔 14–21 ms，平均 19.9975 ms，中位 20 ms。板时 188→361 ms 初判 EMPTY。

| 轮 | 低 → 有载 ms | 连续低 ms | 最终高 → 空载 ms |
| --- | --- | ---: | --- |
| 1 | 5821 → 6221 | 3980 | 9801 → 9961 |
| 2 | 15102 → 15502 | 3840 | 18942 → 19102 |
| 3 | 25942 → 26342 | 4120 | 30162 → 30322 |

三轮按下均 400 ms、最终释放均 160 ms。第 2 轮松手后 20422–20442 ms 短低未触发，20602 ms 重回 EMPTY。第 3 轮首次转高 30062 ms，仅维持 20 ms，随后低 80 ms，从首次转高到确认用 260 ms。三个持续低段内误释放为 0，稳定空载段额外判有载为 0。结合 122 长按、124 短触与带载复位、125 开路和 126 复接，独立数字手按达到共存复测入口。保留先前手势分段与接触敏感的限制。

## 归档

.local/experiments/127_bearpi_fsr_stable 和主树 .local/backups/20261231-seat-sle 同名目录各核对 9 项。清单 698 B，SHA-256 ed5041b12761f464c28271dcaf0d40988a393bddd27ac87157abe85610479be6。

| 私有文件 | B | SHA-256 |
| --- | ---: | --- |
| COM7.raw | 46460 | 1aad1ee6912b9e871f9b3eb5c7351f995ac05faa78732ab512cff4317ef6a12b |
| COM7.csv | 138769 | d7be04111b8f9dd734ca0c75ec2dd4cd915b313d1193796c967dc679ec59cffc |
| COM7-console.txt | 1950 | eb131f6191c60982c48b4072b9062335ffa39b6d943c842898854488e83b4c4d |
