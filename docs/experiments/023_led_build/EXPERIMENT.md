# 实验 023 · HH-D01 GPIO07 首次构建

2026-12-30 16:59:39–17:00:17（UTC+8）。**构建失败，退出 255。** SDK 已封包，产品清单生成失败。排除本次包。本次未烧录、采集串口或验证亮灭。

## 目的与环境

验证 `SF-023-01` 单任务控制 [SSL 红灯](../../HARDWARE_BUDGET.md#gpio07-与红绿灯板)的构建链。HH-D01，WS63 系列，规格书标称 4 MB Flash。计划两板独立，GPIO07 模式 0，禁用内拉，预期高有效。SSL 实物版本、接线和电平待核。

- `feat/gpio-led`，HEAD `9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2`。构建时仅新增 LED 源码和 GN，全部未暂存。主目录另有文档修改。
- WSL2 Ubuntu 22.04，Python 3.10.12，ohos-build 1.0.0，GN 2023 (d823fd85)，Ninja 1.12.0，CMake 3.22.1，Make 4.3，RISC-V GCC 7.3.0 ver105.010。nearlink_dk_3863、mini、liteos_m，sdkv102 `1.10.102`，目标 `ws63-liteos-app`。
- 在工作树根执行 `python3 .local/experiments/023_led_build/run.py --check`，通过后同命令去掉 `--check`。脚本在 [SDK 副本根](../../BASELINE_BUILD_PLAN.md#67-led-应用切换与构建核对)执行 `hb set -p nearlink_dk_3863`（退出 0）和 `hb build`。应用选择为产品 GN、config.py、ohos.cmake 的 `starflash_led`，旧输出和 OHOS 中间库分开归档。
- 工作树根用 `D=.local/experiments/023_led_build`，依次执行 `python3 "$D/check-led.py"`、`python3 "$D/verify.py"`、`python3 "$D/verify-package.py"`。主机 GCC 11.4.0 模拟任务入口、8 次交替与错误路径，复核驱动头、应用标识、唯一入口、库来源、包头 CRC16 和载荷。未独立验签。

## 结果与排查

1. 复核 020 清单 53 项，007、011、014、020 的两套归档与当前选择，产物分别 7、9、9、9 项。保存 14 份配置、四版源码和 GN、产品 out、SDK output 及 ohos 中间库到 `previous-020/`，归档后按 [020 清单](../020_oled_build/artifacts.sha256) 复验 9/9。三处选择从 starflash_oled 改为 starflash_led。
2. build.log 第 101、122 行完成编译和归档。SDK 三个目标和封包均报成功。第 604–606 行在 535/547 的 `phone_parts_list` 失败，目标 `packages/phone/system_install_parts.json` 缺失，错误码 4000。error.log 只有动作、目标和命令。两份输入 JSON 均可解析，phone 所需 15 项齐全。
3. 从产品输出目录复跑 error.log 第 3 行的 `/usr/bin/python3 ../../../build/ohos/packages/parts_install_info.py`，仅将 depfile 和输出 JSON 改到本次私有目录。退出 0，完整参数见 diagnostic.log。首次原因未定。保留原输出于下次构建的 previous-023/，见[实验 024](../024_led_rebuild/EXPERIMENT.md)。

## 限制与本地证据

构建可见 ccache 缺失、PRELOAD 默认 arm、GN 无效参数、依赖配置与 cjson NOTICE 重复警告，其他源码 9 处隐式声明。SDK 有 Kconfig 默认值、NV 中间文件缺失、coap_net.c 跨初始化跳转警告及 18 次 `new failed1.`，后者含义待查。CONFIG_LFS_PARTITION_ID 仍为 51，Q-013 待实板复核。

[九项产物路径及 SHA-256](artifacts.sha256) 以 SDK 副本根为基准。原件位于 `.local/experiments/023_led_build/`。inputs-outputs.txt 含 55 项绝对路径、大小及校验值。除 previous 目录外，另存 `.local/backups/20261230-led/023_led_build/`，两份均通过 66/66。公开仅列相对路径和脱敏摘要。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| led.c | 3328 | `94f7834706fe4671cffb63060efd64d2f30d617d56e466e6a222f664b85a35c5` |
| BUILD.gn | 470 | `d597ee47aab1bdc6598e0a3752a3786b814b9256db068d551a67ce813734af15` |
| build.log | 81943 | `e1f44333718bc6f162b68bdd533151a5075c2beaf7f56ab87d1fa86fcb31b34f` |
| product-build.log | 163476 | `666e11e39756322e7c5bba288b22ae1b707805ab0b3bc7afd9bd6176d8d13e6f` |
| sdk-build.log | 152456 | `d52396293a659b069059dc028bf6c488bd3b209ee30c52d4d5a347d451521724` |
| error.log | 582 | `42f3714475dc7e690014af8eb85bd293bc7b058a4384507dd382bed900af9a7d` |
| check-led.txt | 263 | `10f52bbd105dcd5b025831c179a9b66fadf1873e8fcc966781fefe3c68dbb208` |
| inputs-outputs.txt | 11654 | `b1ca640edb75c434050812cfe1dd6bd94d5b10a7755201b145529aba14f29928` |
| checksums.sha256 | 7268 | `e2dd4f51e909e953c4d5087984decd8fe553ad0c2a450b2339f2d7abb4076371` |
| libstarflash_led.a | 5896 | `448d8afb4aa0f41090721eb943de54b24ca8dd08aa28ee4f370dee2b644846cc` |
| ws63-liteos-app.elf | 17391600 | `82d6b2e808408cf083d1102512032cf6626551f1d714ec49c6d502eb9c064d49` |
| ws63-liteos-app.map | 7964756 | `c43c01499cd2f7870a65b4f65c7df4afcb4ab2066cc76528c9a7965aff39e7ee` |
| ws63-liteos-app.bin | 1346304 | `48d80494a04b26fa3bc89310ec693a094ac717f79b740825d62f1077aa6a52e8` |
| ws63-liteos-app-sign.bin | 1347072 | `596434f7c0d119aac318d3837cef4915388faa47538a374557af55cfccf4da04` |
| ws63-liteos-app_all.fwpkg | 1505832 | `4f0bc5f68b03d665f182b64d150f9d99be7b683b94092cb6504edd13524b2229` |
| ws63-liteos-app_load_only.fwpkg | 1378644 | `c9f3a84dd0136a939040a49bac27f8408157df866e40d2766414a316634c6769` |
