# 实验 067 · 右槽选版与主机回归

2026-12-31（UTC+8），WSL2，Python 3.10.12，HH-D01 / WS63，标称 4 MB Flash。feat/seat-led-feedback，HEAD 67bfc301f1e51658ede5c852f2e0c45cc99e3cdb，整插版与接线文档修改中，暂存区空。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。

核查 [D-041](../../DECISIONS_AND_OPEN_QUESTIONS.md) 的独立选版和五线回退。先核对 055 的 96 项输入输出、9 项公开产物及备份。GCC 11.4.0、GN 2023 d823fd85。沿用 054 的私有桩及 046 回放，新增 real_slot 独立检查。工作树根执行以下命令。

~~~bash
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/067_seat_slot_host/selection.py > .local/experiments/067_seat_slot_host/selection.log 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/067_seat_slot_host/run.py > .local/experiments/067_seat_slot_host/build.log 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/067_seat_slot_host/panel.py > .local/experiments/067_seat_slot_host/panel.log 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/067_seat_slot_host/led.py > .local/experiments/067_seat_slot_host/led.log 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/067_seat_slot_host/slot.py > .local/experiments/067_seat_slot_host/slot.log 2>&1
~~~

C11 O2、C99 短枚举与 ASan + UBSan 每组 11 套通过。每组注入 1409 个 OLED 写失败和 7 个启动等故障。五线 33/33，整插 45/45，覆盖 P02 输入上拉、禁止 P10 输出、P11 上拉解除、P10 被复用、下拉变化或读高、灯路互斥、过期及 OLED 故障隔离。六模式 GN 选源、宏、RISC-V 依赖与语法通过，三个显示模式可重定位链接通过，拒绝空选版、非法模式和七种非法宏组合。未生成产品包或写板。上电到应用入口的瞬态、实际连通及压力响应需实测。

## 证据

工作树 .local/experiments/067_seat_slot_host/ 与主工作树 .local/backups/20261231-seat-led/067_seat_slot_host/ 各校验 94 项。绝对路径、命令和清单见私有目录 commands.txt、manifest.txt 及 checksums.sha256。

| 本地文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| baseline.txt | 31013 | 11617e1dc2164bd9c85462ad961c61cd26368d30f6d08c7906394e246eda608a |
| selection.log | 1194 | 14d2e422e9f5be06be8d0ca99347f035632adc49821a22749057cd9ee84ef0f6 |
| build.log | 357998 | c218fb26f5f3e8e0170427577b14719cb2f05bbc4ce1db42803863ff89acca82 |
| panel.log | 19924862 | 31563b3ff716c470f6fbca5b9d41aad1a03326781bbe73aa6118bf4a7aeb2923 |
| led.log | 322853 | 23b6305c9719ae0822d9b99fb382618225336d476cbc2912a1b0aa2894e9c30f |
| slot.log | 467551 | 81acee3dba67928b2a3700ff960eb7ee17aca9339242d6d283c9381c1986fe1c |
| slot-combined.o | 70080 | 363667a4e49aa3492fb637010222c916cebdd0e26e5efd19a35654f34bff6bde |
