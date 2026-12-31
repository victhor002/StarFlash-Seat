# 实验 107 · 小熊派 RST 后恢复配对，MTU 回调超时

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。含前序实验记录。HH-D01 COM6 [104 Client 03](../104_sle_client_recover/EXPERIMENT.md)、BearPi-Pico H3863 RevA01 COM7 [092 Server 02](../092_sle_server_ops/EXPERIMENT.md)，两项包大小与 SHA-256 见各自清单。板间无线，各自 USB。WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。

按同编号私有 command.txt 由 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive 运行 dual.txt，两进程只读 115200 8N1，无流控，DTR/RTS 关。UTC、10 MHz Stopwatch ticks、相对毫秒、偏移与块长分别保存。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，校验两份偏移连续。参数 107 COM7、提示复位小熊派、38 96 no。执行 python3 stats.py 31 33 > stats.txt。按行首所在读取块对齐，点击确认与电气动作有时间差。两端均释放。

| 私有原件 | UTC 开口至关闭 | 块 | B | SHA-256 |
| --- | --- | ---: | ---: | --- |
| COM6.raw | 12:03:39.923–12:04:23.196 | 105 | 7307 | 169698adf75b755af57cbaab689059127266a2a21e5ace72cba148fd41975297 |
| COM7.raw | 12:03:39.932–12:04:23.158 | 114 | 9839 | 975d3f9de34c797cc9ad0c9e132028ccf5c0f120902671d6a6b41a939641e5a6 |

采集起点只有序号 30 尾部，31–33 三组完整，34 写出后中断。20:03:43.830 收到小熊派 boot.，20:03:44.623 见 SERVER-02，板时 209 ms 恢复广播，20:03:45.128 点击确认。小熊派平台提示同 094，无访问异常。

HH 板时 47788 ms 断开 0x07，49488 ms 新连接，49548 ms 收到 0x8000600F，49588 ms 已断开。注销、停栈、停栈回调、重新启用和注册 ID 1 均成功。停启期间另有 IRQ 46 重复创建提示，未见 HH 整机重启。50968 ms 第 4 代连接，51178 ms 认证成功，51238 ms 配对成功且查询为 3。第 4–7 代 exchange 均同步成功，小熊派四次 MTU 300、版本 1，HH 缺少对应回调。前三次达到 8 s 期限后断开重试，第 4 次等待期间结束采集。重连后完整组 0。

对 104 ELF 执行 riscv32-linux-musl-objdump -d，核对 gle_cleanup 调用 gle_manager_clear_exter_cbks，btsrv_sle_ssapc_init 在 g_ssapc_init 已置位时跳过 ssapc_register_interbal_cbks。公开 ssapc_register_callbacks 只复制应用回调表。下一版在本地 SLE 再启用完成后验证传输回调补注册。
