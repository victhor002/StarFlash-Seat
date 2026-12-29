# 星闪联座（StarFlash Seat）项目指令

## 项目目标
本仓库用于开发「星闪联座」：基于 OpenHarmony 与 HiSilicon WS63 的星闪 SLE 多节点自习室/公共学习空间座位多源感知与协同管理系统。项目规划兼顾 OpenHarmony 课程大作业、后续嵌入式竞赛和本科毕业设计。

## 开始任何工作前
1. 使用中文与用户沟通，代码标识符按项目现有风格；技术名词保留英文/API 原名。
2. 先阅读 `docs/PROJECT_CONTEXT.md`、`docs/TECHNICAL_PLAN.md`、`docs/HARDWARE_BUDGET.md`、`docs/DECISIONS_AND_OPEN_QUESTIONS.md`。
3. 检查仓库现状、实际 SDK 版本、开发板型号和可用示例；不要假设仓库已经有特定代码或目录。
4. `references/` 中的三张图片是用户提供的套件说明书与班级选题表。需要核实硬件接口时，先检查这些图片及板卡原理图/官方文档。

## 事实与假设管理
- 用户明确确认的决策优先级最高。
- 用户提供的套件说明书照片用于识别套件组成；芯片寄存器、电气限制、SDK API 和连接能力以与实际 SDK/芯片版本匹配的海思官方资料为准。
- 文档中标注「待确认」「假设」「参考」的内容，不得在代码、论文或答辩材料中改写成已经验证的事实。
- WS63 SLE 连接数必须核对实际 SDK 配置：官方硬件文档描述默认最多 4 条 SLE link，可选 8 条且与 BLE 共享连接数。不要无条件声称 8 个独立 SLE 连接始终可用。
- 不要把 SLE 星形多连接示例与 SLE Mesh 混为一谈；先以已验证的官方示例和实际 SDK 能力为准。
- ADC 规格及输入范围以实际 WS63 文档为准；FSR 分压电路必须限制 ADC 输入在允许范围内，不能凭经验直接接线。

## 工程约束
- 现阶段额外硬件预算目标：人民币 100 元以内。
- 独立 WS63 主控板数量尚未确认。子功能板不等于独立 WS63 节点。双端 SLE 演示至少需要两个独立、兼容的 SLE 设备；优先借用第二块开发板，不要未经确认购买。
- 首版目标是「一个管理网关 + 一个座位检测节点」，先验证双端通信和传感器采集，再扩展多节点。
- 不要把手机、云服务、复杂 Web 前端、AI/机器学习或硬件自动化作为首版必需项。
- NFC 用于演示签到/座位绑定；不要收集或上传真实个人身份信息。可使用演示卡号或本地匿名映射。
- 压力传感器只能感知载荷，不能可靠地区分真人与书包；人体红外也不能单独证明有人/无人。必须使用多条件、时间窗口和不确定状态处理，禁止宣称百分之百准确识别真人占座。
- 通信中断的节点必须标记为 `OFFLINE` 或数据过期，不得把离线座位直接判为空闲。

## 软件设计原则
- 优先模块化：传感器采集、传感器处理、座位状态机、NFC、SLE 通信、显示与业务逻辑分离。
- 建议由 `Seat_Manager_Task` 作为座位状态的唯一写入者；其他任务通过消息队列提交事件，减少共享状态竞争。
- 互斥锁、信号量、消息队列和定时器必须服务于明确的并发/同步需求，不为展示课程知识而机械添加。
- 先复用实际 SDK 的官方 API 与样例；不要凭空编造函数名。改动前阅读相关头文件、示例和构建配置。
- 每个阶段完成后，记录构建命令、测试方法、实际结果和未解决问题。不得编造测试通过、测量数据或性能指标。
- 避免未经用户确认执行破坏性操作、覆盖用户文件、提交 Git、推送远端、下载不明二进制或修改系统级工具链配置。

## 任务执行方式
- 先进行只读检查并汇报仓库结构、SDK/工具链版本和关键未知项。
- 对影响架构或硬件采购的未知项，先列出验证方法；能通过仓库、板卡照片或官方文档确认的，先自行核验。
- 实施时一次完成一个明确阶段，不要擅自跳到下一个阶段。
- 结束时总结修改文件、运行过的命令、观察到的测试证据、限制与下一步。

