# 实验 089 · HH-D01 Central / Client 独立构建

2026-12-31，UTC+8，WSL2。`feat/seat-sle-dual-board`，HEAD `badaaec00250a67e9f9e6cb92eded3d357bb3eb4`。新增 D5.3 应用与测试，暂存区空。本次验证 `SF-D5-HH-CLIENT-01` 的选版、入口、链接、镜像和同板回退。HH-D01标称 4 MB，实物 JEDEC、实际分区及 NV 未回读。构建时未写板，串口与通信另验。

## 构建

[087 主机模拟](../087_sle_host/EXPERIMENT.md)通过。根目录执行 `python3 .local/d53/build.py client 089_sle_client`，19:22:18–19:22:51，退出 0。工作区 .local/d53 内先执行 `bash copy.sh`，从 069 开发副本按[基线计划](../../BASELINE_BUILD_PLAN.md)隔离 out、SDK output 和 OHOS 中间库，另复制独立原生 SDK。复现须用新目录。Python 3.10.12、CMake 3.22.1、Make 4.3、RISC-V GCC 7.3.0 ver105.010。WS63 / evb、LiteOS、sdkv102 1.10.102、ws63-liteos-app。

以 `.local/d53/hh` 为产品根，SDK 在 `device/soc/hisilicon/ws63v100/sdkv102`。向 `applications/sample/wifi-iot/app/starflash_sle` 同步 client.c、link.c、frame.c、两个项目头和 BUILD.gn。在上一级 BUILD.gn、SDK 的 build/config/target_config/ws63/config.py 和 libs_url/ws63/cmake/ohos.cmake 各替换一处 starflash_seat 为 starflash_sle。hb set 确认 nearlink_dk_3863 / liteos_m，549/549。 [应用源码](../../../src/platform/ws63v102/starflash_sle/)。在产品根执行如下命令。

~~~bash
compiler="$PWD/device/soc/hisilicon/ws63v100/sdkv102/tools/bin/compiler/riscv/cc_riscv32_musl_105/cc_riscv32_musl/bin"
export PATH="$compiler:$HOME/.local/bin:/usr/local/bin:/usr/bin:/bin"
export PYTHONDONTWRITEBYTECODE=1
hb set -p nearlink_dk_3863
hb build
~~~

## 静态核验

