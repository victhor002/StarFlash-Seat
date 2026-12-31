# 实验 117 · GP10 独立采集与失效恢复主机验证

2026-12-31，UTC+8，WSL2，分支 `feat/seat-sle-dual-board`，HEAD `90a5ebb79362dc62f91b859bd7a896231620bb0c`。工作区新增独立应用两个文件和专项测试，暂存区空。目标 BearPi-Pico H3863 RevA01，WS63，sdkv102 1.10.102，ws63-liteos-app，Python 3.10.12，RISC-V GCC 7.3.0 ver105.010。

## 方法与结果

验证[采集任务](../../../src/platform/ws63v102/starflash_bearpi_fsr/bearpi_fsr.c)和[主机桩](../../../tests/bearpi/test_fsr.c)。工作树根执行 `python3 -u .local/d54/test117.py`。20:43:56–20:44:09 最终运行退出 0。按 092 的 server.c 实际编译参数替换输入文件，补 src/common，目标编译器对两单元执行 -fsyntax-only。主机 GCC 11.4.0 使用 SDK GPIO、PINCTRL、TCXO 头，模拟硬件和 OSAL。以下均为主机结果。

- C11 -O2、GNU99 -O2 -fshort-enums、GNU11 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie 三组均启用 -Wall -Wextra -Werror，专项另开 -Wformat=2。ASAN_OPTIONS=detect_leaks=0，UBSAN_OPTIONS=halt_on_error=1。
- 模式 2、输出、方向和上拉设置错误均拒绝启动。第二个任务创建失败时两个入口均退出、删除队列。合成时钟每步 20 ms，126 s 内 6225 条投递，一次 1500 ms 暂停和一次模拟失败。判定侧独立注入超时、序号跳跃、迟到、逆时、非法值，检查 UNKNOWN、最近有效时刻和重建。64 位毫秒跨 UINT32_MAX 时按住 400 ms 正常确认，时钟实际回退则失效。
- 三配置执行 tests/test_fsr_load.c，覆盖初始空载、带载、重复值、399/400 与 159/160 ms、短低短高、持续抖动、采样间隔 80/81 ms、停止、失效和恢复。[040](../040_fsr_gpio_press/EXPERIMENT.md) 的 97 行历史报告回放按 [041](../041_fsr_load_host/EXPERIMENT.md) 检查 23 个完整区间。
- 沿用 [109](../109_sle_client_rebuild/EXPERIMENT.md) 的 regression.sh 流程，SLE 两角色各优化及 ASan/UBSan 通过，GN 格式通过。单板五套优化版通过，包含 D1 11 组、D2 8 组、真实载荷、显示和 FSR。

## 归档复核

首次运行测试通过后，归档脚本误将 092 的 link.c、link.h 直接与 Client 04 之后的文件比较，断言失败。差异为 DISABLED 和 pair_rejected 相关改动。按各自 SDK 和 source 快照逐文件核对，109 与当前源码一致。069、082、092、109 的双归档、现用产物和候选包复查通过。保留首次脚本和日志。无实板操作，独立构建见 [118](../118_bearpi_fsr_build/EXPERIMENT.md)。

私有目录 .local/experiments/117_bearpi_fsr_host 和主树 .local/backups/20261231-seat-sle 同名目录各校验 55 项，含源码、编译命令、程序与日志。清单 5075 B，SHA-256 `2c5aa012df1810c4939628425dc50d1f16626c18225bc8c98260bd5ae244dd09`。

| 日志 | B | SHA-256 |
| --- | ---: | --- |
| first.log | 165151 | 9ddbc0cb79cb369859105f602ed77417000b63f4e5593d543a4d28ebfd5025ed |
| build.log | 165035 | 14bfc81e37a2df6a9fb4890d1c1ab81a5be21c812acfe1ac40811e7bc3db95c1 |
