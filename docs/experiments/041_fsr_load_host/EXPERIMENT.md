# 实验 041 · FSR 数字载荷判定与手按记录回放

2026-12-30 23:08:27–23:08:31（UTC+8，最终运行）。按 D-032 在 WSL 主机验证[判定模块](../../../src/common/sf_fsr_load.c)、[公开测试](../../../tests/test_fsr_load.c)及 D1 消费逻辑。目标 HH-D01，单片裸露 FSR，GPIO10 内部上拉、低有效。实板数据来自 [040](../040_fsr_gpio_press/EXPERIMENT.md) 的 `SF-D3-GPIO-01 FSR_DIGITAL`。本次未板测新算法。

## 输入与复现

- `feat/fsr-load-sensing`，HEAD `4aeea4f07009291d82cd3d6feb58e432bfcf78ed`。040 的 8 份文档已在暂存区，运行时 D3.3 的两个源码文件、测试和 CSV 为未跟踪文件。WSL2 Linux 6.6.87.2、Python 3.10.12、GCC 11.4.0。SDK 副本 nearlink_dk_3863、liteos_m、sdkv102 1.10.102、ws63-liteos-app，RISC-V GCC 7.3.0 ver105.010。
- D3 根运行 `python3 .local/experiments/041_fsr_load_host/extract.py`，从已校验的 040 原始串口和提示事件提取[脱敏 CSV](../../../tests/data/fsr_gpio_040.csv)。文件按复位编号保留轮询号、板端相对毫秒、电平、同值持续时间、累计跳变、累计断档和提示阶段。排除首次复位前旧输出及其他串口内容。提示按字节偏移关联，仅描述操作窗口。回放前重新提取逐字节比对通过。
- 完整运行命令为 `ASAN_OPTIONS=detect_leaks=0 python3 -u .local/experiments/041_fsr_load_host/run.py > .local/experiments/041_fsr_load_host/build.log 2>&1`。初跑通过后补充单跳变区间和非均匀采样断言，初版日志另存 `first-pass.log`。脚本及每条编译、执行命令留在私有目录。仅使用仓库文件复跑核心测试时，从 D3 工作树根执行以下命令。

```bash
gcc -std=c11 -O2 -Wall -Wextra -Werror -Wformat=2 -Wconversion -Wpedantic -Wshadow -Isrc/common \
    src/common/sf_seat_state.c src/common/sf_fsr_load.c tests/test_fsr_load.c -o /tmp/starflash-fsr-host
/tmp/starflash-fsr-host
```

## 实测报告回放

040 的串口只在状态变化、断档或约每秒打印。按两段启动分别处理 75、22 条报告。用 `sf_fsr_classify(raw, run_ms)` 直接检查每条记录上的连续证据。仅当相邻报告的 `edges` 恰好加 1 且 `gaps=0` 时，用两次 `ms - run_ms` 之差核算上一个电平段长度。跳变超过一次时不推算缺失电平。不把秒级打印间隔传给逐次采样接口。

| 证据 | 结果 |
| --- | --- |
| 全部 97 条报告 | 按两段重置历史，核对 14 个首次或变化的有效分类点，含首段初始空载、第二段初始带载 |
| 23 个可确定完整时长的电平段 | 4 段短低（100、160、220、340 ms）与 3 段短高（60、60、80 ms）均未达到门限。其余 16 段达到对应门限 |
| 三轮手按和独立复验 | 3481、3440、10421、4441 ms 四段低电平均保留，后续高电平均可确认 EMPTY |
| 轻压与准备复位 | 短暂松动未形成新的 EMPTY。存在多跳变区间，逐次采样活性与真实手指动作无法从这些报告重建 |

按下取 400 ms，比点按窗口最长 340 ms 多 60 ms。松开取 160 ms，是已见短高上限 80 ms 的两倍。两者均为手按演示试验值。完整区间的结束点已切换电平，用区间长度检查短脉冲的持续时间上界。报告首次满足条件的打印时间可能比实际确认晚近 1 秒。回放结果支持这些片段的分类，不能由此估算现场准确率或物理延迟。

