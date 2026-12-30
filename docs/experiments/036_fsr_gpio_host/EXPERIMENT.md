# 实验 036 · SF-D3-GPIO-01 独立手按输入主机模拟

2026-12-30 22:12:26–22:12:27（UTC+8）。验证 [D-028](../../DECISIONS_AND_OPEN_QUESTIONS.md) 的 [GPIO10 数字输入任务](../../../src/platform/ws63v102/starflash_fsr_gpio/fsr_gpio.c) 和 [GN 目标](../../../src/platform/ws63v102/starflash_fsr_gpio/BUILD.gn)。目标板 HiHope HH-D01，用户报告仅 USB 连接。本次使用合成电平和时钟，未操作硬件。最近实板证据见 [035](../035_seat_serial/EXPERIMENT.md)。

## 环境与命令

- feat/fsr-load-sensing，HEAD b0f732cc6ffc3a779eaac3b73a571fd9f113b69f。运行时只有上述两个新文件未跟踪，暂存区为空。WSL2 Linux 6.6.87.2，GCC 11.4.0，GN 2023 (d823fd85)，RISC-V GCC 7.3.0 ver105.010。副本 nearlink_dk_3863、sdkv102 1.10.102、ws63-liteos-app 保持 033 的 starflash_seat 配置。
- 从 D3 工作树根运行以下命令，下文 D 指私有目录 .local/experiments/036_fsr_gpio_host/。脚本记录实际编译参数和绝对路径，复测使用新目录保存输出。

```bash
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/036_fsr_gpio_host/run.py > .local/experiments/036_fsr_gpio_host/build.log 2>&1
```

1. GN format --dry-run 通过。主机 check.c 直接包含应用 C，使用 SDK 的 GPIO、PINCTRL、TCXO 头，替代 app_run 和 OSAL，模拟板端 API。GCC -Wall -Wextra -Werror -Wformat=2，分别用 C11 -O2、C99 -fshort-enums -O2、C11 -O1 -fsanitize=address,undefined 运行同组检查。
2. 从 033 的 starflash_seat.ninja 提取 defines、include_dirs、cflags、cflags_c，去除该应用私有 common 路径。对新源码执行目标 GCC -fsyntax-only 和 -M，确认 gpio.h、pinctrl.h、pinctrl_porting.h、soc_osal.h、tcxo.h、app_init.h、hal_gpio_v150_comm_def.h 均来自 sdkv102。未执行 hb build、链接、下载和串口采集。
3. 按 [032](../032_seat_flow/EXPERIMENT.md) 的 C11 -O2 命令复跑 D1、D2 测试。脚本最终退出 0。首轮 trial.log 中 LeakSanitizer 与受跟踪进程环境冲突，后续关闭泄漏检查。trial2.log 中依赖断言误将 V150 公共定义头写成 HAL 实现头，已按 -M 实际结果修正检查脚本。最终 ASan、UBSan 无报告。

## 结果与局限

三套主机配置均通过以下断言。D1 11 组和 D2 8 组优化版通过。

| 检查 | 模拟结果 |
| --- | --- |
| 入口 | 调度锁配对、锁外打印、创建失败、优先级失败使用默认值、句柄释放通过 |
| 资源 | 非 GPIO 复用或输出状态拒绝接管。方向、上拉设置或回读失败即退出。运行中模式、方向、上拉异常停止并报告 UNKNOWN |
| 时序 | 3 样本和 30 ms 两项均满足才确认。29/30 ms、10 轮松按、上电按住、跨低 32 位边界、持续交替电平、时钟停滞或倒退及非法电平通过 |
| 实际任务函数的合成输入 | 第 4 轮 PRESSED、第 11 轮 RELEASED、第 16 轮间隔 81 ms 回 UNKNOWN、第 19 轮重新 PRESSED、第 119 轮 STATUS。模拟复用变化后停止 |

独立任务只报告电平。10 ms 是请求睡眠时间，30 ms、3 样本和 80 ms 间隔限制是试验起点。高电平可能来自开路。GPIO 驱动未初始化时 set_dir 会报错，get_val 可返回低电平，读值本身没有独立错误位。真实触发力度、端子接触、启动默认方向、内部上拉、采样周期与多轮稳定性待实板验证。未取得 ADC 数据或真实六态业务证据。

## 私有证据

D 下含源码快照、模拟头、check.c、run.py、三轮日志、主机产物、依赖与 manifest.txt，checksums.sha256 核验 16/16。以下哈希仅对应本次本地文件。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| BUILD.gn | 480 | ff59d3c2d3f8876a173206adc879b2775064aac538567446e5278755d014720d |
| build.log | 28501 | 686e395589d05954973e655d44df78d71918ff998071226d90e616a65aa84fe4 |
| check | 26432 | e4352f44d5391b0b95d1604eb36472d444501dc71db432c642a22b8ffeeccd05 |
| check.c | 5289 | 918f93dd768f9ed31359e6cbb57c748cbcfa3fa00f14dbec51490823ccbdf03c |
| deps.txt | 6178 | 80ee25c23c9d3edb4eea44e98c16a06540a631fbfefc1b362480733c78beba71 |
| flow | 34432 | 0ea6197fa245e867a4050b1e2b2dfe5349015ac128b80499ef324f11b117d829 |
| fsr_gpio.c | 4943 | 660fc5f4b017bcfc241238031ffdc0d523531b4c53244e8aa7942f0e52f03de2 |
| san | 73944 | 151e0e8fb89442f2342a6eeab8a3dd631c4a9d192d02db9d72ff72ac9de337d5 |
| short | 26528 | 17e855c4d6034ba187ef69fe5d31e132a832cf321074606fe93fc01002c1333c |
| state | 33928 | aa3ecd36a5c81e47fb05153c6d49b4236a6cdb4a5b46dca2c5bfab3cf61b76ac |
