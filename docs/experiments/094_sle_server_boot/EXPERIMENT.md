# 实验 094 · 小熊派 Server 02 独立广播启动通过

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。BearPi-Pico H3863 RevA01，WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。验证 [092](../092_sle_server_ops/EXPERIMENT.md) 启动。BearPi-H3863_092_SF-D5-BEARPI-SERVER-02_load_only.fwpkg，1315156 B，SHA-256 `64fb11ab419e08d68b040f8fa93a825461683294e5a555b6f7d5a3867e3587b9`。

按私有目录 COM7-command.txt 执行 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive，载入 capture-COM7.txt。独立 USB，COM7 只读 115200 8N1，无流控，DTR 和 RTS 关。记录 Windows UTC、Stopwatch 公共 ticks、相对毫秒、起始偏移和块长。人工确认与物理按键时刻分别处理。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，按行首字节所在块取时间。COM7.raw 4518 B，44 块连续，SHA-256 `c881b90d2514d03664e69daaa42a3e368512caffb25b1fc5eea24c31c41acc9f`。结束释放端口。

19:38:38.969–19:39:23.547，HH-D01 保持 069。RST 前有一条旧 listen，独立统计。19:38:47.385 收到 SF-D5-BEARPI-SERVER-02（121 ms），19:38:47.478 收到广播回调，用户在 19:38:48.519 确认已按 RST。复位后一个 boot.、一条版本标识。板时 138 ms enable_sle、141 ms enabled、143 ms 注册、146 ms set_info、148 ms add_service、150 ms add_property、153 ms add_ccc 都返回 0。Server ID 1，服务 0xABCD 句柄 1、属性 0x1122 句柄 2，操作位 0x0D，初值 0000。160 ms 启动服务，162 ms started，184/186 ms 设置广播参数和数据，207 ms adv_start，209 ms adv_cb SF-SEAT-D5-01，全部返回 0。15219 和 30220 ms 处于 listen。

早期 0x80001341 后初始化成功，IRQ 53、46、thread[11]、两条优先级提示保留。rf cali OK，time cost 字段 104，ret=0。无 081 异常。证据限本端广播回调，扫描端接收另验。