## 合成逐次采样和回归

| 检查 | 结果 |
| --- | --- |
| 判定边界和短脉冲 | 399/400、159/160 ms，带载启动，三段合成点按、持续按住、60/80 ms 减载、持续交替到 1000 ms 失效通过 |
| 时序与恢复 | 最近样本 80/81 ms、重复、倒序、未来、陈旧、低 32 位跨界、64 位极值与回退、非法读数、反复断档及长停恢复通过 |
| 主机直送 D1 | 每 20 ms 读取，D1 两次确认。启动 180 ms 转 FREE，200 ms 开始未经授权按压，620 ms 转 ABNORMAL。701 ms 检出断档转 OFFLINE，901 ms 重新稳定后恢复异常上下文，停采后 1901 ms 的 TICK 触发过期 |
| 回归 | 每套配置均通过 D1 11 组、D2 8 组、[032](../032_seat_flow/EXPERIMENT.md) 的 14 个入口用例及 [036](../036_fsr_gpio_host/EXPERIMENT.md) 的独立 GPIO 任务模拟 |

三套配置为 C11 -O2、C99 -O2 -fshort-enums、C11 -O1 ASan + UBSan（关闭泄漏检查）。均返回 0，未见编译警告或消毒器报告。复用 [037](../037_fsr_gpio_build/EXPERIMENT.md) Ninja 编译参数执行目标 GCC `-fsyntax-only` 和 `-M`，工程头来自 D3，系统头来自 sdkv102。未执行 hb build、烧录或真实业务联调。胶片开路与松手、短路与按下仅凭电平均无法区分。板端时序及 Q-013 留待实测。

## 私有归档

D3 工作树 `.local/experiments/041_fsr_load_host/`、主工作树 `.local/backups/20261230-fsr-gpio/041_fsr_load_host/` 各通过 39/39 校验。`manifest.txt` 保留绝对路径、字节数与哈希。两份 `checksums.sha256` 的 SHA-256 均为 `d73ce7ec2e5341a40654a4589e50f996831c15f4b40b5d2b85eeecb04e2b269d`。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| build.log | 61505 | 01ca2d9efc32cf697003b5be2e41dc89501e5054f57a5e8288729049be5c866b |
| deps.txt | 1103 | 0a22d7db2a023923cc2ba36223427fd9530d0e6149c9bd6b26df25f046fd0bf8 |
| extract.py | 921 | 7f2362a0a201e86dfe8bfaa730372c64bf47102002500fd3d0588c4e8b198a5d |
| fsr_opt | 29464 | bd272bb0908072c76d02a6e2ecf3ae3d31039c78cf0df642abf792f72f917f17 |
| fsr_san | 134136 | 8459dd4e4fadf495518c5e38645eac0fad1de41279b14f4d891e7108f5d87c36 |
| fsr_short | 29424 | ffafbe712035593b2e1763e7d1c74ba526a94555e243220cb76a658286752d21 |
| run.py | 3609 | af4cd404a95909b0aa3d2c5e46c445c1e9aad87aa1d5c997c2ba228ee93f8228 |
| source/src/common/sf_fsr_load.c | 2463 | c86f1babd97f5475d3a9dd2ebf486b74f9421500028ef131ab072d19846675c7 |
| source/src/common/sf_fsr_load.h | 1597 | fb8e31a63f9ba00616d74a5ac0e5a4c147087af3fd5e32f65bcceca54976b815 |
| source/tests/data/fsr_gpio_040.csv | 3204 | 39494cad80f8978ff5747beff6d468028d37008780962fa62f4c123fe75439ac |
| source/tests/test_fsr_load.c | 11791 | 088966fd4bae2a5fc1fa1798e08b3d6545d04ef39260d408230abcbc4ce4e186 |
