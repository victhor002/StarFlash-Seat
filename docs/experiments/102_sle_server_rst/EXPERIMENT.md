# 实验 102 · 通信中复位小熊派，重连后配对拒绝

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [098 Client 02](../098_sle_client_read/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 102 COM7、提示复位小熊派、34 90 no。执行 python3 stats.py 122 126 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 11:53:56.988–11:54:38.656 | 169 | 10873 | ae08b8bf6e897f22ae74f1ca32c7510b7be239d00aea340a9bbc490fa82829b2 |
| COM7.raw | 11:53:57.002–11:54:38.633 | 164 | 15105 | 33bb71929fa00b752ce35c8b525f833b0323290c04823c81b3122ff0654618bb |

19:54:04.604 点击确认复位小熊派。复位前双方序号 122–126 共 5 组完整一致，127 在 Client 发出后中断。小熊派启动一次，早期 Flash Init Fail、IRQ 53/46、空任务和优先级提示同 086，SSB 和射频校准成功，无访问异常，板时 209 ms 广播成功。

Client 板时 152092 ms 收到断开 0x07，153212 ms 再匹配，153872 ms 第 3 代连接。第 3–12 代初始 pair=1，sle_pair_remote_device 同步成功，随后 pair_complete_cb 均返回 0x8000600F（sle_errcode.h 的 ERRCODE_SLE_PAIRING_REJECT）。每轮 Client 主动断开 0x11，Server 收到 0x10 后重播，未见配对完成回调。171453 ms Client 达重试上限。再次建链成功，自动恢复数据失败。现有证据无法确定配对信息存储或失效机制。未主动清除配对。
