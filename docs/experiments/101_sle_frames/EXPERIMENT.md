# 实验 101 · 连续 64 轮双板固定帧通过

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [098 Client 02](../098_sle_client_read/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 101 COM6、空动作、65 72 no，按 72 s 上限结束。执行 python3 stats.py 46 109 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 11:52:31.784–11:53:43.811 | 588 | 46158 | 414063ccf9a5a06cd077da82ce7c03e2e2ce1e8cf221153d6f78718eccc843d9 |
| COM7.raw | 11:52:31.837–11:53:43.862 | 342 | 27515 | 61713ea5359db3f8ba5eb52a4f92faa1b0bc9560632e5c00bc6d6c9ee540857d |

两板持续运行约 72 s。按完整事务取 Client 第 2 代、Server 第 14 代，conn=0，序号 46–109。COM6 起点另有序号 45 的通知和完成尾部，写入不在窗口，单列排除。两端无重启、断开或采集断档。

- Client 写 64 次，API 和写确认 64 次成功，Server 收到 64 次。Server 读请求和 Client 读回各 64 次。Server 通知提交成功和 Client 通知各 64 次。逐序号、方向、长度和全字节核对，64/64 完整匹配。内容错误、超时、缺失、重复、乱序均 0。仅限本次窗口。
- Client 板时首尾写入日志 56938–127151 ms。63 个间隔 1090–1140 ms，均值 1114.492 ms，中位数 1120 ms。64 次值写请求至确认回调 16–40 ms，均值 22.234 ms，中位数 20 ms。64 次值写请求至读回与通知中较晚的回调 52–101 ms，均值 72.328 ms，中位数 74 ms。含板上调度与日志处理，未测单向空口延迟。
