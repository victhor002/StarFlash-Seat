# 实验 097 · Client 先启动，读回零句柄导致超时

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。HH-D01 COM6 [089](../089_sle_client/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092](../092_sle_server_ops/EXPERIMENT.md)，两包长度和 SHA-256 见 [095](../095_sle_client_flash/EXPERIMENT.md) 和 [093](../093_sle_server_flash/EXPERIMENT.md)。SDK 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。仅 USB。

按私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，参数 097 COM6、提示复接小熊派、65 180 yes。两个 Start-Job 分别只读 115200 8N1，DTR/RTS 和流控关闭。Python 3.10.12 执行 python3 analyze.py > analysis.txt。按 UTC 和 10 MHz Stopwatch ticks 对齐，每块另存相对毫秒与字节偏移。COM6 19:44:16.232–19:45:34.418，COM7 19:44:27.877–19:47:27.920。19:44:29.389 人工确认已复接，早期 COM7 启动在开口之前。COM7 未跟随 stop 文件提前结束，按 180 s 上限关闭，两端均释放。后续用等长窗口。

- COM6.raw 15174 B，236 块，SHA-256 `33222a3c0e155b1d2c6c7dd444a427e4741f2c07e487eb10fc2e094fae4eb492`。COM7.raw 15718 B，233 块，SHA-256 `8b5dd0ee05ad84abdbfd0d65b14cd7aa4f90434c65863dfd2286190f6b955e37`。两端偏移连续。
- COM6 板时 74001 ms 匹配目标，74761 ms 连接，74979 ms 认证回调，75039 ms 配对完成。重叠记录共 7 代，conn=0，连接时 pair=1，每代 pair_cb 成功，MTU 300、version 1，回调 ID 0，服务 ABCD 范围 1–2、属性 1122 句柄 2，长度各 2，ops=0x0D，含配置描述符。写 0001 确认 type 2，值确认 type 0。实测 7 组写 534601010111223344、通知 5346010201AA55，均能逐端对应。值写确认 16–36 ms。COM7 延长段另有 3 代，不并入双端分母。
- 7 次读响应均由库打印 handle 0、长度 9，089 过滤后无读值字节证据，完整通过 0。6 次 8 s 超时断开并再连，第七次在超时前结束 COM6。首次断开 Client 原因 0x11，Server 0x10。Server 板时 9529 ms 断开、10289 ms 恢复广播，Client 83279 ms 断开、84999 ms 再连。各代重复 seq=1 是失败后复测。未完成预定主动断开和第二向量。修正仅允许单一在途读响应使用隐含句柄，继续核对连接、长度和全帧。
