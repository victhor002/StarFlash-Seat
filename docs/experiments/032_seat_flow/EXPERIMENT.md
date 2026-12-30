# 实验 032 · D2 单板事件流主机验证与 SDK 只读预检

2026-12-30，WSL2 Linux 6.6.87.2，GCC 11.4.0。分支 `feat/seat-rtos-integration` 从已提交的 D1 `6505018` 创建，父提交 `1efd4b7`。验证时 sf_seat_state.c 和 test_seat_state.c 有未暂存修改，应用及新测试未跟踪，暂存区为空。目标 HH-D01，单板单座位。最近实板证据仍为 [030](../030_buzzer_serial/EXPERIMENT.md)。

## 目的与配置

验证 [SF-D2-01](../../../src/platform/ws63v102/starflash_seat/seat_app.c) 所用的按键消抖、模拟采样、计时和消费路径，检查 [D1](../031_seat_host/EXPERIMENT.md) 回归及 ABI。采用 D-005、D-006、D-010、D-012、D-024，预约 30 s，暂离 20 s。SIMULATED 每轮 250 ms，3 个同类样本稳定，3000 ms 过期。阈值用于演示，真实 FSR 参数待标定。[任务、事件流与异常策略](../../TECHNICAL_PLAN.md#d2-单板任务与事件流)

## 命令与结果

在 D2 工作树根运行。实际主机脚本为下列命令，日志保存在 `.local/experiments/032_seat_flow/build.log`。复现用新目录以保留原件。ASan 关闭泄漏诊断。

```bash
mkdir -p .local/experiments/032_seat_flow
set -euxo pipefail
D=.local/experiments/032_seat_flow
A=src/platform/ws63v102/starflash_seat
flags=(-std=c11 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wshadow -Isrc/common)
sanitize=(-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -no-pie)
for suite in state flow; do
    inputs=(src/common/sf_seat_state.c tests/test_seat_$suite.c)
    if [[ $suite == flow ]]; then
        inputs+=(-I"$A" "$A/seat_flow.c")
    fi
    gcc "${flags[@]}" "${inputs[@]}" -O2 -o "$D/$suite"
    "$D/$suite"
    gcc "${flags[@]}" "${inputs[@]}" "${sanitize[@]}" -o "$D/${suite}_san"
    ASAN_OPTIONS=detect_leaks=0 "$D/${suite}_san"
    gcc "${flags[@]}" "${inputs[@]}" -std=c99 -fshort-enums -O2 -o "$D/${suite}_short"
    "$D/${suite}_short"
done
```

[原 11 组](../../../tests/test_seat_state.c) 和 [D2 8 组](../../../tests/test_seat_flow.c) 每种配置均退出 0，严格警告、ASan 和 UBSan 均未报告问题。主机用有界 FIFO 按值拷贝，主动推进模拟毫秒。下表结论均限于该环境。

| 验收项 | 用例和结果 |
| --- | --- |
| 1–3 | reset、book、occupy、leave、test_return 通过。启动 OFFLINE，三次空载后 FREE。预约、签到保留原截止时间，稳定有载后占用。暂离时保持载荷不会立即返回，先空再有才返回。 |
| 4–5 | test_deadlines 通过。签到后预约到点仍空载释放。暂离到期空载释放，持续有载转异常。 |
| 6–8 | test_abnormal 通过。未授权载荷、直接离座转异常。有载拒绝解除，空载确认后回空闲或恢复有效预约。 |
| 9–10 | test_pause 通过。停采、恢复、重新稳定及过期与两类业务时限同刻，均先离线再按上下文判定。 |
| 11 | test_replay、test_full 通过。按来源去重，迟到意图被拒，16 条饱和后统计失败。丢样先报失效再重建，旧计时被拒，漏投由 TICK 复核或下轮重投。 |
| 边界 | test_clock、test_button 通过。采集时间与消费时间分离，跨 UINT32_MAX、过期积压、上电按住、抖动、999/1000/2999/3000 ms 边界及一次释放一次动作。 |

另在本地运行 `bash .local/experiments/032_seat_flow/entry.sh`。参照 [007](../007_baseline_scheduler_fix/EXPERIMENT.md)，用模拟头和函数替换硬件及 OSAL 依赖，主机指针宽度不同，排除目标 unsigned long 尺寸断言。GCC C11 -O2 -Wall -Wextra -Werror -Wformat=2。14 个独立进程通过正常启动、GPIO、队列、锁、信号量、定时器失败及四任务各自创建和优先级失败。断言调度锁配对、锁外打印、句柄释放、失败回收、已建任务直接退出、回调只释放信号量。此检查未运行 LiteOS 调度器。

## SDK 依据与只读预检

以下相对 sdkv102。副本选择 nearlink_dk_3863、mini、liteos_m、1.10.102、ws63-liteos-app，产品 third_party_dir 指向 sdkv102。GN 2023 (d823fd85)，Ninja 1.12.0。配置取自 028 生成的 kernel/liteos/liteos_v208.5.0/menuconfig/include/menuconfig.h。100 tick/s，任务上限 64，栈最小 1024 B，动态队列 30，互斥锁 70，信号量 32，软件定时器 16。上限与运行剩余量分开核查。

- `application/ws63/ws63_liteos_application/main.c` 的 app_tasks_init 先于 osKernelStart。样例 `application/samples/peripheral/tasks/tasks.c`、`tcxo/tcxo_demo.c` 和 `kernel/osal/src/liteos/osal_task.c` 支持 osal_kthread_lock/create/set_priority、osal_kfree、osal_kthread_unlock。睡眠用 osal_msleep，日志用 osal_printk。驱动 `drivers/drivers/driver/tcxo/tcxo.c` 的 uapi_tcxo_get_ms 返回 uint64_t。GPIO13 配置沿用 [014](../../../src/platform/ws63v102/starflash_button/button.c) 和 [019](../019_button_confirm/EXPERIMENT.md)。
- `kernel/osal/include/msgqueue/osal_msgqueue.h` 第 68、72、107、110 行限制中断与软件定时器回调。LiteOS 的 osal_msgqueue.c、main.c 及 `middleware/utils/nv/nv_storage_lib/nv_async_store.c` 对应 osal_msg_queue_create、write_copy、read_copy、delete。读写超时以 tick 计，osal_msecs_to_jiffies 转换。osal_mutex_init、lock、unlock、destroy 用于快照和模拟参数。
- `kernel/osal/include/time/osal_timer.h` 和 `kernel/osal/src/liteos/osal_timer.c` 对应 osal_timer_init、start、destroy。los_swtmr.h 第 243 行定义 NO_SELFDELETE 为单次。semaphore/osal_semaphore.h 第 157–165 行允许回调 osal_sem_up，osal_sem_init 初值 0，任务 osal_sem_down_timeout 等待毫秒，失败清理 osal_sem_destroy。应用不在回调中续启或操作队列。
- 本地 `python3 .local/experiments/032_seat_flow/preflight.py` 核验历史 007、011、014、020、025 的归档、选择和源码，028 的 64 项输入输出及 [9 项产物](../028_buzzer_build/artifacts.sha256) 匹配。副本根另用 sha256sum -c 复核该清单。三处选择为 starflash_buzzer，新应用目录可用，三个待隔离输出目录均为实体目录。
- 本地 `python3 .local/experiments/032_seat_flow/syntax.py` 从 028 的 starflash_buzzer.ninja 读取 defines、include_dirs、cflags、cflags_c，去掉 CONFIG_PWM_USING_V151，加入仓库公共源码和新应用头路径。在产品输出目录用 riscv32-linux-musl-gcc 7.3.0 ver105.010 的 `-fsyntax-only` 检查三份 C。C99、ilp32f、rv32imfc、-fshort-enums、-Werror。D1 原下界比较触发 type-limits，改为无符号上界校验并新增负值回归。开发中修正日志字符串换行。最终退出 0，断言 unsigned long 4 B、SeatEvent 48 B、SeatMessage 72 B。副本预置 gn format --dry-run 检查应用 BUILD.gn 退出 0。

## 本地证据与限制

`.local/experiments/032_seat_flow/` 中 manifest.txt 记录绝对路径、输入、脚本、产物哈希和 Git 状态。调试信息和路径影响复现哈希。下列日志为主机输出。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 18726 | `5a4f2557a9a394c88ea6fa1b1a29bc1d7b8daa9e3dbd617269fda8159ac06869` |
| entry | 22016 | `77cd012ef2308739b73a32592b29582f92ec5bd361e0c9707efad2c9aea79e5b` |
| entry.log | 3193 | `9a3fc5897812814b4df71e2bffe175bcca31889c13d719cb98ec483027052fbe` |
| flow | 34432 | `0ea6197fa245e867a4050b1e2b2dfe5349015ac128b80499ef324f11b117d829` |
| flow_san | 157832 | `0bbd132c824e12fe7e7a69c57788160d22b24ba90a5b86ad678fb5398bbc06ca` |
| flow_short | 34432 | `f03078c3d8eef4ddb4b486a508e702623cf098b0e3e841c86240e8e8490bc12a` |
| preflight.log | 900 | `3e170d5cedc6183900d96bba6995fce112e7c00c1185e96d35f1372793003c47` |
| state | 33928 | `aa3ecd36a5c81e47fb05153c6d49b4236a6cdb4a5b46dca2c5bfab3cf61b76ac` |
| state_san | 133208 | `f1931ba1472ae1a02eae5d2bee69cdc2a7186c5f2964ef39040f0bcdcc7a61f5` |
| state_short | 29832 | `fac5fb01b7dde193d098448b641fedc0d7995c28a3082bfc61f402f0bd2c1730` |
| syntax.log | 5430 | `2b1dd382806fe905f2a8931d7812bceced55378bcf20ba1929257023faa8db77` |

实验后用户确认[单键方案 A（D-025）](../../DECISIONS_AND_OPEN_QUESTIONS.md)。随后仅更新 seat_flow.h 的阈值注释，实验时的原头文件保存在本地同编号目录，哈希见原清单。032 限于主机验证和只读检查。后续 SDK 切换与构建见[033](../033_seat_build/EXPERIMENT.md)。真实队列饱和、启动、打印时延、时钟精度、栈余量、GPIO13 手感以及 Q-013 待板测。切换与备份步骤见[基线计划](../../BASELINE_BUILD_PLAN.md#69-d2-应用切换)。
