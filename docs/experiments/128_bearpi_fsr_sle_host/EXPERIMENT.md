# 实验 128 · 共存选版与回退材料主机复核

2026-12-31，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 90a5ebb79362dc62f91b859bd7a896231620bb0c，Server 入口、主机测试与文档修改，D5.4 应用、专项测试和记录未跟踪，暂存区空。BearPi-Pico H3863 RevA01，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12。

22:03:25–22:03:38 在工作树根运行 python3 -u .local/d54/test128.py，退出 0。沿用 [117](../117_bearpi_fsr_host/EXPERIMENT.md) 的 SDK 头、目标参数和三配置，验证独立及 SF_FSR_SLE 两种选版。目标语法、主机 GCC 11.4.0 优化、短枚举、ASan/UBSan 均通过。主机模拟 126 s，独立版 6225 条，含一次停采及模拟失败，共存版 6300 条，均未注入。十条交替输入高位图 682，首间隔 0，后续 20 ms，跨批 21 ms。另核初始化失败、队列、时序、失效、重建和 040 回放。

regression.sh 执行 Client、Server、带模拟 GPIO 启动接口的共存 Server，优化及 ASan/UBSan 共六次通过。共存初始化失败时阻止启动 SLE，成功后校验固件标识。GN 格式和五套单板回归均通过。recheck128.py 核对 069、082、092、109、118 原产物和双归档。092 的 server.c 与 90a5ebb 一致，当前仅加选版入口，link.c、link.h 使用 109 同版，差异见 117。实机射频、并发调度及共存另验。

.local/experiments/128_bearpi_fsr_sle_host 与主树 .local/backups/20261231-seat-sle 同名目录各 67 项，含源快照、脚本、主机程序和 build.log（459366 B，SHA-256 941cb4a0b88bcf2062bbff71a2166efd9c2df73809f8b07e12c7648b2ee8dce0）。清单 6397 B，SHA-256 da4d4402e6d0520bc09d87a85a170d1a3e54244d348e1ee00213c0659585d8ca。
