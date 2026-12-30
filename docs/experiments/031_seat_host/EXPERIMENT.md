# 实验 031 · D1 单座位六态主机模拟

2026-12-30，WSL2 Linux 6.6.87.2-microsoft-standard-WSL2，GCC 11.4.0，C11。工作树 `feat/seat-state-machine` 基于 `1efd4b7`，测试时规则与文档修改未暂存，源码与测试未跟踪，暂存区为空。四份上下文规则来自 `c2e96a5`，路线图保留阶段 C 证据。

## 目的与方法

用[测试程序](../../../tests/test_seat_state.c) 串行投递 [SeatEvent](../../../src/common/sf_event.h)，验证[状态机](../../../src/common/sf_seat_state.c) 的六态转换、快照、时限和拒绝路径。主用[演示规则](../../COURSE_PROJECT_SPEC.md#73-d1-课程演示规则)为预约 30000 ms、暂离 20000 ms、过期 3000 ms、连续 3 个同类样本、未申请离座转异常、稳定空载后按键确认。另测连续 2 个、暂离 500 ms、自动暂离和自动解除。时间均由程序注入，测试间隔仅供边界验证。

## 实际命令

从 D1 工作树根目录执行。先创建本地证据目录，再将两次编译及运行的命令与输出记录到该目录的 `build.log`。

```sh
mkdir -p .local/experiments/031_seat_host
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wshadow -Isrc/common src/common/sf_seat_state.c tests/test_seat_state.c -O2 -o .local/experiments/031_seat_host/test_seat_state
.local/experiments/031_seat_host/test_seat_state
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -Wconversion -Wshadow -Isrc/common src/common/sf_seat_state.c tests/test_seat_state.c -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -no-pie -o .local/experiments/031_seat_host/test_seat_san
ASAN_OPTIONS=detect_leaks=0 .local/experiments/031_seat_host/test_seat_san
```

## 结果

两版编译与运行均退出 0，各输出 `PASS: 11 seat state test groups`。严格警告、ASan 和 UBSan 未报告问题。ASan 关闭泄漏检测。原始记录含模拟毫秒、序号、事件、状态与原因。

| 断言组 | 验证结果 |
| --- | --- |
| invalid、window | 拒绝非法配置、事件、回放、倒序、过期或未来样本。启动须建立窗口，抖动不刷新稳定时间。 |
| return、timeout_identity | 持续有载不算暂离返回。先空后有载可返回。同一预约与相同截止时刻的旧计时被拒，预约号或截止时间不符也被拒。 |
| expiration、deadline_edges | 签到未坐下仍到期。切换中暂缓释放。暂离截止 20030 ms，分别在 20029 和 20030 ms 达到稳定有载，前者返回占用，后者异常。 |
| offline_priority、recovery | 预约和暂离分别与采样过期同时触发，均先离线。显式失效后旧采样无法恢复，重建窗口后按原时限及载荷判定。 |
| abnormal、config | 未授权载荷、未申请离座、空载确认、恢复剩余预约与自动策略通过。模拟漏投超时后由 TICK 结算。 |
| delayed_sample | 跨过 32 位毫秒边界，排队时间计入样本年龄，过期后单个新样本无法恢复在线。 |

## 本地证据与限制

目录为 `.local/experiments/031_seat_host/`，绝对路径、输入文件哈希和 Git 状态见本地 `manifest.txt`。调试构建包含本机路径，哈希仅标识本次产物。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| test_seat_state | 33928 | `038f3457c99b4b3a87588641a2a5d3f6c399e24f53caa3cd74d5599a7077e48f` |
| test_seat_san | 133024 | `c9375ac859ef126a8b6aa6b86f4807f32572beffb2bb787b898f21b623fbe608` |
| build.log | 11374 | `d6ce2e8b530d22ea5e34c9121faa297f839f4fe7718dae19ef86968095c1ddb7` |

板卡与 SDK 均未参与。未构建固件、烧录、采集串口或验证实际 FSR、RTOS 队列满及显示反馈。最近一次实板记录见 [030](../030_buzzer_serial/EXPERIMENT.md)。实验后用户确认主用演示规则，见 [D-024](../../DECISIONS_AND_OPEN_QUESTIONS.md)。实际采样参数待标定。
