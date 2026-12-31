# 参考资料与来源

整理日期：2026-12-23。SDK 网站内容可能更新；开发时应使用与实际板卡、SDK 分支和 OpenHarmony 版本匹配的文档。

## 1. 用户提供的第一手资料

2026-12-31 核对本地 `references/开发板图片/`。[开发板图片速查](../references/INDEX.md#开发板图片速查)列出全部文件名、拍摄面和可辨认的丝印。

- 套件说明书两张 WebP 分别提供芯片参数与装箱清单、产品概述与各功能板规格。
- 18 张 JPG 覆盖 HH-D01、EXB 底板、OLED、SSL、DCL、FSR、面包板和套件组合照。`开发板.jpg` 的屏幕含个人信息，仅限本地核对。早期班级选题截图当前未在资料目录找到。

这些图片来自用户上传，不应当被替换为网络上相似产品的规格。

## 2. 海思 WS63 官方资料

- [WS63 官方产品页](https://www.hisilicon.com/cn/products/connectivity/short-range-iot/wifi-nearlink-ble/ws63)：芯片概览、CPU、Wi-Fi、SLE 和接口信息。
- [WS63 ADC 硬件规格](https://docs.hisilicon.com/projects/fbb_ws63/master/hardware-guide/datasheet/peripherals/ADC.html)：ADC 电气/硬件参数。
- [WS63 ADC API 参考](https://docs.hisilicon.com/projects/fbb_ws63/master/api-reference/driver/adc/adc.html)：12-bit、通道与 API 能力说明；注意 WS63 与 WS63E 的接口差异说明。
- [WS63 ADC 示例](https://docs.hisilicon.com/projects/fbb_ws63/master/samples/peripherals/adc/adc.html)：ADC 初始化、单次采样及例程。
- [SLE 示例总览](https://docs.hisilicon.com/projects/fbb_ws63/master/samples/connectivity/sle/overview/index.html)：SLE 通信模型和示例索引。
- [SLE 网关示例](https://docs.hisilicon.com/projects/fbb_ws63/master/samples/connectivity/sle/verticals/gateway.html)：多连接网关示例；页面描述普通 Client 与网关的连接数差异。
- [WS63 SDK 开发手册](https://docs.hisilicon.com/projects/fbb_ws63/master/guides/sdk-development/manual/index.html)：Device Discovery、Connection Manager、SSAP 等开发流程。
- [WS63 Wi-Fi/BLE/SLE 硬件说明](https://docs.hisilicon.com/projects/fbb_ws63/master/hardware-guide/datasheet/wifi-ble-sle/wifi-ble-sle.html)：SLE 连接数等硬件约束。该页面写明默认最多 4 条 SLE link，可选 8 条且与 BLE 共享连接数，必须按实际配置核实。

## 3. Codex 官方资料

- [Codex Prompting Guide](https://developers.openai.com/cookbook/examples/gpt-5/codex_prompting_guide)：Codex 指令、项目指令和工作方式说明。
- [Iterating Development Workflows with Codex](https://developers.openai.com/cookbook/examples/codex/iterating-development-workflows-with-codex)：官方建议使用 AGENTS.md、目标/计划文档和分阶段上下文记录。
- [Using Codex with your ChatGPT plan](https://help.openai.com/en/articles/11369540-using-codex-with-your-chatgpt-plan)：Codex CLI、IDE 扩展等入口说明。

## 4. 使用来源的规则

1. 先使用用户提供的板卡说明书确认套件构成。
2. 对 ADC 电压、电气安全、GPIO 复用、驱动 API、SLE 连接数等技术事实，以适配当前 SDK 的海思官方文档/头文件/样例为准。
3. 不要仅凭本文件中的概述直接写驱动；必须在实际工程中验证。
4. 对竞赛规则、年度赛题等时效信息，在报名或参赛前查阅当届官方通知。
