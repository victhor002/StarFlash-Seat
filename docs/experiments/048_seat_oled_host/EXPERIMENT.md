# 实验 048 · D4.1 OLED 实时业务显示主机验证

2026-12-31 13:13–13:18（UTC+8）。目标为 HH-D01、GPIO10 数字手按 FSR、GPIO13 USER 与 HiSpark OLED VER.A。验证 [starflash_seat](../../../src/platform/ws63v102/starflash_seat/) 的 `real_oled` 选版、画面、快照新鲜度及显示故障隔离。SDK 副本与最近实板版本见 [043](../043_seat_real_build/EXPERIMENT.md) 至 [047](../047_seat_real_edges/EXPERIMENT.md)。本次仅在 WSL2 运行。

## 环境与命令

- `feat/seat-oled-display`，HEAD `1dd7905a96fc6e0c646bbe1fc689de99989dcfe8`。测试时修改 BUILD.gn、seat_app.c、seat_flow.c、seat_flow.h，新增 seat_display.c、seat_display.h、seat_oled.c 和 tests/test_seat_display.c，暂存区空。
- WSL2 6.6.87.2、GCC 11.4.0、Python 3.10.12、GN 2023 d823fd85。沿用 043 的 nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app、RISC-V GCC 7.3.0 ver105.010。产品 GN 与两份库清单均选 starflash_seat。只读核对 043 私有清单 80/80 和公开产物 9/9。
- 从 D4 工作树根执行下列命令。私有目录的 commands.txt 和日志保留路径与逐项参数。优化版 C11 -O2、短枚举 C99 -O2 和 C11 -O1 ASan + UBSan（关闭泄漏检测）各通过 9 套回归与一套显示入口模拟。

```bash
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/048_seat_oled_host/selection.py > .local/experiments/048_seat_oled_host/selection.log 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/048_seat_oled_host/run.py > .local/experiments/048_seat_oled_host/build.log 2>&1
ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/048_seat_oled_host/panel.py > .local/experiments/048_seat_oled_host/panel-final.log 2>&1
```

仅用仓库源码可复跑[显示测试](../../../tests/test_seat_display.c)。

```bash
app=src/platform/ws63v102/starflash_seat
gcc -std=c11 -O2 -Wall -Wextra -Werror -Wformat=2 -Wconversion -Wpedantic -Wshadow \
    -DSF_SEAT_REAL -DSF_SEAT_OLED -Isrc/common -I"$app" \
    src/common/sf_seat_state.c src/common/sf_fsr_load.c "$app/seat_flow.c" \
    "$app/seat_display.c" tests/test_seat_display.c -o /tmp/starflash-seat-display-048
/tmp/starflash-seat-display-048
```

## 集成与实测边界

