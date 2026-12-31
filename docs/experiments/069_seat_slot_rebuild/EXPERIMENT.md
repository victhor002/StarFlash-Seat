# 实验 069 · 整插版全量重建

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

复核 068 同源和配置并隔离三处失败输出。工作树根按顺序执行以下脚本。

~~~bash
python3 -u .local/experiments/069_seat_slot_rebuild/run.py --check
python3 -u .local/experiments/069_seat_slot_rebuild/run.py > .local/experiments/069_seat_slot_rebuild/precheck.txt 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/069_seat_slot_rebuild/verify.py > .local/experiments/069_seat_slot_rebuild/verification.txt 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/069_seat_slot_rebuild/verify-package.py > .local/experiments/069_seat_slot_rebuild/package-check.txt 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/069_seat_slot_rebuild/postflight.py > .local/experiments/069_seat_slot_rebuild/postflight.txt 2>&1
python3 -u .local/experiments/069_seat_slot_rebuild/archive.py
~~~

在 SDK 副本根执行，环境见[构建计划 §3.1](../../BASELINE_BUILD_PLAN.md#31-课程应用使用-hb-build)。

~~~bash
hb set -p nearlink_dk_3863
hb build --gn-args starflash_seat_mode=real_slot
~~~

15:33:22–15:33:48，均退出 0，Ninja 553/553。SDK flashboot、loaderboot、liteos_app 和 packet 成功。产品及 SDK 的 239、44 行告警与 055 对照一致，项目应用无新增编译告警。619 个 SDK 单元均在 sdkv102，33 个库同源、32 个链接。七个应用单元启用 REAL、OLED、LED、SLOT，复查 GPIO、I2C V150、依赖、MAP、7 个栈用量探针对象和六任务。app_run 唯一槽 0x2304A4 指向 0x36FDF2，入口先调用 seat_slot_prepare，FSR 取 P02 上拉。

副本 out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg，1393556 B，SHA-256 58c4847b099dee7ca050b17022241c0e7c3ec67c967ca1aafe7f24be719ada2c，real_slot，SF-D4-SLOT-01 FSR。 [九项产物](artifacts.sha256)及 96 项清单通过。两项包头 CRC16 0x0BA7，Loader 0x7AC0，应用 0x14C840，地址 0x230000。全包与 055 另六项相同。签名体与 BIN 跨 0x300 头逐字节匹配，未验签、未读回或写入实板。055 恢复归档在 068 的 previous-055/。

## 证据

工作树 .local/experiments/069_seat_slot_rebuild/ 与主工作树 .local/backups/20261231-seat-led/069_seat_slot_rebuild/ 各校验 109 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 78072 | 6eb62f802ccdd789655cf6ebcb5a930583b962f2e8316937edcc8c0649166995 |
| verification.txt | 4371 | f39392e2cef276add17553ceb145f018b68fb7d257f68244c1e597cba202c62f |
| postflight.txt | 2784 | d0c622aa8108d5be4481ab6304bf3187c580dc900c972ce93bd5d6c08b64f92a |
| package-check.txt | 1932 | 7146d98cc8817bfb0795d0ec3b0a1c17eaca17b733cab32110acc670d0898102 |
| artifacts.sha256 | 1398 | f7ddda0a1570a2bca29d887b66ffe6cc445d1632cd4ec1efb785212d394a7aea |
