# 实验 087 · 双端固定帧和回调主机模拟

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。GCC 11.4.0、Python 3.10.12。模拟 HH-D01 Client 与 BearPi-Pico H3863 RevA01 Server，使用 082 的 sdkv102 1.10.102 头文件。无设备操作。

## 方法

工作树根执行 `bash .local/experiments/087_sle_host/run.sh > .local/experiments/087_sle_host/run.log 2>&1`，退出 0。以下等价示例复跑优化版，输出路径另选。实际命令和快照保存在同编号私有目录，回归复用 082 的 regression.py。

~~~bash
app=src/platform/ws63v102/starflash_sle
sdk=.local/bearpi-082/sdkv102
for role in client server
do
    flag=
    if [ "$role" = server ]; then flag=-DTEST_SERVER; fi
    gcc -std=gnu11 -Wall -Wextra -Werror -O2 $flag -I"$app" -I"$sdk/include" \
        -I"$sdk/include/middleware/services/bts/sle" -I"$sdk/kernel/osal/include" \
        -I"$sdk/middleware/utils/app_init" -I"$sdk/include/driver" \
        tests/sle/test_link.c "$app/frame.c" -o "/tmp/d53-$role"
    "/tmp/d53-$role"
done
~~~

## 结果与限制

- [主机桩](../../../tests/sle/test_link.c) 两角色分别用 `-O2` 和 `-O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie` 通过。ASAN_OPTIONS=detect_leaks=0，UBSAN_OPTIONS=halt_on_error=1。4 次均 host PASS，无 sanitizer 报错。GN format --dry-run 通过。
- 长度、非法类型、通知全部 256 个序号、截断广播、错名与同名冲突、连接失败和超时、重复配对完成、动态句柄、通知早于读回与重复通知、断开后旧确认、已配对重连至发现、缺服务、描述符使能、栈应答与应用应答分支、回调缓冲覆盖、255→0 和毫秒回绕。主机预检曾因测试桩缺连接和发现头而报错，已补齐。协议栈、射频和真实时序待测。
- 5 套 `-O2` 回归通过，含 040 回放、显示、模拟流 8 组、真实模式合成输入和状态机 11 组。回退材料复查通过。原始 run.log 25619 B，SHA-256 `fef09d6e344a44aecc264cd56e6a94392ceb8af931c58d3c83c1286fef2c7921`。

| 同编号私有产物 | B | SHA-256 |
| --- | ---: | --- |
| client-optimized | 42016 | a578b7d279103def22a2add1632573cdbc3625baa25531aa255980d25180ec53 |
| server-optimized | 38200 | fa27142a128f1d72099a3eeb41cab4b3c42cc283a13ad3023583ead97033cfa7 |
| client-sanitized | 220392 | ce379ba6a6d8e1e9728ca40b04da64bf84b7025da09be0d57101cde9ebb16e6e |
| server-sanitized | 185880 | 5b99d15a1814f46848ff5b848eb3c4d0fb696a507baf4019651f68d97a057726 |