- 同编号 .local/experiments 下执行 `python3 audit.py > audit.txt`、`python3 verify-package.py > package-check.txt`、`python3 archive.py > archive.txt`。审计脚本初次把板标识变量复用于库类别，修正后两端重跑通过。保留原始 build.log、配置、源码、链接清单、MAP、反汇编所需 ELF 与产物副本。
- Flashboot、Loader 和应用成功。SDK 应用 619 条编译命令，616 份依赖，1351 个头文件，177 库，含 32 个产品库。33 个复制库同源。Ninja 导出命令后加 -MD 复编，三对象逐字节相同，依赖 47、9、45 项均在副本。应用 `-std=c99 -fshort-enums`。 `-Os -Wall -Wextra -Werror -march=rv32imfc -mabi=ilp32f`。DEBUG UART0 115200，沿用 069 动态绑定。未开启官方 BT 样例和点灯。AT、BT、Wi-Fi、雷达基础任务保留。
- MAP 加 ELF 和签名体交叉确认唯一 app_run 槽 0x2304A4 指向 0x36F788 的 `hh_client_entry`。SLE、SSAP 角色符号见[兼容性记录](../../D5_SLE_COMPATIBILITY.md#d53-双端构建核验)。无旧座位入口。objcopy 重建 unpatch 一致，签名体跨 0x300 头等于应用 BIN，头摘要字段为 SHA-256 加零填充，未独立验签。
- SDK 同 082 检索到 26 行 warning: 和 18 行 new failed1.，包括 Kconfig、libcoap、NV 辅助文件缺失及签名工具输出。产品日志另有 239 行 warning: 或 OHOS WARNING 匹配，含 ccache 缺失提示。单独导出 Ninja 命令时遇到 cjson NOTICE 重复规则，按 -w dupbuild=warn 取证。项目源未见编译告警。前后复跑 086 的 recheck.py，069 双份各 109 项、现用 96 项和 9 项产物，082 双份各 1324 项、SDK 与双归档各 39 项通过。

## 固件与下载边界

私有候选 `.local/experiments/089_sle_client/HH-D01_COM6_Client_089/HH-D01_089_SF-D5-HH-CLIENT-01_load_only.fwpkg`。WSL 和 Windows PowerShell 5.1.26100.10248 的 Get-FileHash 结果一致。WSL 沙箱首次互操作报 socket failed 1，切换已授权的 Windows 只读调用复核成功。工具与 085 同哈希。19:25:21 CH340K COM6 枚举 OK，拆装后重查。

BurnTool 5.0.39、WS63、COM6、921600、normal、Auto burn 关闭。仅用户操作。两项包 CRC16 0xCC47 和载荷通过。root_loaderboot_sign.bin 在包内 0x74，type 0，地址 0，长度 0x7AC0，Burn Size 0x200000，加载 RAM。ws63-liteos-app-sign.bin 在 0x7B44，type 1，地址 0x230000，长度与 Burn Size 均为 0x14AD80。16 个默认分区条目与 JSON 一致，应用物理 [0x030000,0x270000)。预计 4 KiB 对齐物理 [0x030000,0x17B000)，映射 [0x230000,0x37B000)。无独立启动区、分区表、NV 或 eFuse 写入项，实际扇区未测。失败即停，同板回退用 [069](../069_seat_slot_rebuild/EXPERIMENT.md)，未演练恢复写入。

清单以产品根为基准，sdkv102 表示上述 SDK 根。全包只作核对。

| 文件 | B | SHA-256 |
| --- | ---: | --- |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.elf | 17787672 | 93e9b9a81debc92458c5312094382a588f45c8eb79aa7c9b8c64f3ced942ad3c |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.map | 8015611 | 1a89f6171c82e0762ba131554a32fa7bb2fb4a22d9f38bfdbb5857767cbffb85 |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app.bin | 1354368 | c3cc9f7ae7fcc6c420365e770ddb62ee50b32f7d58fbfe924d032140169b612e |
| sdkv102/output/ws63/acore/ws63-liteos-app/ws63-liteos-app-sign.bin | 1355136 | 53dcc12452d965a243f3e89d8566c6351d3e5a2824ca5d172e17b23ee5d110ec |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1513896 | bba0bd103ec5a5e24093af1d291b272357a9307d7f3246bd157b69842079093d |
| sdkv102/output/ws63/fwpkg/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1386708 | df1e8890391ef74ab7454a1b7e2fc490faafe3a758c0c6a9b353f163dd8d1695 |
| sdkv102/output/ws63/acore/ws63-loaderboot/root_loaderboot_sign.bin | 31424 | 23d328f50dfb5573891f2737ba263b3d38f929121c3feed9cd84de043480d163 |
| sdkv102/output/ws63/acore/ws63-flashboot/flashboot.mem | 20109 | 1ae6c88836a3e7df7cd256c19abcfba4e99fb06ddfa87df6c05258ebde8435a7 |
| out/nearlink_dk_3863/nearlink_dk_3863/libs/libstarflash_sle.a | 59106 | d57e24c288675fe6c6ab27e7c6f4a11f41182c79380b54bb82636568be822bbd |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_all.fwpkg | 1513896 | bba0bd103ec5a5e24093af1d291b272357a9307d7f3246bd157b69842079093d |
| out/nearlink_dk_3863/nearlink_dk_3863/ws63-liteos-app/ws63-liteos-app_load_only.fwpkg | 1386708 | df1e8890391ef74ab7454a1b7e2fc490faafe3a758c0c6a9b353f163dd8d1695 |
