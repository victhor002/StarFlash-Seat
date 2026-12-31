# 实验 103 · 配对拒绝后单独复位 HH-D01

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [098 Client 02](../098_sle_client_read/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 103 COM6、提示复位 HH、33 85 no。执行 python3 stats.py 1 29 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 11:58:05.613–11:58:47.321 | 490 | 44647 | 63489b01d9ef2450da302d2f57f977755381d9d25df0337cd34532071ff36e42 |
| COM7.raw | 11:58:05.612–11:58:47.356 | 170 | 13882 | b856b9a145f24c40a8ba3426c3b79dd43dc4cfb01d35586fed50681bcc4575f2 |

前两次 WSL 启动 PowerShell 时在开口前发生 UtilAcceptVsock 110，保留两份错误，重新枚举确认 COM6、COM7 后启动采集。小熊派保持运行。19:58:11.081 收到 HH boot.，19:58:12.025 见 CLIENT-02，19:58:14.285 点击确认。早期 Flash Init Fail 和 IRQ、任务提示仍在，SSB、射频成功，无访问异常。

HH 板时 2586 ms 连接，2806 ms 认证成功，2866 ms 配对成功并查询为 3。3156 ms 按设计断开，4836 ms 再连接，4916 ms 配对成功，Server 第 11、12 代。两端序号 1–29 写入、读回和通知共 29/29 完整匹配，写确认 16–41 ms，整组 53–93 ms。本次需人工复位已停重试的 Client，102 的自动恢复问题仍需修正。
