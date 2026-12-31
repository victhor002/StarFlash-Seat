# 实验 115 · 再次复位小熊派，自动恢复复验通过

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [109 Client 04](../109_sle_client_rebuild/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 115 COM7、提示复位小熊派、28 88 no。执行 python3 stats.py 39 57 1162303260664 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 12:18:17.331–12:18:51.533 | 258 | 19764 | 321ca5e0adfc19bcfa1c5c5695910ac480c2aa666e1eb5b31c48e12d90881549 |
| COM7.raw | 12:18:17.359–12:18:51.490 | 154 | 13937 | e570013252e23c19fae7d30544faacc7809a2b9bd8fd79e2dfcf5345912c7e62 |

复位前两端序号 35–38 完成。20:18:21.650 收到小熊派 boot.，20:18:22.458 见 SERVER-02，209 ms 广播，20:18:23.455 确认。HH 持续运行，48988 ms 旧连接写 39 未完成，53108 ms 断开 0x07，54148 ms 匹配，55168 ms 第 3 代连接，55209 ms 配对拒绝 0x8000600F，55248 ms 断开 0x11。Server 0x10 后 760 ms 重播。HH 再次停启 SLE，55524 ms 请求重装回调，55998 ms 匹配，56678 ms 第 4 代连接，56888 ms 认证，56948 ms 配对成功。双端 MTU 300、版本 1，服务 ABCD、属性 1122、句柄 2、ops 0x0D、CCCD，57087 ms 重订阅。57131 ms 再发序号 39，Server 仅见一次，57233 ms 完成。断开至可用连接 3570 ms，至恢复首组完成 4125 ms。

从恢复连接起 39–57 共 19/19 完整匹配。写确认 16–26 ms，整组 52–86 ms。HH 未重启，停启期间 IRQ 46 重复创建提示一次。Server 早期 Flash、IRQ、任务提示同 094，两端无访问异常。两次复验之间有 114 的 HH 复位，未据此推断无限次恢复能力。
