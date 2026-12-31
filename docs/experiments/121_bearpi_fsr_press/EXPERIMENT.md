# 实验 121 · 小熊派 GP10 首次实片手按与保持偏差

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，D5.4 文档修改中，独立应用、测试与实验记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，CH340 COM7，用户确认断电后以两根母对母线直连 GP10、GND 与唯一 FSR402B 两端。HH-D01 COM6 保持 109，两板各自 USB，无板间信号线。固件 [118 SF-D5-BEARPI-FSR-01](../118_bearpi_fsr_build/EXPERIMENT.md)，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg，1312532 B，SHA-256 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a。

工作树根执行 .local/experiments/121_bearpi_fsr_press/COM7-command.txt 内的 powershell.exe -NoProfile -NonInteractive 命令。Windows PowerShell 5.1.26100.10248 核对 CH340 COM7 后只读 115200 8N1、无流控、DTR/RTS 关。置顶弹窗记录提示、点击确认和关口时间。私有同编号目录执行 python3 analyze.py > analysis.txt，WSL2 Python 3.10.12 核对 UTC、10 MHz Stopwatch ticks、相对毫秒及连续字节偏移，共 4731 块。采用板端 S 行的采样时间，READY 取首次满足窗口的样本，人工点击与电平变化分别记录。

## 观察

21:27:13.475–21:28:54.697，完成 9 步，释放 COM7。复接 USB 后开口时已在运行，初始停采注入和恢复在 RST 前的 5512 B 内，单独排除。松手 RST 的启动块 21:27:20.219，操作者确认 21:27:23.763。唯一固件标识，GPIO 输入、上拉和两任务均返回 0，读回由 0/0/0 变为 0/0/3。板时 188 ms 首样，361 ms 首次 EMPTY。既有早期 Flash、IRQ 53/46、thread[11] 和两条优先级告警，未见访问异常。

复位后 4682 次采样，高 3891、低 791，READY 4553、WAITING 129。无读错、丢号、过期或间隔超过 80 ms。间隔 14–21 ms，均值 19.9994 ms，中位 20 ms。下表均为板端毫秒，箭头从连续段首样指向首个 READY。

| 提示 | 低 → PRESENT | 高 → EMPTY | 连续低时长 |
| --- | --- | --- | ---: |
| 轻按 | 15262 → 15662 | 20482 → 20642 | 5220 |
| 正常 1 | 30342 → 30742 | 40123 → 40283 | 9781 |
| 正常 2 | 无低样本 | 保持高 | 0 |
| 正常 3 | 64084 → 64484 | 64684 → 64863 | 600 |

轻按早期另见 40、101、20、59 ms 的低段，均未确认有载。正常 2 提示至点击松手为主机相对 52845–67228 ms，全段高。正常 3 在主机 71486 ms 读到低、72086 ms 读到高，72402 ms 才点击按住确认。后续保持窗口全高。末段连续高至少 29121 ms。三次稳定低均在 400 ms 确认，释放分别为 160、160、179 ms。最后一次判定日志处理时刻为 64864 ms，采样时刻为 64863 ms。

**保持与重复性未通过**。按压位置、施力与接触条件未独立测量。保留原参数和接线，下一轮为操作者提供实时电平和连续时长反馈。

## 归档

.local/experiments/121_bearpi_fsr_press 和主树 .local/backups/20261231-seat-sle 同名目录各核对 9 项。清单 698 B，SHA-256 ecba940cca6bc4e2c2963f2d632a848e96c6ed649d994d105be28918d6294ce5。

| 私有文件 | B | SHA-256 |
| --- | ---: | --- |
| COM7.raw | 99797 | e5b4fb265c4f4f9c322af0d3df7ed915b6e712588257c316bd270b8c40e1ed17 |
| COM7.csv | 302021 | d9ce08a1a4820940ab713953fa3fcb66cf40b350b929ccbddaeefebee87f389e |
| COM7-console.txt | 2150 | 9a53fab7134630204574d314eef86484fc958846e349da7571fcfa4f8c64fe8b |
