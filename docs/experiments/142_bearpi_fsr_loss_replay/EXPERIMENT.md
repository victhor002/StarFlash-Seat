# 实验 142 · 135 首条健康记录的时序回放

2026-12-31 22:57:29–22:57:30，UTC+8，WSL2，feat/seat-sle-dual-board，HEAD 532c4b6f7290067085858950b77804db071a1375。已追加 139–141 总表和三份未跟踪记录，暂存区空。主机使用 GCC 11.4.0、Python 3.10.12，取 BearPi-Pico H3863 RevA01 的 [129](../129_bearpi_fsr_sle_build/EXPERIMENT.md) 隔离 sdkv102 1.10.102 头文件、SF_FSR_SLE 选版和 [135](../135_bearpi_fsr_sle_continuous/EXPERIMENT.md) 的 COM7.raw。主机离线回放，无硬件操作。

## 方法

工作树根运行 bash .local/experiments/142_bearpi_fsr_loss_replay/command.txt，由 python3 -u 执行同目录 replay.py。对照 129 的 source 逐字节核对 bearpi_fsr.c/.h、sf_fsr_load.c/.h、sf_event.h。复用 tests/bearpi/test_fsr.c 的 OSAL 桩，直接调用 observe 和实际判定模块。gcc -std=c11 -O2 -Wall -Wextra -Werror -Wformat=2 -DCHIP_WS63=1 -DCHIP=1 -DSF_FSR_SLE，完整头文件路径和命令见私有 build.log。

135 第一条完整 B 批从 seq=1481 开始。第一条 H 在板时 31249 ms，seq=hi=1528，lo=err=sim=0，lost=1，EMPTY，last=31249。在本次启动的单生产者 FIFO 顺序和无回绕条件下，计数与序号吻合，未见漏号、低样本、读错或注入。持续高不会反复切换候选。lost 只在进入 LOST 时递增，无法指示具体触发分支或持续时长。

用**合成**全高序号 1–1480 补足未观测前缀，末时刻 30279 ms。其后接入五个完整实测批次还原的 1481–1530 样本时刻，后段假设即时消费。每组检查五行 B 和首条实测 H 的全部字段。时间单位 ms。

| 合成条件 | 失效时刻和分支 | 重建起点 / 确认 EMPTY | H 中 lost |
| --- | --- | --- | ---: |
| 间隔最大 40，立即消费 | 无 | 初始 359 / 519 | 0 |
| 相邻间隔 120，到样时检查 | 4489 timing | 4509 / 4679 | 1 |
| 同一间隔，空读时已过 90 | 4459 expired | 4489 / 4659 | 1 |
| 间隔 40，消费延迟 50，上次有效样本已过 90 | 4459 timing | 4489 / 4659 | 1 |

四组断言通过，退出 0，无编译警告。对照组仅 lost 不同，其余三组与目标 H 和五个 B 批完全相同。可将 135 的历史失效缩小到时间有效性检查，现有证据无法唯一确定触发路径。以上时刻只描述合成前缀。135 的 142 条 H 无新增失效，[141](../141_sle_spaced_resets/EXPERIMENT.md) 四次复位后也未捕获失效。下次若再现，需保留从启动开始的 F、B、H 行及对应消费时间。

## 归档

.local/experiments/142_bearpi_fsr_loss_replay 与主树 .local/backups/20261231-seat-sle 同名目录各 20 项，均按清单复核。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| checksums.sha256 | 1578 | d4e71acc832d01b7843c1d2c08bba1435d35eb5a9e9bdb15a132bc325895ac43 |
| build.log | 3893 | 229027ea0721d39a1782f681d3a48042e77b0276d51a0f2e3cf23df1530bf6df |
| replay | 26376 | 8a5117ea6886cbed1f31acb770cf555e0395211bbc3ef4f18056063892d119fa |
| 135 COM7.raw（输入） | 101472 | cea6b7a2f64e1a9796c29c34bdd400f75a1ce726a2e48d85195caf56b148699a |
