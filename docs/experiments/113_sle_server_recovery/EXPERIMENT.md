# 实验 113 · 通信中小熊派 RST，Client 04 自动恢复

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [109 Client 04](../109_sle_client_rebuild/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 113 COM7、提示复位小熊派、32 85 no。执行 python3 stats.py 39 61 1161294693866 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 12:16:36.509–12:17:15.033 | 278 | 22707 | 174d779a88f024e6e08c529818337254b40f7ac7f4723cbfa195c0470c4508c1 |
| COM7.raw | 12:16:36.526–12:17:15.003 | 196 | 16854 | d655337c369db764256088de587ddb92211d71f72f49528d3362ff74bb46cc82 |

窗口起点为 35 尾部，36–38 成功。20:16:41.092 收到小熊派 boot.，20:16:41.882 见 SERVER-02，209 ms 广播，20:16:42.980 点击确认。HH 持续运行，板时 84889 ms 首发 39，未见该次写确认或 Server 接收。89930 ms 断开 0x07，90970 ms 匹配，91650 ms 第 3 代连接，91710 ms 配对拒绝 0x8000600F，91730 ms 断开 0x11。Server 0x10 后 760 ms 重播。

HH 注销、disable_sle 及回调、enable_sle 及回调成功，92006 ms 请求重装 SSAP 传输回调，92520 ms 再匹配，93180 ms 第 4 代连接，93390 ms 认证成功，93450 ms 配对成功且查询 3。双端 MTU 300 版本 1，服务 ABCD、属性 1122（句柄 2、ops 0x0D、CCCD），93569 ms 重订阅，93612 ms 重发 39，93715 ms 闭环。断开至可用连接 3250 ms，至首组完成 3785 ms。窗口内序号 39 有两次写尝试，Server 收到一次，完整匹配一次。HH 未重启，停启期间 IRQ 46 重复创建提示一次。Server 早期 Flash、IRQ 与任务提示同 094，两端无访问异常。

恢复段按第 4 代重算，39–61 写、读回和通知 23/23，写确认 16–27 ms，整组 52–80 ms。前一次中断排除在该统计之外。
