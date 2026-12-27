# 第一次在本地 Codex 中使用的提示词

把下面整段发给已经在项目根目录打开的 Codex：

```text
你现在接手的项目叫「星闪联座」（StarFlash Seat）。请先阅读项目根目录的 AGENTS.md，以及 docs/PROJECT_CONTEXT.md、docs/TECHNICAL_PLAN.md、docs/HARDWARE_BUDGET.md、docs/ROADMAP.md、docs/DECISIONS_AND_OPEN_QUESTIONS.md 和 docs/REFERENCE_SOURCES.md。

我的目标是把它做成 OpenHarmony 课程大作业，并持续发展为嵌入式竞赛作品和本科毕业设计。当前额外硬件预算原则上不超过 100 元；独立 WS63 主控板数量尚未确认。首版目标是一个 WS63 SLE Central 管理网关 + 一个 WS63 SLE Server 座位检测节点；如果目前只有一块主控，先做单板 ADC/RTOS 和官方例程验证，不要假装已经实现双端 SLE。

现在只做 Phase 0 的只读检查，不要修改、创建、删除或覆盖任何源代码/配置文件。请完成：
1. 展示当前仓库目录结构，识别实际 OpenHarmony/WS63 SDK 版本、产品配置、工具链和构建入口；
2. 搜索现有 ADC、SLE Central、SLE Server/SSAP、I2C/NFC、OLED、定时器、信号量、互斥锁和消息队列的官方示例或项目代码；
3. 找出与实际 SDK 版本一致的 API、配置项和示例路径，不要凭记忆编造函数名；
4. 明确当前板卡数量、引脚映射、ADC 输入范围、SLE 连接配置中哪些信息尚无法从仓库确认；
5. 对照 docs/TECHNICAL_PLAN.md，指出方案与当前 SDK/工程可能存在的兼容性问题；
6. 给出下一步最小可行验证顺序，以及需要我补充的板卡照片、原理图或信息。

请将所有结论区分为「已从工程/官方文件确认」「推断」「待我确认」。本轮只读，不执行构建中可能修改输出目录的操作，不安装软件，不改系统环境，不采购硬件。最后给出你检查过的文件路径和证据。
```

## 之后每个阶段的通用提示词

```text
请先阅读 AGENTS.md 和 docs/ 中与本阶段相关的文件。当前只执行 ROADMAP.md 中的 [填写 Phase 与任务]。
先进行只读预检查，列出将修改的文件、计划、风险和验证方法；不要自动跨到下一阶段。实施时复用当前 SDK 的官方 API 和项目已有模式。完成后执行适当测试，并把实际命令、原始结果、修改文件、未解决问题更新到对应 docs 文档。不得编造构建成功或性能数据。
```
