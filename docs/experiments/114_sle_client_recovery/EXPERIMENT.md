# 实验 114 · 通信中 HH-D01 RST，Server 持续运行

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [109 Client 04](../109_sle_client_rebuild/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 114 COM6、提示复位 HH、30 95 no。执行 python3 stats.py 1 22 1161728660464 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 12:17:27.146–12:18:04.367 | 382 | 32740 | ce67d689abfe35b667be30d44095070df23b9badb268fca8d38f22aeee69f55e |
| COM7.raw | 12:17:27.187–12:18:04.395 | 161 | 13372 | eb896d53757606c774c9790400a90a03cda7ad4ffcca6f32e83c090cc1dbb03e |

复位前 HH 完成 73–77。20:17:32.619 见 HH boot.，20:17:33.571 见 CLIENT-04，20:17:34.346 用户确认。HH 平台告警沿用 111。Server 板时 55691 ms 断开 0x07，56451 ms 重播，57191 ms 接受新连接，间隔分别为 760、1500 ms。HH 4796 ms 匹配，5536 ms 连接，5736 ms 认证，5796 ms 配对完成，5836 ms MTU 300，发现 ABCD、1122、句柄 2、CCCD，5935 ms 重订阅，6081 ms 完成第一组。按主机 ticks 从 Server 断开到 HH 新组完成约 2039 ms，包含串口传输及读取。

- 5979 ms 写 534601010111223344，6050 ms 原样读回，6076 ms 收到 5346010201AA55。6106 ms 主动断开 0x11，Server 0x10 后再过 760 ms 广播。
- 7786 ms 重连，7886 ms 配对，重复 MTU、发现与订阅。8049 ms 写 534601010200FF5AA5，8100 ms 原样读回，8126 ms 通知 534601020200FF5AA5，8131 ms 完成。主动断开回调至重连 1680 ms，至第二组完成 2025 ms。
- 重启后分别从 1 计数，Server 第 3、4 代。两板 22/22 完整匹配，写确认 16–29 ms，整组 53–90 ms，无访问异常。
