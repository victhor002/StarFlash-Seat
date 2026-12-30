# 星闪联座（StarFlash Seat）项目指令

## 项目目标
「星闪联座」课程作业 1 月 9 日提交并答辩，排期见 `docs/ROADMAP.md`。优先交付可编译、烧录、运行和演示的单板闭环。双端 SLE 为后续实测目标，课程验收不依赖第二块板。

## 开始任何工作前
1. 使用中文与用户沟通，代码标识符按项目现有风格；技术名词保留英文/API 原名。
2. 先阅读 README、`docs/PROJECT_CONTEXT.md`、`docs/TECHNICAL_PLAN.md`、`docs/HARDWARE_BUDGET.md`、`docs/DECISIONS_AND_OPEN_QUESTIONS.md` 和 `docs/ROADMAP.md`。核对 `.gitignore`、资料索引、课程规格、实施计划、SDK 审计、实验总表及本阶段相关文档与证据。
3. 用 `pwd`、`git rev-parse --show-toplevel`、`git branch --show-current`、`git rev-parse HEAD`、`git log -5 --oneline`、`git status --short` 和暂存、未暂存 diff 核对工作区。检查实际 SDK、板卡和可用示例。
4. 本地 `references/说明书/` 含两张说明书和一张开发板照片。按 `references/INDEX.md` 核对照片、实物丝印、原理图和匹配的手册。照片含个人信息，仅限本地核对。
5. Windows Codex 与 WSL2 CLI 共享同一仓库。每次只由一个入口主导修改，另一入口仅执行明确分配的检查、构建或测试。以路线图和实验记录判断当前阶段。

## 事实与假设管理
- 用户明确确认的决策优先级最高。
- 用户提供的套件说明书照片用于识别套件组成；芯片寄存器、电气限制、SDK API 和连接能力以与实际 SDK/芯片版本匹配的海思官方资料为准。
- 文档中标注「待确认」「假设」「参考」的内容，不得在代码、论文或答辩材料中改写成已经验证的事实。
- WS63 SLE 连接数必须核对实际 SDK 配置：官方硬件文档描述默认最多 4 条 SLE link，可选 8 条且与 BLE 共享连接数。不要无条件声称 8 个独立 SLE 连接始终可用。
- 不要把 SLE 星形多连接示例与 SLE Mesh 混为一谈；先以已验证的官方示例和实际 SDK 能力为准。
- ADC 规格及输入范围以实际 WS63 文档为准；FSR 分压电路必须限制 ADC 输入在允许范围内，不能凭经验直接接线。

## 工程约束
- 现阶段额外硬件预算目标：人民币 100 元以内。
- 当前有 1 块独立 WS63 主控，第二块暂时借不到。功能子板不计独立节点。先做单板，取得第二块兼容设备后实测一个管理网关与一个座位节点。采购需用户确认。
- 正式基线为 `device/soc/hisilicon/ws63v100/sdkv102`，宏 `1.10.102`，目标 `ws63-liteos-app`。核查源码、头文件、静态库来源与 MAP，防止混用 `sdk/`、`sdkv100/` 与 `sdkv102/`。实验 001 的旧 OLED 演示和适配库见构建结果复核。
- 在仓库 `src/platform/ws63v102/starflash_baseline/` 维护最小应用。先核对并同步副本 `applications/sample/wifi-iot/app/starflash_baseline/`，再在 `~/near_link_sdk_starflash` 根执行 `hb build`。原树 `~/near_link_sdk` 用于实验 001 对照。直接运行 sdkv102 的 `build.py` 会沿用已有产品库。
- 实验 005 已构建 `SF-005-01`，上板待验证。切换应用时按 `docs/BASELINE_BUILD_PLAN.md` 同步 GN 与 SDK 两处库清单，隔离产品输出和 SDK 中间库，复核入口、标识、包与哈希。
- 用户确认旧 OLED 演示程序无需保留。进入烧录前按准备稿核实板型、Flash、固件哈希、端口、启动区与 NV 影响、擦除范围和恢复方案。取得用户对具体覆盖范围的授权后再操作硬件。
- 不要把手机、云服务、复杂 Web 前端、AI/机器学习或硬件自动化作为首版必需项。
- 课程版以按键完成预约、签到和暂离。后续扩展 NFC 时先核实子板角色、对端和驱动。仅使用演示数据或本地匿名映射。
- 压力传感器只能感知载荷，不能可靠地区分真人与书包；人体红外也不能单独证明有人/无人。必须使用多条件、时间窗口和不确定状态处理，禁止宣称百分之百准确识别真人占座。
- 通信中断的节点必须标记为 `OFFLINE` 或数据过期，不得把离线座位直接判为空闲。