## 项目资料索引
- `README.md`：如何使用这份 Codex 上下文包。
- `docs/PROJECT_CONTEXT.md`：项目完整背景和本次讨论结论。
- `docs/SESSION_HANDOFF.md`：本次讨论交接摘要。
- `docs/ENVIRONMENT_NOTES.md`：用户既往 OpenHarmony 开发环境线索（仅供核对，不代表当前环境）。
- `docs/TECHNICAL_PLAN.md`：系统架构、状态机、任务划分和通信协议草案。
- `docs/HARDWARE_BUDGET.md`：现有套件、候选采购清单和预算边界。
- `docs/ROADMAP.md`：课程大作业、竞赛、毕设的分阶段路线。
- `docs/DECISIONS_AND_OPEN_QUESTIONS.md`：已确定决策与待确认事项。
- `docs/REFERENCE_SOURCES.md`：海思与 OpenAI Codex 官方参考资料。
- `docs/CODEX_FIRST_PROMPT.md`：导入项目后首次发给 Codex 的提示词。

## Git Version Management

按 GitHub Public 仓库审查。检查实际跟踪状态及待提交内容，尤其是实验日志、绝对路径、板卡照片和固件内嵌信息。凭据、个人信息、未经授权的 SDK、课程原件、固件和工具均留在 Git 外。原始证据本地保存，公开材料使用经审查的摘要或脱敏副本。

Before modifying project files, read:

- `docs/PROJECT_VERSIONING.md`

Follow its Git workflow and file management rules.

### Before Starting a Task

- Check the current branch.
- Check `git status`.
- Check whether the working tree contains uncommitted changes.
- Preserve all existing user changes.
- Do not overwrite, discard, reset or mix unrelated changes into the current task.
- If existing changes may conflict with the task, report the situation and ask the user before proceeding.

### During Development

- Keep changes focused on the current task or Phase.
- Do not modify unrelated files.
- Do not add SDK directories, build outputs, firmware binaries, caches, temporary files or unrelated reference materials to Git unless explicitly required.
- Keep source code, project documentation, configuration files and meaningful experiment records under version control.
- Follow `.gitignore` rules, but ensure that important experiment records are not accidentally excluded.
- Never report unverified hardware behavior as successful.
- Keep build, flashing, runtime and hardware test results distinct.

### After Completing a Task

- Report modified, added and deleted files.
- Report test and build results, including failures and unverified items.
- Review `git status`.
- Review `git diff` and `git diff --cached`.
- Inspect relevant untracked files.
- Run `git diff --check`.
- Identify generated artifacts or files that should remain untracked.
- Provide a suggested commit message when appropriate.

### After Completing a Phase

Perform a complete Git review:

- Confirm that all intended source files, configuration files and documentation are accounted for.
- Confirm that experiment records accurately reflect the actual results.
- Confirm that no unrelated or generated files are accidentally included.
- Report whether the Phase is ready for a Git commit.
- Provide a suggested commit message.
- Wait for explicit user authorization before committing.

A Phase may contain multiple logically independent commits. Do not force unrelated changes into a single commit.

### Git Safety

Do not execute the following operations without explicit user authorization:

- `git commit`
- `git push`
- `git reset`
- `git clean`
- Force push
- Branch deletion
- History rewriting
- Any operation that discards or overwrites existing user changes

Never use destructive Git commands as an automatic cleanup or troubleshooting step.

The user is responsible for authorizing commits and pushes. Your responsibility is to inspect changes, preserve repository integrity and provide clear Git operation recommendations.

## 实验记录与证据管理规范
- 每次正式构建、烧录、串口启动或硬件外设测试都必须在 `docs/experiments/<编号>_<名称>/` 建立独立实验目录。
- 实验目录至少包含 `EXPERIMENT.md`。涉及构建时必须保存真实终端输出到 `build.log`，涉及烧录时必须保存烧录工具版本、参数和工具日志，涉及串口验证时必须保存原始串口日志。
- `EXPERIMENT.md` 必须记录实验目的、日期、工作区 Git 状态、硬件与板卡型号、SDK 与工具链版本、实际命令、配置文件、产物路径、文件大小、SHA-256、测试方法、实际结果、警告与未解决问题。
- 只能记录实际观察到的结果。构建成功不得表述为烧录成功，烧录成功不得表述为硬件功能验证成功。未执行的步骤必须明确标记为“未执行”或“未验证”。
- 每个正式实验完成后更新 `docs/EXPERIMENT_LOG.md`，写入实验编号、日期、目标、结果、证据文件路径和限制。
- 原始日志、绝对路径和原始清单保存在 `.local/experiments/<编号>_<名称>/`。公开实验文档用相对路径，记录大小、SHA-256 和脱敏方式。
- 不得编造构建、烧录、串口、传感器读数、性能指标或测试通过结论。
- SDK 构建产物、固件二进制、缓存和临时文件默认不纳入 Git。
- 按 `docs/PROJECT_VERSIONING.md` 第 10 节审查公开摘要或 `*.public.txt`。提交前从仓库根执行 `python3 tools/check_public_files.py --staged`，并人工核对暂存差异。
