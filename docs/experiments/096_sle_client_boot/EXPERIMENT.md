# 实验 096 · HH-D01 Client 独立启动通过

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。HiHope HH-D01，WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。验证 [089](../089_sle_client/EXPERIMENT.md) 启动。HH-D01_089_SF-D5-HH-CLIENT-01_load_only.fwpkg，1386708 B，SHA-256 `df1e8890391ef74ab7454a1b7e2fc490faafe3a758c0c6a9b353f163dd8d1695`。

按私有目录 COM6-command.txt 执行 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive，载入 capture-COM6.txt。独立 USB，COM6 只读 115200 8N1，无流控，DTR 和 RTS 关。记录 Windows UTC、Stopwatch 公共 ticks、相对毫秒、起始偏移和块长。人工确认与物理按键时刻分别处理。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，按行首字节所在块取时间。COM6.raw 8998 B，73 块连续，SHA-256 `8935ab52e56d36ec1a4967a568e53a8a7f7c8d1d27ac85fe12ea3ba715ab5370`。结束释放端口。

19:43:06.753–19:43:40.555，小熊派断电。一次 boot.，19:43:13.363 起收到唯一 SF-D5-HH-CLIENT-01（板时 157 ms）。19:43:13.523 用户确认 RST，持续观察 27 s。173 ms enable_sle、176 ms enabled、178 ms register_client 返回 0，Client ID 1，183 ms 设置扫描参数、186 ms 启动、187 ms scan_cb 均返回 0。15196 ms 仍在扫描，本轮无匹配。

早期 0x80001341、IRQ 53/46、thread[11]、两条优先级提示及 LFS 初始化、格式化 -28、挂载 -84、文件打开失败继续跟踪 Q-013。rf cali OK，time cost 字段 522，ret=0。无访问异常。连接另验。
