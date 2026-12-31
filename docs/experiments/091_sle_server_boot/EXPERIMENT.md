# 实验 091 · 小熊派首次 Server 启动，属性注册失败

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。BearPi-Pico H3863 RevA01，WS63 / sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。验证 [088](../088_sle_server/EXPERIMENT.md) 启动。BearPi-H3863_088_SF-D5-BEARPI-SERVER-01_load_only.fwpkg，1315156 B，SHA-256 `40b757a50115372b66537d30871a8b4c6cb92a79c089103e4bac06d0059ee46f`。

按私有目录 COM7-command.txt 执行 Windows PowerShell 5.1.26100.10248 -NoProfile -NonInteractive，载入 capture-COM7.txt。独立 USB，COM7 只读 115200 8N1，无流控，DTR 和 RTS 关。记录 Windows UTC、Stopwatch 公共 ticks、相对毫秒、起始偏移和块长。人工确认与物理按键时刻分别处理。WSL2 Python 3.10.12 执行 python3 analyze.py > analysis.txt，按行首字节所在块取时间。COM7.raw 2665 B，31 块连续，SHA-256 `12eac4e862387dfb5d5d583f0d47cf06a2b4e33be77b2e08dae1c41a3b720021`。结束释放端口。

19:32:27.280–19:33:22.722，HH-D01 维持 069。一次 boot.，19:32:36.288 收到唯一 SF-D5-BEARPI-SERVER-01，板时 121 ms。19:32:36.318 收到板时 150 ms 的 add_property rc=80006003。19:32:37.707 用户确认 RST，继续观察 45 s。enable_sle 及其回调、注册、set_info、add_service 均返回 0，未启动广播。早期 0x80001341 后初始化成功，IRQ 53、46、thread[11] 和两条优先级告警延续，rf cali OK ret=0。未见 081 访问异常或循环复位。

在 088 SDK 根用目标 riscv32-linux-musl-objdump -d 检查应用 ELF。ssaps_add_property_sync 调用 check_property_info，0x341F98 起读取属性偏移 20 的操作位，数值大于 256 返回 ERRCODE_SLE_PARAM_ERR。088 将数据值说明描述符写位 0x100 叠加到 0x0D 得 0x10D。独立客户端配置描述符有自己的权限。修正见 [092](../092_sle_server_ops/EXPERIMENT.md)。
