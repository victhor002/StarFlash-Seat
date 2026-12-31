# 实验 120 · GP10 空脚、两次复位与应用层失效恢复

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，独立应用、测试与实验记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，CH340 COM7，排针空置。HH-D01 COM6 保持 109，两板仅独立 USB。固件 [118 SF-D5-BEARPI-FSR-01](../118_bearpi_fsr_build/EXPERIMENT.md)，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。BearPi_COM7_FSR_118/BearPi-H3863_118_SF-D5-BEARPI-FSR-01_load_only.fwpkg，1312532 B，SHA-256 1a47b3a37e2581ab760e8d70e5bfcf581c2b5dbd19c0d78d6c10887e1694684a。

## 方法

[119 下载](../119_bearpi_fsr_flash/EXPERIMENT.md)成功后采集。准备脚本首次因字符串换行转义失败，重定向目标目录不存在，未打开端口。修正后工作树根执行 `bash .local/d54/capture120.sh`，实际 PowerShell 命令留在 COM7-command.txt。Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive，核对 CH340 COM7 后只读 115200 8N1，无流控，DTR/RTS 关闭。21:07:32.709 开口，中文置顶提示两次短按 RST，各次确认后观察约 15、132 s，21:10:17.727 关口。WSL2 Python 3.10.12 在同编号私有目录运行 `python3 analyze.py > analysis.txt`。7662 块，UTC、10 MHz Stopwatch ticks、相对毫秒、长度和偏移齐全，字节连续。按启动行首所在读取块分段，排除首次复位前 4983 B。点击时间、接收时间和板端采样时间分别记录。

## 实测

两轮各一条版本标识。板时 36 ms 均读回 GP10 mode=0 dir=0 pull=0。输入和普通上拉设置均返回 0，42 ms 读回 0/0/3。FsrCheck 24、FsrRead 25 优先级设置均返回 0。每轮均见既有 Flash Init Fail 0x80001341、IRQ 53/46、thread[11] 和两条优先级告警。后续 Flash 初始化成功，无意外复位、访问异常、配置丢失、队列丢弃或序号断档。

| 轮次 | 启动接收 / 人工确认（UTC+8） | 板时首样 → 首次 EMPTY | 样本数 / 跨度 ms | 间隔最小 / 最大 / 均值 / 中位 ms |
| --- | --- | --- | --- | --- |
| 1 | 21:07:37.991 / 21:07:42.566 | 188 → 361，173 ms | 1198 / 23934 | 14 / 21 / 19.995 / 20 |
| 2 全段 | 21:08:02.978 / 21:08:05.701 | 189 → 361，172 ms | 6619 / 133867 | 13 / 1530 / 20.228 / 20 |
| 2 板时 <120000 ms | 同上 | 同上 | 5991 / 119797 | 13 / 21 / 19.9995 / 20 |

两轮合计 7817 个序号，7816 个有效原始高，低 0，观察到的真实读错 0，软件注入无效 1。READY 7782 次，WAITING 34 次，LOST 样本 1 次，另有一次无新样本的超时失效。原始高电平对应连续释放条件，空脚也会给出 EMPTY。空脚误有载 0。无法据此确认传感器在线、施力大小或人员在座。

1. 第二轮板时 120146 ms 第 5999 次有效，120166 ms 记录模拟暂停。120246 ms 无样本，距末样 100 ms，独立判定任务把状态清为 UNKNOWN。实际相邻采样隔 1530 ms，唯一一次超过 80 ms。121676 ms 第 6000 次恢复，121836 ms 第 6008 次重新确认为 EMPTY，耗时 160 ms。
2. 125176 ms 第 6175 次显式注入 -1，立即 UNKNOWN，最近有效时刻保持 125156。125196 ms 第 6176 次重建，125356 ms 第 6184 次确认为 EMPTY，耗时 160 ms。未制造真实 GPIO 故障。

## 归档

.local/experiments/120_bearpi_fsr_open 与主树 .local/backups/20261231-seat-sle 同名目录各校验 9 项，清单 698 B，SHA-256 f06328b2e5d254118c5561c2a5a92b8b77e15506219822dfa844ecd8bd0be235。实片按放、带载复位和固定帧共存另测。

| 私有文件 | B | SHA-256 |
| --- | ---: | --- |
| COM7.raw | 162053 | 4322dc542305349d402efbc0ec0be2edb487a194b4c7e37b584de25782a46ce2 |
| COM7.csv | 495197 | 87c54e896d4b3d3ba39b295114e116f236538f645490262cb2ebc5c818983d01 |
| COM7-console.txt | 742 | 00547d1a2f711bd8bbb13ed446d13d166961637c65851a53ce79b0c97b57fe28 |
