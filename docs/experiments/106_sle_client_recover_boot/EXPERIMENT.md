# 实验 106 · Client 03 通信中 RST 与重连

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [104 Client 03](../104_sle_client_recover/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 106 COM6、提示复位 HH、25 85 no。执行 python3 stats.py 1 17 1153004042509 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 12:02:53.564–12:03:26.247 | 381 | 33143 | bb144fb98640dbbaf7ad35e0b0f8aca64c63afa85ef37961884bbfc0ed376b16 |
| COM7.raw | 12:02:53.561–12:03:26.276 | 144 | 12064 | c455c45f3736965b7d26bd4b8977be8d92411782dbd288ff23a7868d2aa0ed87 |

小熊派持续运行。HH 复位前序号 11–16 完成，20:03:00.157 收到 HH boot.，20:03:01.088 见 CLIENT-03，20:03:01.202 点击确认。早期 Flash、IRQ 和任务提示同 096，无访问异常。小熊派板时 541250 ms 断开 0x07，760 ms 后广播，542650 ms 接受新连接。

HH 板时 4826 ms 匹配，5466 ms 连接，5666 ms 认证，5726 ms 配对成功并查询为 3。两代均 MTU 300，服务 ABCD 及属性 1122 长度 2，范围 1–2，属性句柄 2，ops 0x0D，CCCD 使能。5981 ms 完成首组，6006 ms 断开 0x11。Server 0x10 后 760 ms 广播。Client 7707 ms 再连接，8031 ms 第二组完成。两端 1–17 全部匹配，写确认 16–36 ms，整组 53–103 ms。
