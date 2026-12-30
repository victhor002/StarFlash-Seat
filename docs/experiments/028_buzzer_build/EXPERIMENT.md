# 实验 028 · HH-D01 独立 PWM 蜂鸣器构建与下载前核对

2026-12-30 18:15:02–18:15:41（UTC+8）。**SF-028-01 构建、封包检查及主机模拟通过。** 实板最近验证为 [SF-025-01](../027_led_serial/EXPERIMENT.md)。本次未执行改线、烧录、串口采集或现场发声验证。

## 目的和环境

验证 [SSL VER.A B1](../../HARDWARE_BUDGET.md#gpio10-与-ssl-蜂鸣器) 的一次有限 PWM 请求及关断路径能进入产品镜像。目标为 HH-D01，WS63 系列，标称 4 MB Flash。独立 [buzzer.c](../../../src/platform/ws63v102/starflash_buzzer/buzzer.c) 和同目录 BUILD.gn。GPIO10 模式 1、PWM2、组 1，避开 GPIO09 启动采样。无万用表。

- feat/gpio-led，HEAD `9ba7fb87aad1c0b6acaf09a5a6ae2d112202cba2`。11 份文档已有未暂存修改，023–027 记录、LED 及新蜂鸣器应用未跟踪，暂存区为空。主目录 docs/task-context 独立。
- WSL2 Ubuntu 22.04.5，Python 3.10.12，ohos-build 1.0.0，GN 2023 (d823fd85)，Ninja 1.12.0，CMake 3.22.1，Make 4.3，RISC-V GCC 7.3.0 ver105.010。nearlink_dk_3863、mini、liteos_m，sdkv102 1.10.102，ws63-liteos-app。
- 工作树根设 D=.local/experiments/028_buzzer_build。运行 python3 "$D/run.py" --check。首次预检对 014 的归档路径引用错误，修正为 020 下的 previous-014 后通过。核对 025 的 55 个输入输出及五版历史归档。运行 python3 "$D/run.py"，归档 025 后核对 14 份配置、五套源码和 GN、9 项产物共 33 项。按[切换说明](../../BASELINE_BUILD_PLAN.md#68-蜂鸣器应用切换)在 SDK 副本根执行 hb set -p nearlink_dk_3863、hb build，均退出 0。构建进程设 PYTHONFAULTHANDLER=1。
- 工作树根执行 python3 "$D/verify.py"、python3 "$D/verify-package.py"、python3 "$D/check-buzzer.py"，分别保存 verification.txt、package-check.txt、check-buzzer.txt。补充短音和低电平反汇编后重复 verify.py。通过 powershell.exe -NoProfile -NonInteractive -Command 加载 windows-command.txt 只读复核。首次 WSL 互操作 socket 受限，获准后执行成功。

## 构建和逻辑验证

1. build.log 第 103、130、614、617 行确认编译、归档、547/547 和成功。sdk-build.log 第 430、831、2020、2036 行确认 flashboot、loaderboot、liteos_app、packet success。flashboot.mem 为 20,109 字节。与 025 的产品 args.gn 仅两处时间值不同。
2. Ninja 参数下 GCC 依赖和语法检查通过。PWM、GPIO、PINCTRL、OSAL、TCXO 头及 619 个 SDK 编译单元来自 sdkv102。33 个产品库与 OHOS 中间库相同，链接其中 32 个，余 libmbedtls.a。核查 59 份配置、MAP、日志等，未见旧 SDK 或历史应用混入。ELF、BIN、签名 BIN 和全包含 028 标识，未见旧标识及原 OLED 位图。
3. MAP 第 38766–38770 行，唯一 app_run 槽 0x2304A4 来自 libstarflash_buzzer.a，ELF 指向 0x36F350。反汇编确认 007 调度锁、创建任务、设置优先级 24、释放句柄、解锁。栈 4096 字节。确认 PWM V151 时钟选位、组启停、恢复 GPIO 低及按通道 close 的调用顺序。具体依据见[驱动核对](../../WS63V102_SDK_AUDIT.md#53-pwm蜂鸣器和定时器)。
4. GCC 11.4.0 使用实际 SDK 驱动头和模拟接口，正常创建、创建失败、优先级失败、一次有限周期请求及 18 个故障分支检查通过。覆盖初始占用、配置失败、读回不符、复用变化、时钟异常、组和通道操作失败、停组失败、恢复失败和延时复查。故障时无自动重启短音。模拟检查调用和状态报告，未运行芯片 HAL 或测量声音。
5. 告警含 ccache 缺失、PRELOAD 默认 arm、GN 无效参数、依赖配置、cjson NOTICE 重复及其他源码 9 处隐式声明。SDK 含 Kconfig 默认值、NV 中间文件缺失、coap_net.c 跨初始化跳转和 18 次 new failed1.，最后一项含义待查。CONFIG_LFS_PARTITION_ID=51，Q-013 待实板核查。

## 下载前核对与恢复

候选仅为 SDK 副本根下的 `out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg`，1,380,884 字节，SHA-256 `4e9ca2cab193b29696ac1da544a9fb564c65f1aead2ad98c41113f1447612bc1`。头 CRC16 0xCCE7。按 sdkv102 tools/pkg/chip_packet/ws63/packet.py 第 278–282 行核对，长度、顺序、填充、载荷及写入参数与全包对应项一致。未独立验签。

| 镜像 | File Index | File Size | Burn Addr | Burn Size | Type |
| --- | ---: | ---: | ---: | ---: | ---: |
| root_loaderboot_sign.bin | 0x74 | 0x7AC0 | 0 | 0x200000 | 0 |
| ws63-liteos-app-sign.bin | 0x7B44 | 0x1496C0 | 0x230000 | 0x1496C0 | 1 |

- Type 0 加载 Loader，Type 1 应用至 0x3796C0 前。按 [normal 依据](../002_baseline_flash/FLASH_PREPARATION.md#normal-擦除范围的判断依据)向上取整到 4 KiB，估计覆盖映射 [0x230000, 0x37A000)、物理 [0x030000, 0x17A000)，较 025 多一个扇区，位于应用分区 0x20 的 [0x030000, 0x270000) 内。板上 Flash ID、实际分区和擦写范围未回读。
- 沿用 009 启动链。两项包不含根参数、分区表、SSB、主备 flashboot、NV 或 eFuse 镜像。全包前六项与 007、011、014、020、025 相同，涉及启动区及运行 NV [0x5FC000, 0x600000)，排除全包。应用未调用 NV 或 eFuse。系统链接 uapi_nv_init、uapi_efuse_init，运行期 NV 行为未测。
- 18:16:22 Windows 对 028 产品与归档、025、020、014、011、007 两项包大小和 SHA-256 复核 7/7。唯一 CH340K COM6 状态 OK，BurnTool 进程数 0。工具目录 5.0.39 的 EXE 为 1,854,632 字节，SHA-256 与 [026](../026_led_flash/EXPERIMENT.md) 相同，配置 BAUD=921600。当时现场界面、实际装包及接线待确认。
- 首选恢复为本地 028 目录 previous-025/ 下同产品路径的 [025 两项包](../025_led_build/artifacts.sha256)，1,378,644 字节，SHA-256 `534fc2fc083ef9511b109cf8f8aae0e39a8e4a8488892b48ff2216dfda2bb64f`。恢复时先断电还原 LED 接法。025 的末端少一个扇区，可能留下 028 尾部。恢复未实测，应用包无法恢复个性化 NV。
- D-019 至 D-022 已使用。构建结束时尚待本板本包一次手动 normal 授权。预定 BurnTool 5.0.39、WS63、COM6、921600、Auto burn 关、Auto disconnect 开。用户自行确认界面，直接留存工具回显和日志。禁止全片擦除、额外 NV 写入及 eFuse 操作。失败即停，重试或恢复另行授权。

后续用户已确认断电改线。D-023 已在 [029](../029_buzzer_flash/EXPERIMENT.md) 使用，实板结果见 [030](../030_buzzer_serial/EXPERIMENT.md)。

## 现场计划

1. 拔掉 USB 和其他电源，按[三线计划](../../HARDWARE_BUDGET.md#gpio10-与-ssl-蜂鸣器)核实两端后再上电。独立记录下载。下载后首次运行也可能触发短音，板子远离耳朵。持续响、发热或异常复位立即断电。
2. 下载成功、端口释放后单列实板实验。COM6、115200、8N1、无流控、DTR/RTS 关，只读留存原始字节、接收时间和偏移。两轮各短按一次 RST，第一轮正常后再进行第二轮。每轮一次 SF-028-01 ready，等待约 3 秒，api_hz=40000000、half_ticks=14815、cycles=324、repeat=0。预计约 2700 Hz、50%、120 ms。burst 应有 mux=1、started=1、held=1、stop=0x0、low=1、close=0x0。约 3 秒后 done 应有 clear=0x0、low=1、ok=1。
3. 每轮现场分别记录听到几声、是否立即停止及之后至少 5 秒是否安静，核对有无重复启动、PWM 错误、IRQ 56/57 注销提示及 Q-013。板端 ms 为软件窗口，low 为配置与寄存器复核。若要核实引脚频率、占空比及停止电平，可用兼容 3.3 V 的示波器或逻辑分析仪在 BEEP 对 GND 采样。无仪表时保留为未测。

## 证据

[九项产物清单](artifacts.sha256) 以 SDK 副本根为基准。原件在 .local/experiments/028_buzzer_build/，含 inputs-outputs.txt 的 64 项绝对路径、大小和哈希。除 previous-025 外另存 .local/backups/20261230-buzzer/028_buzzer_build/。两份 sha256sum -c checksums.sha256 各通过 64/64。

| 文件 | 字节 | SHA-256 |
| --- | ---: | --- |
| buzzer.c | 5289 | `b015e1a6e7647a2e711ae38e8bdc0729a4ed049323a65ded3422a95dcd972932` |
| BUILD.gn | 519 | `cf28a001a7c14cc83227febfa10f7f6e8366810f8ada70ed6edd05c6f1970f0b` |
| build.log | 77170 | `374b0a0572e3629050fde5ad0fc97fe31a91d7d473f7e18150f1241101112578` |
| product-build.log | 159468 | `fcbe82ab3eec0d810391786583f18ac7b1838aca4f1be56a2d7391e584826cc5` |
| sdk-build.log | 152456 | `66fcf6a94d780a26e2ff957fba03f64ddeeed851aa147a1c83c482722919a76f` |
| check-buzzer.txt | 280 | `5327f5068ea416c0c829549787198b3b86e0fa096d6c4005e40f29e2beecac09` |
| windows-check.txt | 709 | `10f0d575e419b04804dc3b3d4fc5cb1af7e6d39664f47822a9dd420daf0b3ea0` |
| inputs-outputs.txt | 11625 | `268c89029cff0d249e6eb93a5e442acd28c11fdff50e722ab934e558909c8a6d` |
| checksums.sha256 | 7216 | `ef8fc382f3daea3faf9c63e5ad7c868b9abc3c4a87b822821cd0cea76053a399` |
| libstarflash_buzzer.a | 9130 | `464b95982958e7eae50ba74ff6f750be178b98515c17d1f6689523dbe661d51d` |
| ws63-liteos-app.elf | 17425016 | `5d88b9a9c9f2210f3eb3ca001dd753b4feec3faf36748253ccbf16a8272aeb34` |
| ws63-liteos-app.map | 7967877 | `28aec2de447d7f5a5119e637b6d2c916dae6ddcd03e95a0779ca4f8889f7a325` |
| ws63-liteos-app.bin | 1348544 | `2cb0a46687ba1903dc603683c56ad7d660356eb6478116bb3758ed74863d04a1` |
| ws63-liteos-app-sign.bin | 1349312 | `f65441102542712e66e4fc6b66936499bcc6edcd7e9072a90e176d1ec71c7abe` |
| ws63-liteos-app_all.fwpkg | 1508072 | `3e5454beccf3b1a66d1689b11f30dd9b733f36ca87ff06f171cf19c1c24c3af4` |
| ws63-liteos-app_load_only.fwpkg | 1380884 | `4e9ca2cab193b29696ac1da544a9fb564c65f1aead2ad98c41113f1447612bc1` |
