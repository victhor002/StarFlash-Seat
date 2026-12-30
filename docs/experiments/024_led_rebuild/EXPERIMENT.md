# 实验 024 · HH-D01 GPIO07 隔离重建与子目标异常

2026-12-30 17:03:38–17:04:06（UTC+8）。**外层成功，SDK 子目标失败。** `hb build` 退出 0，547/547。排除本次包。本次未烧录、采集串口或验证亮灭。

## 目的与环境

验证 `SF-024-01` 单任务控制 [SSL 红灯](../../HARDWARE_BUDGET.md#gpio07-与红绿灯板)的构建链。HH-D01，WS63 系列，规格书标称 4 MB Flash。计划两板独立，GPIO07 模式 0，禁用内拉，预期高有效。SSL 实物版本、接线和电平待核。

- `feat/gpio-led`，HEAD `9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2`。构建时仅新增 LED 源码和 GN，全部未暂存。主目录另有文档修改。
- WSL2 Ubuntu 22.04，Python 3.10.12，ohos-build 1.0.0，GN 2023 (d823fd85)，Ninja 1.12.0，CMake 3.22.1，Make 4.3，RISC-V GCC 7.3.0 ver105.010。nearlink_dk_3863、mini、liteos_m，sdkv102 `1.10.102`，目标 `ws63-liteos-app`。
- 在工作树根执行 `python3 .local/experiments/024_led_rebuild/run.py --check`，通过后同命令去掉 `--check`。脚本在 [SDK 副本根](../../BASELINE_BUILD_PLAN.md#67-led-应用切换与构建核对)执行 `hb set -p nearlink_dk_3863`（退出 0）和 `hb build`。应用选择为产品 GN、config.py、ohos.cmake 的 `starflash_led`，旧输出和 OHOS 中间库分开归档。
- 工作树根用 `D=.local/experiments/024_led_rebuild`，依次执行 `python3 "$D/check-led.py"`、`python3 "$D/verify.py"`、`python3 "$D/verify-package.py"`。主机 GCC 11.4.0 模拟任务入口、8 次交替与错误路径，复核驱动头、应用标识、唯一入口、库来源、包头 CRC16 和载荷。未独立验签。

## 结果与排查

1. 核对 023 的源码、配置、两份 9 项产物及四版恢复备份，隔离 023。只改应用标识。build.log 第 602、614、617 行显示 535/547、547/547 和成功。SDK 日志第 412–420 行记录 `GENERAT_MEM` Error 139、Make Error 2、`Build target:ws63_flashboot failed`。第 814、2003、2019 行仍显示 Loader、应用、封包成功。
2. `ws63-flashboot/CMakeFiles/GENERAT_MEM.dir/build.make` 第 71 行对应内存统计，flashboot.mem 为 0 字节。该目录下单独复跑 `/usr/bin/python3 <SDK>/build/script/utils/mem_stats.py flashboot.lst flashboot.du <本目录>/linker.lds ws63`，输出另存 diagnostic.mem，退出 0，20,109 字节，与 023 的 flashboot.mem 一致。保留原文件。139 的根因未定。
3. Windows PowerShell 只读核对过 024 产品包、归档及恢复包。024 与 023 的包等长，哈希不同。按[实验 025](../025_led_build/EXPERIMENT.md)再隔离重建，增加子目标和内存统计检查。

## 限制与本地证据

构建可见 ccache 缺失、PRELOAD 默认 arm、GN 无效参数、依赖配置与 cjson NOTICE 重复警告，其他源码 9 处隐式声明。SDK 有 Kconfig 默认值、NV 中间文件缺失、coap_net.c 跨初始化跳转警告及 18 次 `new failed1.`，后者含义待查。CONFIG_LFS_PARTITION_ID 仍为 51，Q-013 待实板复核。

[九项产物路径及 SHA-256](artifacts.sha256) 以 SDK 副本根为基准。原件位于 `.local/experiments/024_led_rebuild/`。inputs-outputs.txt 含 55 项绝对路径、大小及校验值。除 previous 目录外，另存 `.local/backups/20261230-led/024_led_rebuild/`，两份均通过 66/66。公开仅列相对路径和脱敏摘要。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| led.c | 3328 | `1ba054c2b5739b07145e5b482350fa44bef7c5b497fe954594a137e8724ee8ad` |
| BUILD.gn | 470 | `d597ee47aab1bdc6598e0a3752a3786b814b9256db068d551a67ce813734af15` |
| build.log | 77157 | `3b48dc0c0f995a83f04552e4aa851f11787e5097417597c2673e5e2b40961cce` |
| product-build.log | 159456 | `9dc935b35db6cc509923312da5693cb9d967eae084a9642b5ddd3aa1091fdcd5` |
| sdk-build.log | 150337 | `297ae1acdda4106f30f8167ed252238551c85a878c72e571fc91af3fbd8b46d5` |
| diagnostic.mem | 20109 | `1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7` |
| check-led.txt | 263 | `10f52bbd105dcd5b025831c179a9b66fadf1873e8fcc966781fefe3c68dbb208` |
| windows-check.txt | 634 | `0ba99562d3b4eedea8629d7f0f9e3974618129a2caaa4992bdba6edf024c68c8` |
| inputs-outputs.txt | 11582 | `03ca1f021ec4b52019cbc881e8a3cb46d75cab63e0b84c09d95f44c0b3b73bdb` |
| checksums.sha256 | 7359 | `f8b6007de5e100081dd2ac40108c68d15f0d86122e02f1ecca6ec3a79c663fa7` |
| libstarflash_led.a | 5896 | `af876727246db34b5c5a386d85d0b1373b3346d81888a4d65f28d92ee0bdec2b` |
| ws63-liteos-app.elf | 17391600 | `a9651d269139205fb455e7f3fefb4bd4fea51c15242789ad39cb5fcb7394fd01` |
| ws63-liteos-app.map | 7964756 | `c43c01499cd2f7870a65b4f65c7df4afcb4ab2066cc76528c9a7965aff39e7ee` |
| ws63-liteos-app.bin | 1346304 | `ac3bd0e4afdbd06b64c07cea5425279fd514e76a8044d62c3c12b9069a717de0` |
| ws63-liteos-app-sign.bin | 1347072 | `34112d36c055923613a43864d7f31e107a0894ab48b91469f6217359502fa255` |
| ws63-liteos-app_all.fwpkg | 1505832 | `b71976e8d099f400168d25598944fb346c4eefcb2e2a9d4a6bf8398824804c25` |
| ws63-liteos-app_load_only.fwpkg | 1378644 | `5293e3e048219983c1b9482b2b1d87ee42d8c51bde4152781b321240d243a823` |