## 软件设计原则
- 优先模块化：传感器采集、传感器处理、座位状态机、NFC、SLE 通信、显示与业务逻辑分离。
- `Seat_Manager_Task` 是座位业务状态的唯一写入者。其他任务通过消息队列提交事件。按 sdkv102 `osal_msgqueue.h` 约束，软件定时器回调和中断中禁止读写 OSAL 队列，先安全唤醒任务，由任务投递。
- 课程鼓励结合实际需求使用 ADC、定时器、信号量、消息队列和互斥锁，五项不强制集齐。对采用的机制说明用途并保留证据。FSR402B 分压与 ADC 仍是项目核心目标。V154 手动采样实现返回 0，先核验自动扫描、单位与样本新鲜度。
- 先复用实际 SDK 的官方 API 与样例；不要凭空编造函数名。改动前阅读相关头文件、示例和构建配置。
- 每个阶段完成后，记录构建命令、测试方法、实际结果和未解决问题。不得编造测试通过、测量数据或性能指标。
- 避免未经用户确认执行破坏性操作、覆盖用户文件、提交 Git、推送远端、下载不明二进制或修改系统级工具链配置。

## 任务执行方式
- 先进行只读检查并汇报仓库结构、SDK/工具链版本和关键未知项。
- 对影响架构或硬件采购的未知项，先列出验证方法；能通过仓库、板卡照片或官方文档确认的，先自行核验。
- 实施时一次完成一个明确阶段，不要擅自跳到下一个阶段。
- 结束时总结修改文件、运行过的命令、观察到的测试证据、限制与下一步。

## 项目资料索引
- `README.md`、`docs/ROADMAP.md`：当前进度、阶段边界和下一步。
- `docs/COURSE_PROJECT_SPEC.md`、`docs/COURSE_IMPLEMENTATION_PLAN.md`：课程规格与实施顺序。
- `docs/WS63V102_SDK_AUDIT.md`、`docs/SDK_EXAMPLE_MAP.md`、`docs/REFERENCE_GUIDE.md`：SDK、示例及资料检索。
- `docs/BASELINE_BUILD_PLAN.md`、`docs/BASELINE_BUILD_RESULT.md`、`docs/EXPERIMENT_LOG.md`：构建与实验证据。
- `docs/experiments/002_baseline_flash/FLASH_PREPARATION.md`：Phase 3.2 准备稿。实际实验另记。
- `docs/SLE_DUAL_BOARD_TEST_PLAN.md`：有第二块板后的链路验证。
- `docs/PROJECT_CONTEXT.md`：项目完整背景和本次讨论结论。
- `docs/SESSION_HANDOFF.md`：早期选题讨论存档。
- `docs/ENVIRONMENT_NOTES.md`：当前工具链核验结果与早期开发环境线索。
- `docs/TECHNICAL_PLAN.md`：系统架构、状态机、任务划分和通信协议草案。
- `docs/HARDWARE_BUDGET.md`：现有套件、候选采购清单和预算边界。
- `docs/DECISIONS_AND_OPEN_QUESTIONS.md`：已确定决策与待确认事项。
- `docs/REFERENCE_SOURCES.md`：海思与 OpenAI Codex 官方参考资料。
- `docs/CODEX_FIRST_PROMPT.md`：只读接手和阶段工作提示词。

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
- 在“项目记录与 Git 状态”中，按实际改动、分支和远端给出用户可直接复制的完整 Git 命令，逐步说明用途。包含具体路径的 `git add --`、暂存差异与公开文件检查、带建议提交信息的 `git commit`、目标明确的 `git push` 和推送后核验。提供命令不代表授权执行，暂存、提交和推送均须用户明确授权。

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
