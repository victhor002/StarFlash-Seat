# 实验 139 · 同一 HH 开机内连续复位小熊派，第二轮配对失败

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 532c4b6f7290067085858950b77804db071a1375，补测起始工作树干净，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。小熊派 CH340 COM7，HH-D01 CH340K COM6 使用 [109 SF-D5-HH-CLIENT-04](../109_sle_client_rebuild/EXPERIMENT.md) 产品 load_only 两项包，1387412 B，SHA-256 7ca07bc7e1f1741c324747b34bee9b52aefd14445a4e9519d34a118a209ca388。两板独立 USB，EXB、OLED、SSL 隔离。使用 [129 SF-D5-BEARPI-FSR-SLE-01](../129_bearpi_fsr_sle_build/EXPERIMENT.md)，BearPi_COM7_FSR_SLE_129/BearPi-H3863_129_SF-D5-BEARPI-FSR-SLE-01_load_only.fwpkg，1317844 B，SHA-256 1f73f97b50f7af50d0b5c940b868c521cb80995b7bfaea03e80ead910e38b4c7。唯一 FSR402B 经两根母对母线直连 GP10 和 GND，圆片平放，无板间信号线。

工作树根执行同号私有 command.txt 中的 powershell.exe -NoProfile -NonInteractive 命令，Windows PowerShell 5.1.26100.10248、双 Job、115200 8N1、无流控、DTR/RTS 关。核对端口、UTC、Stopwatch ticks、相对毫秒、块长和字节偏移。私有目录执行 python3 analyze.py、python3 batch.py，按启动切段，按 B 行还原完整十样本批次，间隔只统计段内相邻样本。复位和关口时未输出的尾批不计。用 python3 offset.py . 按双端原始字节起始偏移切分完整事务，复用 segment.py 验证六处帧长、内容、序号和确认。

## 条件和分段

22:48:05.203–22:49:10.044，COM6/7 记录 319/715 块，双口释放。延续 138 的 109 会话，HH 全程无启动行。提示用户仅短按小熊派 RST，保持松手。至多四轮，每轮至少六次新启动后的 notify rc=0 才提示下一次，确认后 40 s 未满足则结束。实际两轮，启动块接收时间 22:48:09.161、22:48:27.482，间隔 18.321 s，人工点击 22:48:11.184、22:48:29.982。

| HH 板时 ms | 第 1 轮 | 第 2 轮 |
| --- | --- | --- |
| 原连接断开 | 699404，gen=2 | 717750，gen=4 |
| 首次拒绝 | 701164 | 719525 |
| 停用 / 启用回调 | 701448 / 701458 | 719829 / 719839 |
| 补注册请求 / Client 注册成功 | 701460 / 701465 | 719841 / 719845 |
| 后续结果 | 702894 配对成功，703184 完成重发 110，恢复 3780 ms | gen 5–14 共十次拒绝，736555 达重试上限 |

两轮均见 IRQ 46 提示。第二轮注销、停启、Client 注册同步返回成功，配对回调持续 0x8000600F，未到 MTU 和属性发现。由 gen=4 已能复现，排除必须到 gen=8 的假设。原客户端每次故障仅停启一次。下一步单独复位 HH，再延长观察间隔。

全窗 14 次发起，完整数据写确认、读回及通知各 12。首次发 110 和末次发 119 未完成。offset.py 参数 29,2183,236,2087 5780,12282,11671,18102，核对 107–109、110–118 共 3+9 组，整组均值 70、73 ms。两次小熊派均启动 129，0/0/0 → 0/0/3，采样 488→668、327→487 ms 重新确认 EMPTY。前、中、末段完整批分别 180、830、2050 次均高。间隔范围与平均分别 14–40 / 20.27933、10–52 / 20.22919、12–68 / 20.19619 ms，中位均 20 ms。无漏批、读错、失效、超 80 ms。既有早期 Flash、IRQ 53/46、thread[11]、优先级提示，未见访问异常。

## 归档

.local/experiments/139_sle_consecutive_resets 与主树 .local/backups/20261231-seat-sle 同名目录均按清单重新校验。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1676 | 7f1a072801f126a96eb48c2cc2d43b9ef0ba1e09b115d6799a2d09889ce7945f |
| COM6.raw | 20527 | e7018577f12bbcf2126f1abf3e65393d85c7ea5f7f469cc6b5ef5bc7e13a1eba |
| COM6.csv | 20274 | 319fc4886836c067904352e5bb0f42b49ec230501c720a3429f7c8ae9d4294ee |
| COM7.raw | 43952 | 4bcb9ee13e03b21969b0c761bc1fe117eec51c03fb6ed72c6e26fa13f3582849 |
| COM7.csv | 45556 | b1eaf3ae2dab22d2fdc34d4f07a2c293cc3d2e2ac0f6b099771fa851759ebca1 |
