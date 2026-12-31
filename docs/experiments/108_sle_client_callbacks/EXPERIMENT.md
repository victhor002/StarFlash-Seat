# 实验 108 · Client 04 内存报告生成失败

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。工作区含 D5.3 进行中记录。HiHope HH-D01，nearlink_dk_3863 / liteos_m，WS63 sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，Python 3.10.12、CMake 3.22.1、Make 4.3。目标 SF-D5-HH-CLIENT-04。

[107](../107_sle_server_rst_retest/EXPERIMENT.md) 后应用增加针对已核对库的 SSAP Client 回调补注册，停栈后收到成功启用事件时执行一次。工作树根运行 bash .local/d53/copy108.sh、bash .local/d53/run108.sh。两角色优化及 ASan/UBSan、重复拒绝仅补注册一次、重新进入发现、GN 和五套单板回归通过。python3 .local/d53/build108.py client 108_sle_client_callbacks 按 [089](../089_sle_client/EXPERIMENT.md) 同配置在全新 .local/d53/hh108 执行 hb set -p nearlink_dk_3863、hb build。20:07:05–20:07:32 退出 255。

SDK 应用已链接，GENERAT_MEM.dir/build.make 第 70 行 elftodu.py 生成 .du 时退出 139，.du 为空。保存两层构建日志、SDK 日志、配置、源、build.make 与中间件。工作树根 bash .local/experiments/108_sle_client_callbacks/partial.sh 用同一 ELF 复制件、Python 及 nm 单独重跑报告命令，退出 0，diagnostic.du 为 759295 B。未确定原失败原因。执行 python3 .local/experiments/086_bearpi_fix_serial/recheck.py 复核，069 和 082 前后通过。无可下载产品包。后续换隔离副本。

| 私有中间产物 | B | SHA-256 |
| --- | ---: | --- |
| ws63-liteos-app.elf | 17810500 | b18eb286439fdf54b3e2f969a557c89e3bdbea19d8cc306d7e9d2ed3b7d01ee4 |
| ws63-liteos-app.map | 8018017 | 77c5204378eb671b563223b9b39c542b203b0cb74c59f5556c73264ed465a69a |
| ws63-liteos-app.bin | 1355072 | 45cb0dae8b97669c227496b44217e27f569c6a22cd90308be104da58157dbdcd |
