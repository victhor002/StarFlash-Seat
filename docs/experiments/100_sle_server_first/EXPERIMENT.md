# 实验 100 · Server 已运行，Client 02 启动及主动断开重连通过

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [098 Client 02](../098_sle_client_read/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 100 COM6、提示复位 HH、42 83 no。按启动块 ticks 分界执行 python3 stats.py 1 33 1146153622929 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 11:51:30.556–11:52:18.548 | 506 | 44454 | 1aaf6b9f984bfa155c8103213ca43a91b32073145e82fee977dbf2822031dafc |
| COM7.raw | 11:51:30.587–11:52:18.571 | 211 | 17939 | c2384dd208818b36b5c5ff83885eeabad635b143919046458a2e115f0022bfa1 |

19:51:35.115 收到 HH-D01 boot.，19:51:36.047 收到唯一 SF-D5-HH-CLIENT-02，19:51:36.520 用户确认 RST，随后观察 42 s。复位前 4 组完成单列。Server 原连接在板时 433026 ms 断开，原因 0x07，760 ms 后恢复广播。Client 4876 ms 匹配 SF-SEAT-D5-01，5536 ms 连接，5736 ms 认证成功，5796 ms 配对完成并查询为 3。两代连接均 conn=0，起始 pair=1，MTU 300、version 1，回调 ID 0。发现服务 ABCD 范围 1–2，属性 1122 句柄 2，ops 0x0D，有 CCCD，重写 0001。

- 5978 ms 写入 534601010111223344，Server 同字节收到，读响应句柄为 0，6050 ms 整帧读回相同，6076 ms 收到 5346010201AA55，6081 ms 完成。6086 ms 主动断开，6106 ms 断开回调 0x11。Server 0x10，760 ms 后恢复广播。
- Client 7126 ms 重新匹配，7866 ms 连接，7946 ms 配对完成并查询为 3。8129 ms 写 534601010200FF5AA5，8200 ms 同字节读回，8226 ms 通知 534601020200FF5AA5，8231 ms 完成。自断开回调至连接 1760 ms，至第二组闭环 2125 ms。SDK 每次报告初始 pair=1，未观察到直接 PAIRED 入口。
- 按复位分段，两端各 33 次写入、读请求和通知可交叉核对，序号 1–33 逐帧一致，33 次完整匹配。写确认 15–31 ms，写请求至最后一个回调 52–102 ms。无访问异常，HH 平台告警另见 096。连续段另测。
