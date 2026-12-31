# 实验 054 · D4.2 三色反馈主机回归与目标编译

2026-12-31（UTC+8），WSL2，feat/seat-led-feedback，HEAD 3b7b7ff2579e552076aa61d627c88b7bdab42201，暂存区空。目标 HH-D01，WS63，标称 4 MB Flash。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，ohos-build 1.0.0，RISC-V GCC 7.3.0 ver105.010。GCC 11.4.0，Python 3.10.12，GN 2023 d823fd85。工作树修改 starflash_seat 的 GN、入口、显示、模式约束及 tests/test_seat_display.c，新增 seat_led.c，均未暂存。验证 [第 7.4 节](../../COURSE_PROJECT_SPEC.md#74-图书馆静默反馈) 和既有模式。未写板。

~~~bash
D=.local/experiments/054_seat_led_host
ASAN_OPTIONS=detect_leaks=0 python3 -u "$D/selection.py" > "$D/selection.log" 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u "$D/run.py" > "$D/build.log" 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u "$D/panel.py" > "$D/panel.log" 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u "$D/led.py" > "$D/led.log" 2>&1
~~~

- [049](../049_seat_oled_build/EXPERIMENT.md) 输入输出 92/92、公开清单 9/9。临时 GN 工程检查 real_led、real_oled、real、fsr_fault、simulated 的源文件和宏，空选版和非法选版拒绝。初次 GN 格式检查失败，使用副本 gn format 后通过。
- 复用 [048](../048_seat_oled_host/EXPERIMENT.md) 桩和回放。C11 O2、C99 短枚举、ASan + UBSan 三组，每组通过载荷、状态、流转、模拟入口、真实业务、OLED、真实入口、故障入口、GPIO 和 LED 十套。040 数据重提取一致。新增断言覆盖六态、FREE 等待、999/1000 ms、新鲜度恢复、时钟回退、异常 499/500/999/1000 ms、退出和重入。
- 每组按 046 的 110 条摘要和启动样本回放，逐一注入 1409 个 OLED 写入失败与 7 项启动等故障，检查业务继续。另对 real_led 每组跑 11 个集成场景，模拟引脚复用、已有输出、配置中断、关灯失败、读回不符、OLED 首写失败、两任务创建或优先级失败、运行期复用变化等。每次模拟写入断言高电平最多一路，模拟锁忙时旧快照到期熄灯。首次合并源文件时桩内名称冲突，适配器重命名后 33/33 通过。
- 沿用 043 Ninja 基础参数，补入 OLED 和 LED 的选版参数，RISC-V GCC 对五模式检查语法、依赖和六种非法宏组合。real_led 七个 C 单元与 real_oled 六个单元各执行可重定位链接。真实产品命令及完整链接另见 [055](../055_seat_led_build/EXPERIMENT.md)。主机桩无法验证实物极性、并发调度、GPIO 复位波形或总线质量。

## 证据

工作树 .local/experiments/054_seat_led_host/ 与主工作树 .local/backups/20261231-seat-led/054_seat_led_host/ 均通过 sha256sum -c checksums.sha256（各 107 项）。绝对路径和完整清单见 manifest.txt，原始文件和脚本仅留本地。

| 私有目录相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 291934 | a7cca10b44418fe554927629881c0ee86a708f2200deb9640a5faec1d299ea3e |
| selection.log | 943 | 51fd5a2653a79ceacc2c226f56cbbccef0753121fcad06ae33d13a3241adc2c5 |
| led.log | 322847 | e25ccc47eaa21a55d3262cf1b4cb817ac93d66fe1171886b4f4d5ad9ee8419f4 |
| panel.log | 19916354 | 9025f28f6c20dfb64ac2f91216b427f94303985b38910ee8d5379d2a9b5113e9 |
| led-combined.o | 68372 | 0178a82f35324ca7c15405f04186269289813fd7c5cad7a3c3d984f9004d1d27 |