- `Seat_Manager_Task` 仍独占业务写入。四任务建立后创建 SeatDisplay，栈 4096 B，优先级 27。启动等待 200 ms，持 shared_lock 复制 published，解锁后读取 TCXO、渲染、写屏。每轮结束请求休眠 100 ms。帧日志只在有变更且写完后输出，ms 是快照复制后取时，seq 是快照序号。轮询可跳过短暂状态。
- [硬件依据](../../HARDWARE_BUDGET.md#oled-独立显示)和 [020](../020_oled_build/EXPERIMENT.md) 至 [022](../022_oled_serial/EXPERIMENT.md) 独立显示路径。复核 WS63V100 设备驱动开发指南第 23–25 页、i2c_master_demo.c、i2c.h、pinctrl.h、轮询驱动与 mconfig.h。I2C1 主机、V150、100 kHz、七位 0x3C，GPIO15 SDA、GPIO16 SCL，模式 2。SSD1306 第 28、30–31、34、37 页规定开关屏和页列寻址。每次写前读回复用，数据最多 8 B 加控制字。首帧关屏覆盖 1024 B 再开屏，随后逐页只写首末差异之间的列。
- 128×64 单色，首行 SEAT 01 和剩余秒数，双倍字号显示状态，下方依次为载荷、转换原因、操作提示。USER 表示短按。已签到等待按压、申请暂离等待松开、已经离开等待返回分别提示。未知载荷显示 UNKNOWN，倒计时向上取整，到零等待管理任务结算。离线隐藏计时。最后稳定样本满 1000 ms 时即使管理快照仍为 FREE，显示侧也呈现 OFFLINE、UNKNOWN、DATA_STALE，保留原业务快照。

## 验证结果

| 路径 | 结果 |
| --- | --- |
| 六态与计时 | 真实状态机驱动合成事件，检查启动、预约 30 s、签到、入座、暂离 20 s、返回、两类异常及确认、失效恢复、到期时载荷待定。覆盖 999/1000 ms 新鲜度和剩余 1/0 ms 边界 |
| 046 摘要回放 | 校验 046 私有原始串口 SHA-256 后提取复位后的 110 条管理摘要，按事件和载荷重建提示所需的签到、离开标志。另加启动画面和一次重复。每套配置均得到 84 帧、1409 次写调用、9304 B 像素数据。首帧共 141 次调用，重复启动画面零写入。模拟 GDDRAM 每轮逐页与完整渲染比对一致，检查总线参数、开屏顺序、列范围和锁外写入。摘要采样与顺序模拟无法给出板端帧率 |
| 故障隔离 | 每套配置逐一令 1409 个写位置返回失败，另测显示任务创建、优先级、两个引脚设置、总线初始化、复用变化、快照锁共 7 种故障。失败帧无成功日志，已初始化总线执行反初始化。每次再运行时钟回调、FSR 与管理任务，合成空载均从 OFFLINE 进入 FREE。显示任务遇错误停止，屏上可能保留旧画面或半帧，串口提示 serial only |
| 回归与目标检查 | D1、D2、FSR 判定与 040 回放、独立 GPIO、真实业务、模拟/真实/故障入口通过。GN 临时根目标验证 real_oled、real、fsr_fault、simulated 各 6、4、4、3 个 C 文件及宏，拒绝缺选和非法选项。沿用 043 Ninja 参数并指定当前头路径、I2C 依赖和各版宏，四模式通过目标 GCC 语法和依赖检查，拒绝 5 组非法宏。real_oled 六个对象通过 -nostdlib -r 可重定位链接，nm 可见唯一 starflash_seat_entry 注册和 display_task，SDK 与运行库符号待产品链接 |

入口模拟沿用 042 替身，跳过宿主机不适用的 unsigned long 宽度断言及平台头。初版替身限制了 GPIO10/13、复用异常误及 USER，随后替身宏替换出错。修正后完整复跑，过程日志保存在私有目录。用渲染器导出六态预览并检查标题、倒计时和最长提示。前五幅来自 046 的 seq 2、341、464、683、908，OFFLINE 由 seq 2 的时钟推进 1000 ms 合成。

未执行副本切换、hb build、下载、串口采集和实屏验证。后续需对照实际帧序号和业务日志，检查过渡混帧、FSR 采样断档、队列丢失、栈余量、UART1 复用、Q-013 和长时稳定性。停采故障版独立选用 fsr_fault。

## 私有证据

D4 工作树 `.local/experiments/048_seat_oled_host/` 和主工作树 `.local/backups/20261231-seat-oled/048_seat_oled_host/` 的 `sha256sum -c checksums.sha256` 分别通过 85/85。manifest.txt 保存绝对路径、字节数和 SHA-256。

| 相对路径 | 字节 | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 7155 | 208eac0d33a4997a729eb60bbe748367930cb79b00afc7d04fc1ca41c097df6a |
| build.log | 226582 | 4cf2f7b0550cf98e2571965804cfea2e28d34441a01ab09634d55994bdd5277e |
| selection.log | 709 | 8299025eb02a75aed7dc2996749fccb70fa8d66af26ef0d6df60eb697797aedf |
| panel-final.log | 19980086 | 2e0f32acb0fff185b6a185c3a2f2c766a1bc793465abbcf3e932ebd2bbe78f08 |
| display_opt | 21512 | fe953531eba95218b901f72a0688fa6ba8628bba47d27429cbb047c4f86104f8 |
| combined.o | 59520 | 0eb26156b2afdf446eb9b0be6559e796a22c4e7fd81dc2456b6ee53cebefe398 |
| six-states.png | 8133 | 25441a32ba53bd1e3da971a734b066d12738e80901b7b0f9347ce4b50309134f |
