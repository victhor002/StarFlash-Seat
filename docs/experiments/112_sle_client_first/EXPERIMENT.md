# 实验 112 · Client 先运行，接回小熊派后收发 27 组

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [109 Client 04](../109_sle_client_rebuild/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 112 COM6、提示接回小熊派、28 120 yes。执行 python3 stats.py 1 27 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 12:15:47.593–12:16:28.015 | 295 | 22135 | b711886c619981fbab89f7f7831ab6df3dcd8db8b01edd4317f7c50af70bf740 |
| COM7.raw | 12:15:56.665–12:16:28.050 | 176 | 13300 | a6ffac3c8df6a2a4ca124fc5631d6f3ccb42438217681200330704082c82f5e7 |

接续 111，Client 已处于扫描态。按提示只接小熊派 USB，20:15:59.987 用户确认。COM7 枚举后才打开，开头 4 B 不完整，首条可解析事件为 Server 1309 ms 认证成功。初始广播与首个连接回调在该端未捕获，启动标识与广播另见 094 和后续 RST。

HH 板时 39767 ms 匹配，40508 ms 连接，40738 ms 认证，40798 ms 配对并查询为 3，41042 ms 首组完成。41068 ms 主动断开 0x11，Server 0x10，780 ms 后重播。Server 第 2 代短暂连接 80 ms 后断开 0x1C，Client 未见对应连接，原因待定。Server 760 ms 后再广播，第 3 代接受连接。HH 43668 ms 第 2 代连接，43993 ms 完成第二组，距断开分别 2600、2925 ms。

两次均 MTU 300、版本 1，发现 ABCD、1122，长度均 2，范围 1–2，句柄 2，ops 0x0D，CCCD 重写成功。序号 1–27 六个方向逐字节匹配，27/27 完成，写确认 17–33 ms，整组 53–89 ms。
