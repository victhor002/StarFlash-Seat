# 实验 042 · GPIO10 真实载荷路径接入六态 RTOS 业务的主机验证

2026-12-31 11:57:10–11:57:18，11:58:03 复核选版与恢复材料（UTC+8）。按 D-033 验证[业务应用](../../../src/platform/ws63v102/starflash_seat/)和[六态状态机](../../../src/common/sf_seat_state.c)。目标 HH-D01，单片 FSR 接 GPIO10 和 GND，内部普通上拉，低有效。实板最近一次下载为 [038](../038_fsr_gpio_flash/EXPERIMENT.md) 独立采集版。本实验在主机运行，SDK 副本只读。

## 环境和复现

- `feat/fsr-load-sensing`，HEAD `b16b13cfc3e7d65c32f70a4946fa1fe60323ac09`，运行时 8 个已跟踪文件有修改，新增 `tests/test_seat_real.c`，暂存区空。WSL2 Linux 6.6.87.2、Python 3.10.12、GCC 11.4.0。nearlink_dk_3863，liteos_m，sdkv102 1.10.102，ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010，GN 2023 d823fd85。
- 在 D3 工作树根执行以下命令。私有脚本逐条记录编译参数、测试命令和退出情况。首次通过后将采样时间移至 GPIO 读取起点，补测暂离截止前松手和持续抖动，复跑全部用例。首次日志另存 `first-pass.log`。

```bash
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/042_seat_real_host/run.py > .local/experiments/042_seat_real_host/build.log 2>&1
python3 -u .local/experiments/042_seat_real_host/selection.py > .local/experiments/042_seat_real_host/selection-4.log 2>&1
```

仅用仓库文件可复跑[真实业务路径测试](../../../tests/test_seat_real.c)。

```bash
gcc -std=c11 -O2 -Wall -Wextra -Werror -Wformat=2 -Wconversion -Wpedantic -Wshadow \
    -DSF_SEAT_REAL -Isrc/common -Isrc/platform/ws63v102/starflash_seat \
    src/common/sf_seat_state.c src/common/sf_fsr_load.c \
    src/platform/ws63v102/starflash_seat/seat_flow.c tests/test_seat_real.c -o /tmp/starflash-seat-real-042
/tmp/starflash-seat-real-042
```

## 结果和边界

C11 -O2、C99 -O2 -fshort-enums、C11 -O1 ASan + UBSan（关闭泄漏检查）各通过 8 套测试。以下时间均来自合成时钟，GPIO 任务请求休眠 10 ms，主机按 [039](../039_fsr_gpio_serial/EXPERIMENT.md) 观测的 20 ms 间隔驱动。

| 路径 | 验证结果 |
| --- | --- |
| REAL 正常及异常 | 上电稳定空载转 FREE，预约、签到保留原截止，稳定按住转 OCCUPIED，申请暂离后松开再按返回。启动带载、未授权按住、未申请离座均触发异常，稳定空载后短按可恢复 FREE 或有效预约。340 ms 点按、80 ms 短暂松动均未触发反向稳定判定 |
| 到期与新鲜度 | 预约 30 s、暂离 20 s。按下或松开正在判定时撤回旧载荷，截止后按新稳定结果结算。最后稳定采集时间距截止恰好 1000 ms 时，两类截止均先 OFFLINE，恢复后按原截止结算。非法读数、81 ms 断档及持续 1000 ms 抖动均触发失效 |
| 队列与 USER | 用单槽拒写连续丢失 LOAD_PENDING、DATA_LOST，补报失效后重新稳定。另测 SAMPLE 漏投、过期消费、重复、来源混用、旧超时及计龄。启动按住无动作，200、999 ms 有动作，1000、2999、3000、4500 ms 无动作 |
| 入口与任务 | 模拟、真实、故障配置各通过 14、19、20 个用例。覆盖部分初始化失败、调度保护、回调只唤醒，真实路径另测 GPIO10 复用冲突、运行时配置变化、高低电平启动及队列拒写。故障配置在 10 s 后暂停一次 2 s，恢复采样时检测断档并重建至 FREE |
| 回归 | D1 11 组、D2 8 组（含 16 槽满队列及模拟模式拒绝 FSR）、独立 GPIO 入口、[041](../041_fsr_load_host/EXPERIMENT.md) 判定与 [040](../040_fsr_gpio_press/EXPERIMENT.md) 97 条报告回放均通过。CSV 重新提取逐字节一致，实测报告仅用于判定回放 |

入口模拟复用 032、036 替身，移除 seat_app.c 的头文件引用和宿主机不适用的 unsigned long 宽度断言，顺序执行采集和管理任务。故障用例略过部分重复保持帧以适应模拟 FIFO。停采期间时钟驱动的过期另由状态机测试覆盖。整机并发、调度延迟、串口负载、栈峰值和队列余量仍待上板测量。[任务与事件流](../../D3_FSR_PLAN.md) 记录各时刻语义和按键规则。

