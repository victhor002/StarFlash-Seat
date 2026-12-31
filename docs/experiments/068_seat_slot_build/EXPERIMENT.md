# 实验 068 · 右槽版首次产品构建

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

构建独立整插版。工作树根运行 python3 -u .local/experiments/068_seat_slot_build/run.py --check，再去掉 --check 执行。核对 055 的 96 项（已变更的项目源对应 055 源快照）与 9 项产物，在 previous-055/ 归档 41 份配置和旧源码、三处输出，复核 50/50。同步 067 的 13 件到副本 starflash_seat，三份选择器仍指向该应用。在 SDK 副本根执行，环境见[构建计划 §3.1](../../BASELINE_BUILD_PLAN.md#31-课程应用使用-hb-build)。

~~~bash
hb set -p nearlink_dk_3863
hb build --gn-args starflash_seat_mode=real_slot
~~~

15:31:13–15:31:53。hb set 成功。SDK 记录 packet success，但 Ninja 生成 all_parts_info.json 时 merge_all_subsystem.py 导入 ssl.py，在 enum.py 报 Segmentation fault。hb build 退出 255，根因待定。out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg 已产生，未作为下载候选。失败输出隔离到 [069](../069_seat_slot_rebuild/EXPERIMENT.md) 的 previous-068/。私有备份单独保留日志、源码和失败包，previous-055/ 留在工作树。

## 证据

工作树 .local/experiments/068_seat_slot_build/ 与主工作树 .local/backups/20261231-seat-led/068_seat_slot_build/ 各校验 75 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 86497 | c7dae0269a69097812fd3cc4e03cbbfba18534bda1a0b0ff0cf052ffffbd1123 |
| product-build.log | 166774 | 4ea18cad60cf934dbba9591d5a387fc0e63480419a2701fea8b0e83166a09c00 |
| sdk-build.log | 152456 | ac7fde2fc1fc93c3ce35687c21bce484ee4ce88e8c5703102fc05eccdf679c4a |
| ws63-liteos-app_load_only.fwpkg | 1393556 | 18c3a16d06b340e5dc88fd41ae0474a5105b60c245bf3fc9ad9cd225d99d6e98 |
