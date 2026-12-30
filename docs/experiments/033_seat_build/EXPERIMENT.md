# 实验 033 · HH-D01 单板 RTOS 业务应用正式构建

2026-12-30，目标 HH-D01（WS63，规格书标称 4 MB Flash）。用户在确认 [D-025 单键方案 A](../../DECISIONS_AND_OPEN_QUESTIONS.md) 后授权修改 SDK 副本并运行 hb build。目标是将 [032 主机验证](../032_seat_flow/EXPERIMENT.md) 的 D2 代码编译为产品固件，检查 OSAL 实际链接、业务入口和镜像。应用标识 `SF-D2-01 SIMULATED`。实板最近证据为 [030](../030_buzzer_serial/EXPERIMENT.md) 的 SF-028-01，033 仅构建与静态核验。

## 输入和操作

- 分支 `feat/seat-rtos-integration`，HEAD `65050182f6fd303593e52bde14f3b3ae931c2808`。构建前 10 个文件有未暂存修改，新增应用四文件、事件流测试和实验 032 共 6 个文件未跟踪，暂存区为空。构建输入为 [starflash_seat](../../../src/platform/ws63v102/starflash_seat/) 的四文件和 [src/common](../../../src/common/) 的三文件。与 032 清单相比，只有 seat_flow.h 的 D-025 注释更新。
- WSL2，Python 3.10.12、ohos-build 1.0.0、GN 2023 (d823fd85)、Ninja 1.12.0、CMake 3.22.1、Make 4.3。产品与 SDK 两套 RISC-V GCC 均为 7.3.0 ver105.010。nearlink_dk_3863、mini、liteos_m、sdkv102 1.10.102、ws63-liteos-app。
- 从工作树根执行下列本地命令。032 的 preflight.py 在切换前复核 007、011、014、020、025、028 的归档、源码和应用选择。033 的 run.py 再核对 028 的 64 项清单和本次输入。脚本及原始日志均在本地，复现切换见[基线计划 §6.9](../../BASELINE_BUILD_PLAN.md#69-d2-应用切换)。

```bash
D=.local/experiments/033_seat_build
python3 .local/experiments/032_seat_flow/preflight.py
python3 "$D/run.py" --check
python3 -u "$D/run.py"
python3 "$D/verify.py" > "$D/verification.txt"
python3 "$D/verify-package.py" > "$D/package-check.txt"
python3 "$D/archive.py"
```

归档 14 份配置、六版应用源码与 GN，移出产品 out、SDK output 和 interim_binary/ws63/libs/ohos，归档 26 项输入与 9 项产物逐项匹配。同步 7 个文件到副本 applications/sample/wifi-iot/app/starflash_seat/，公共源码放在其 common/。配置差异仅为应用 BUILD.gn 的 features、SDK 的 config.py 和 ohos.cmake 各将 starflash_buzzer 换成 starflash_seat 一次。

构建脚本在副本根以独立进程执行以下命令（UTC+8）。20:21:28–20:21:29 选产品、20:21:29–20:22:12 构建，退出码均为 0。两次命令之间核实产品、板型配置、内核和输出目录。

```bash
cd ~/near_link_sdk_starflash
compiler="$PWD/device/soc/hisilicon/ws63v100/sdkv102/tools/bin/compiler/riscv/cc_riscv32_musl_105/cc_riscv32_musl/bin"
export PATH="$compiler:$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin"
export PYTHONDONTWRITEBYTECODE=1 PYTHONFAULTHANDLER=1
hb set -p nearlink_dk_3863
hb build
```

## 构建和链接核验

1. build.log 第 100、110、132、142 行记录三个编译单元和 libstarflash_seat.a，第 616、619 行记录 549/549 和成功。sdk-build.log 第 430、831、2020、2036 行依次确认 flashboot、loaderboot、liteos_app 和封包成功，flashboot.mem 为 20109 B。产品 args.gn 相对 028 仅两处时间值变化。
2. 用 Ninja -t commands 获取三条实际 GCC 命令，逐个复跑 -M 与 -fsyntax-only。C99、-fshort-enums、ilp32f、rv32imfc、-Werror，应用未继承蜂鸣器专用宏。D1 头来自同步的 common/，GPIO V150、PINCTRL、TCXO、OSAL 头和 619 个 SDK 编译单元来自 sdkv102。33 份产品库与 OHOS 中间库一致，链接 32 份，余 libmbedtls.a。核对 59 份配置、MAP、日志等，未见旧树和历史应用混入。ELF、BIN、签名 BIN 及两个包均含 D2 标识，未见旧版本标识及原 OLED 位图。
3. MAP 第 38918–38922 行唯一 app_run 槽 0x2304A4 来自 libstarflash_seat.a 的 seat_app.o。ELF startup 段指向 starflash_seat_entry 0x36F5BE。反汇编确认 [007 调度保护](../007_baseline_scheduler_fix/EXPERIMENT.md) 的加锁、创建、设置优先级、释放句柄和解锁顺序。任务表四个入口分别为 Seat_Manager_Task 0x36FB0C（24）、button_task 0x36F990（23）、simulation_task 0x36F8F2（25）、clock_task 0x36F774（26）。栈参数均为 4096 B。
4. 队列深度 16、每条 72 B。管理任务调用 osal_msg_queue_read_copy、seat_consume，后者调用 sf_seat_apply。write_message 调用 osal_msg_queue_write_copy。时钟初始化封装跳转至 osal_timer_init，LOS_SwtmrCreate 模式 2（单次）。回调只用 osal_sem_up 唤醒任务，clock_task 调用 osal_timer_start 与 osal_sem_down_timeout。生成配置为 100 tick/s，动态队列启用，任务、队列、信号量、互斥锁、软件定时器上限分别为 64、30、32、70、16。
5. sdk-build.log 第 1870–1878 行链接统计为 PROGRAM 1351404 / 2357504 B（57.32%）、SRAM 248256 / 548608 B（45.25%）、DTCM 15252 / 16384 B（93.09%）。运行时堆余量、任务栈峰值和消息积压待实测。

## 封包和恢复依据

产品与 SDK 对应包逐字节一致。按 [028](../028_buzzer_build/EXPERIMENT.md) 的解析方法复核包头、长度、CRC16、条目顺序、边界和填充。全包 7 项，CRC16 0x7635，与 028 相比仅应用记录和载荷发生变化。全包包含启动区与 NV，后续应用下载候选仅为产品输出的 `ws63-liteos-app_load_only.fwpkg`。两项包 CRC16 0xE208，内容和参数与全包对应项一致，未独立验签。

| 两项包记录 | 偏移 | 类型 | 数据长度 | 映射地址 | 包内范围字段 |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0x74 | 0 | 0x7AC0 | 0 | 0x200000 |
| ws63-liteos-app-sign.bin | 0x7B44 | 1 | 0x14A600 | 0x230000 | 0x14A600 |

- Type 0 加载 Loader，Type 1 为应用。签名 Loader 去掉 0x380 字节头与本次 loaderboot.bin 一致，签名应用去掉 0x300 字节头与本次应用 BIN 一致。两项包无根参数、SSB、主备 flashboot、NV 或 eFuse 镜像。
- 应用结束地址 0x37A600（不含）。按 [normal 估算依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据) 向上取整到 4 KiB，映射 [0x230000, 0x37B000)，物理 [0x030000, 0x17B000)，在包内应用分区 0x20 的 [0x030000, 0x270000) 内。较 028 多一个扇区。实际 Flash ID、板上分区、擦写范围和运行期 NV 行为待查。
- 028 备份位于本地 033 目录的 previous-028/ 下，按[原清单](../028_buzzer_build/artifacts.sha256)定位产品两项包。恢复需另取授权，先核对断电接线。028 覆盖末端较短，恢复可能保留 033 尾部，应用包无法恢复个性化 NV。

## 警告和边界

- ccache 缺失、PRELOAD 默认 arm、GN 无效参数及依赖配置告警持续。实际应用使用 RISC-V GCC。对比 028 的 product-build.log 与 sdk-build.log，按含小写 warning: 或 new failed1. 的原行及重复次数统计，分别 239 和 44 行，两版完全匹配。含 cjson NOTICE 重复、其他源码 9 处隐式声明、Kconfig 默认值、NV 中间文件缺失、coap_net.c 跨初始化跳转和 18 次 new failed1.。最后一项含义待查。CONFIG_LFS_PARTITION_ID=51，Q-013 仍待板端复核。
- 未烧录或采集串口。下一步单独核对本板、本包、端口、范围、接线和恢复条件，取得具体授权。板测需验证启动、四任务、USER 档位、模拟载荷、计时、离线恢复和串口输出。业务采用 SIMULATED 分类结果，真实 FSR 参数待标定。

## 产物与原始证据

[九项清单](artifacts.sha256) 以 SDK 副本根为基准。本地 D2 工作树 `.local/experiments/033_seat_build/` 保存 inputs-outputs.txt 的 66 项绝对路径、大小和 SHA-256，以及配置、源码快照、构建日志、退出码、反汇编、包解析和产物。除 previous-028/ 外另存主工作树 `.local/backups/20261230-seat-d2/033_seat_build/`。两处 sha256sum -c checksums.sha256 各通过 74/74。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| libstarflash_seat.a | 40028 | `25845d7b1ab4662ce9a5c8b1a6d4ae619f9e6ac4c134c53bad54c4b62903c9a1` |
| ws63-liteos-app.elf | 17397224 | `b5015e057c048d103495ac8d9d033a7542d5174464f2a84d259c345d182fe9b3` |
| ws63-liteos-app.map | 7975940 | `b8f40617a9aa5ad1d391f0f029df6dedb2e802e683f120533714850cec6e3fef` |
| ws63-liteos-app.bin | 1352448 | `d48eb0edc3d1176dba516ed19be09e3c40368ea1d9ff1cc1ff7ce003c965856f` |
| ws63-liteos-app-sign.bin | 1353216 | `6e4054e1fe31490f1ce750f155482fee64c91caa736b6a5ad304b2cfbef60504` |
| SDK ws63-liteos-app_all.fwpkg | 1511976 | `6d286e504b99ccb11f10be4ce41525fd625c4fa92bf6c3f88f3932059c991a6e` |
| 产品 ws63-liteos-app_all.fwpkg | 1511976 | `6d286e504b99ccb11f10be4ce41525fd625c4fa92bf6c3f88f3932059c991a6e` |
| SDK ws63-liteos-app_load_only.fwpkg | 1384788 | `cc84050cfca6d9371b9f946dfacf0e58d6e8160cd2aaae9b2e50462195e6d1a6` |
| 产品 ws63-liteos-app_load_only.fwpkg | 1384788 | `cc84050cfca6d9371b9f946dfacf0e58d6e8160cd2aaae9b2e50462195e6d1a6` |
| build.log | 77439 | `6e811b289190712126470ebe460800f5224a8cf53a56424f7c03be3c1c1486c9` |
| product-build.log | 159697 | `2fba04af7c2f9858d5bab564ea486d6cee82da4f3fc6495c521a7b18e4931d55` |
| sdk-build.log | 152456 | `aebf69c221999bcc1b3f2e571da100def8d32678409edf4cae727938394805a0` |
