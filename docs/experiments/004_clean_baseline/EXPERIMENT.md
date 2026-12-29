# 实验 004 · 产品归档通过，SDK 链接依赖缺失

2026-12-29 18:49:27–18:49:45（UTC+8）。验证任务返回值修正，并检查全新产品库能否进入 SDK 应用。

## 环境和命令

- 项目 `main`，HEAD `f73f38387c203f314d855f098b86b65690bc60f2`。构建时 22 个文档有未暂存修改，`starflash_baseline` 下的两个文件尚未跟踪，暂存区为空。源码以本次快照和校验值为准。
- 硬件为 1 块 WS63 主控，修订与 Flash 待核实。仅在 WSL2 Ubuntu 22.04.5 构建，未执行烧录、串口启动或外设测试。
- 工作副本 `~/near_link_sdk_starflash`，OpenHarmony 5.1.0.108（API 18），`nearlink_dk_3863`、`mini`、`liteos_m`，sdkv102 `1.10.102`，LiteOS 208.5.0，目标 `ws63-liteos-app`。应用标识 `SF-004-01`。
- Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0（ver105.010）。进程环境与配置位置见[构建步骤](../../BASELINE_BUILD_PLAN.md)。

在副本根依次执行 `hb set -p nearlink_dk_3863`（退出码 0）和 `hb build`（退出码 255）。核对 `out/ohos_config.json` 中产品、内核和输出路径，按日志追踪应用编译和归档。

## 结果与修正

1. 沿用[实验 003](../003_clean_baseline/EXPERIMENT.md)的配置，归档其 `out/`，同步修正后的 `baseline.c`。本轮生成了 `libstarflash_baseline.a`，产品库和 SDK 中间库副本哈希一致。`hm_build.sh` 调用 `python3 build.py -c ws63-liteos-app -nhso`。
2. `sdk-build.log` 第 1867 行报告生成 `ws63-liteos-app.elf` 所需的 `libfsmanager_static.a` 缺失。检查 `output/ws63/acore/ws63-liteos-app/CMakeFiles/ws63-liteos-app.dir/`，`build.make` 第 235、262–263 行及 `link.txt` 仍要求文件系统库、`lib01_oled_demo.a` 和 `liboled_ssd1306.a`，未列入新应用库。后两库为检查发现的后续依赖，实际报错在第一项。
3. 本轮生成了 loaderboot 和 flashboot ELF，应用 ELF、MAP 和 FWPkg 未生成。日志另有 Kconfig、NV 文件、`coap_net.c` 跳过初始化等提示。保留 `out/`、`output/` 与 `ohos/` 三个目录，未借用原产品库补齐。
4. [实验 005](../005_clean_baseline/EXPERIMENT.md)在 sdkv102 的 `BUILD.gn` 为 `run_sdk_build` 加入文件系统库依赖，并同步修改 `build/config/target_config/ws63/config.py` 和 `libs_url/ws63/cmake/ohos.cmake` 的普通应用库清单。

## 本地证据

以下路径相对项目的 `.local/experiments/004_clean_baseline/`。原始终端输出为 `build.log`，`set.log` 为空。`run.py`、`exit-codes.txt`、Git 状态、配置及 `local-manifest.txt` 留在本地。公开摘要省略绝对路径、个人信息和原始日志，行号与哈希对应本地原件。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| `baseline.c` | 1053 | `022f3fc49e2151c32b3d8e671b0c50eeb811e15221936ce3255c48c7a87900d7` |
| `BUILD.gn` | 295 | `e6bb5667b914b9cc3a7d6e4f4ab00c655e12a717cd08d83cc68c740bf7b968f7` |
| `build.log` | 80922 | `da13cc37dd7981cbd117cf624a3881413c448c87a5e27701576436e010b17a49` |
| `sdk-build.log` | 144977 | `17ff9967f3afb07371e96f71b70dea86f67d667f2ec75e06f9ba91e8b255addd` |
| `out/nearlink_dk_3863/nearlink_dk_3863/build.log` | 162399 | `e6eaf431e6da965608e74bc556de05a9c69c6f682675dedfe1681645bd5ff01c` |
| `out/nearlink_dk_3863/nearlink_dk_3863/libs/libstarflash_baseline.a` | 3354 | `34114723865ccee484d2174ec6555757ea07266cfc4d300eeabe36e83248c3b4` |
| `output/ws63/acore/ws63-loaderboot/loaderboot.elf` | 596700 | `9b52a51042636af60bee9cad3815a871c53ca3ce060adc8c1f78ed941a98c29b` |
| `output/ws63/acore/ws63-flashboot/flashboot.elf` | 718572 | `dfa4159efc909a6991ca573e8571a1e9a48c869f70d1d3a999310b4e71704403` |
