# 实验 111 · HH-D01 Client 04 独立启动通过

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。HiHope HH-D01，WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。验证 [109](../109_sle_client_rebuild/EXPERIMENT.md) 启动。HH-D01_109_SF-D5-HH-CLIENT-04_load_only.fwpkg，1387412 B，SHA-256 `7ca07bc7e1f1741c324747b34bee9b52aefd14445a4e9519d34a118a209ca388`。

按私有目录 COM6-command.txt 执行 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive，载入 capture-COM6.txt。独立 USB，COM6 只读 115200 8N1，无流控，DTR 和 RTS 关。记录 Windows UTC、Stopwatch 公共 ticks、相对毫秒、起始偏移和块长。人工确认与物理按键时刻分别处理。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，按行首字节所在块取时间。COM6.raw 19930 B，187 块连续，SHA-256 `dc8d9164adc35e81ddd42e21441b1579a0cf4afa20164bc90c2ee3585fb811bc`。结束释放端口。

20:15:02.913–20:15:38.657。按弹窗提示先拔小熊派 USB，再复位 HH，确认后观察 19 s，限时 120 s。复位前另见 21–29 共 9 次完成。20:15:15.260 收到 HH 启动。一次 boot.，20:15:16.206 起收到唯一 SF-D5-HH-CLIENT-04（板时 157 ms）。20:15:19.634 用户确认 RST。173 ms enable_sle、176 ms enabled、178 ms register_client 返回 0，Client ID 1，183 ms 设置扫描参数、186 ms 启动、187 ms scan_cb 均返回 0。15206 ms 仍在扫描，复位后无匹配。

早期 0x80001341、IRQ 53/46、thread[11]、两条优先级提示及 LFS 初始化、格式化 -28、挂载 -84、文件打开失败继续跟踪 Q-013。rf cali OK。无访问异常。连接另验。