## 静态检查与回退核对

- 沿用 037 Ninja 参数，加仓库头路径与模式宏。RISC-V GCC 以 C99、ilp32f、rv32imfc、-Werror、-fshort-enums 执行 `-fsyntax-only` 和 `-M`，三模式通过，SeatEvent 48 B、SeatMessage 72 B。核对 GPIO、pinctrl、OSAL、TCXO、app_init 依赖。入口拒绝缺少模式、双模式和模拟加故障宏。
- `gn format --dry-run` 通过。在私有临时根目标中附加原应用 BUILD.gn，执行 `gn gen` 与 `gn desc` 检查 sources 和 defines。real 与 fsr_fault 各四份 C，后者多 SF_SEAT_FAULT，simulated 三份 C。缺选和非法选项均拒绝。前次脚本曾把 D2 输出指向当前 037，后改用 previous-033。临时工程跨目标依赖触发 OpenHarmony 组件信息缺失，改在同一根文件验证应用目标。过程日志保留。产品集成、链接、镜像标识与板端表现待验。
- 产品 GN 和两份 SDK 清单均为 starflash_fsr_gpio。[037](../037_fsr_gpio_build/EXPERIMENT.md) 当前清单 63/63，[033](../033_seat_build/EXPERIMENT.md) 结合 previous-033、D2 工作树和 SDK 共 66/66，两份公开产物清单各 9/9。下次切换按[构建计划 §6.11](../../BASELINE_BUILD_PLAN.md)复核并归档。

## 私有归档

D3 工作树 `.local/experiments/042_seat_real_host/` 和主工作树 `.local/backups/20261231-seat-real/042_seat_real_host/` 的 `sha256sum -c checksums.sha256` 各通过 57/57。清单 SHA-256 为 `65e1bb6c1ca9cd1ada78858fefcc94b35ef4b566ea3304e89b600a013a094363`。绝对路径和完整大小见私有 manifest.txt。下表摘录关键输入与主机产物。

| 相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 166779 | 90b8ea476ec9bf6d1d4f98871508933530610558af086f87008e52c8ceec3ffc |
| deps-real.txt | 6597 | c7e88f72b76af4a1e47d817b3bd303263f9e7d7917cd828b1b032d7f83cf3aa9 |
| real_entry.c | 5810 | 40b636c95de69408d432122ee04774ddb782514a70ba526464c92e538736500c |
| real_opt | 30136 | 6a713df720641e66ed003ae7130d78abd0f558dd1e1e12b507e335a5cb3142c6 |
| real_san | 154520 | d967cbee3e027cfbecd3b815b72eb8f8b8e678a0b1bec90835feb424a9c1e13b |
| real_short | 30136 | a72393b7ee17613311120b1030e3a050696ad6e60ca32279e09f6cdfed17fdb0 |
| run.py | 4987 | b0419f2f1ca8e6174bd3042aeac0eca4e0f74f3b4bb42f4bacf0adf3813fae6a |
| selection-4.log | 538 | 86eda5b650ae87747f027856fa9f871a4f5bfebc2a90fa9e9d2ca0fb5d47ebb1 |
| selection.py | 3448 | 4f59df4b110d946e9a5f838d00eff05169f2aa49e6171081db84f476aea008d5 |
| source/src/common/sf_event.h | 1161 | 72dba7c1a3c400dac9c2a42b0db2cc5536e22a13caf3b155844780a6dd765e8f |
| source/src/common/sf_seat_state.c | 7817 | e70fca01f5a3e931fd348ebc9cf27c2f226fe119a908a7645c0e722399e6f616 |
| source/src/platform/ws63v102/starflash_seat/BUILD.gn | 1048 | 542e5296294899cf9a67294328f04bf58ccd4be0dac9b648fbac47633ec2c7b1 |
| source/src/platform/ws63v102/starflash_seat/seat_app.c | 16024 | 88ba6dd02cec47b9e9b4207616a7310de2e9c5e3e19c8d5ba2cebcf224e5e13c |
| source/src/platform/ws63v102/starflash_seat/seat_flow.c | 6337 | 9b40d0ebfdc0e4be7f3069c42d53a8d9f3a99c92ac2ad4846d89433f4f5e3eb4 |
| source/src/platform/ws63v102/starflash_seat/seat_flow.h | 2501 | 3a48347a40c79a169e6f6aba2043a6a141bf380822c9e132f84ec9fbb4db80e3 |
| source/tests/test_seat_flow.c | 12359 | c49a90a4cc1fb8bc2a367279528d934f511c5695c1eeb18213c8a45b3ebc82f3 |
| source/tests/test_seat_real.c | 9181 | a26b87a8e750e9a0100ce40eead1192383fcdc46f018bfd219ecd25b3f930b4e |
