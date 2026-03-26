---
name: qt-widgets-cpp
description: C++ 与 Qt Widgets 桌面程序开发、调试、重构约束和代码审查。用于处理 QWidget、QDialog、QMainWindow、Model/View、信号槽、.ui、.qrc、CMake、qmake、Qt Test 等相关任务，尤其适用于需要保持现有 Qt Widgets 架构、做最小必要修改、排查生命周期或线程问题、补充单元测试、修复界面与构建问题的场景。
---

# Qt Widgets Cpp

以 Qt Widgets 桌面项目的既有结构为中心工作。优先保持 `QWidget`/`QDialog`/`QMainWindow` 架构，先定位根因，再做最小必要修改。

## Quick Start

按下面顺序执行：

1. 阅读相关 `.h`、`.cpp`、`.ui`、资源文件和构建文件，确认现有信号槽、对象生命周期、UI 结构与构建入口。
2. 先判断问题属于界面结构、对象所有权、线程/异步、数据展示、构建系统还是测试缺失。
3. 在现有架构上做最小必要修改，优先复用已有控件、对话框、模型、委托和工具类。
4. 修改后优先执行与项目匹配的构建或测试命令；若无法执行，明确说明未验证范围。

需要详细约束时再读取：

- 编辑与实现细则：`references/editing-checklist.md`
- 构建、测试与验证：`references/build-and-test.md`
- 测试模板与接入方式：`references/test-project-templates.md`
- 常见 Qt 崩溃排查：`references/qt-crash-checklist.md`
- 信号槽、线程与生命周期专题：`references/signals-threads-lifecycle.md`
- `connect` / `deleteLater` / `moveToThread` 反例：`references/qt-object-antipatterns.md`
- 关闭流程与资源释放测试样例：`assets/window-close-qttest-sample/tst_window_close_behavior.cpp`
- 关闭阶段异步回调安全样例：`assets/window-async-close-qttest-sample/tst_async_close_safety.cpp`

## Core Rules

始终遵守这些规则：

- 默认使用中文回复；代码注释和提交说明优先使用中文，仅在项目既有规范要求英文时跟随项目规范。
- 保持 Qt Widgets 技术路线；不要无故切换到 QML 或 Qt Quick。
- 不要用屏蔽报错、吞异常、硬编码延时、重复刷新 UI 之类的方式规避问题。
- 不要手改自动生成文件，如 `ui_*.h`、`moc_*`、`qrc_*` 和构建目录产物，除非用户明确要求。
- 新增 Qt 类时检查是否需要 `Q_OBJECT`、`signals`、`slots`、事件重写或元对象能力。
- 生成新的界面组件、器件、对话框或窗口类时，默认同步生成并使用配套的 `.ui` 文件；除非用户明确要求纯代码界面，或项目现有模块明确不使用 `.ui`。
- 如果是新建工程，默认使用 `qmake`；如果是在现有工程上修改，则继续沿用该工程当前使用的构建系统，不要擅自切换。
- 构造函数初始化写在函数体里，不要改成初始化列表。
- 仅使用 Qt 5.14.2 可用的 API。

## Workflow Decision Tree

### Bug Fix

- 先复现并定位根因。
- 优先检查重复连接、悬空对象、父子对象关系、跨线程 UI 调用、定时器与网络回调时序。
- 涉及绘制、表格、树、列表、委托和复杂交互时，先保证行为正确，再考虑局部性能优化。

### Feature Work

- 先确认是否已有可复用的 `QWidget`、对话框、委托、模型或工具类。
- 新增界面类时，优先创建对应 `.ui` 文件并通过 `ui` 成员组织控件，而不是直接把界面结构硬编码在 `.cpp` 里。
- 布局优先使用 `.ui` 与布局管理器；除非项目本身大量使用绝对坐标，否则不要引入魔法数字强摆控件。
- 涉及字符串、路径和编码时，优先使用 `QString`、`QStringLiteral`、`QDir`、`QFileInfo`、`QStandardPaths` 等 Qt 原生 API。
- 涉及国际化时保留现有 `tr()` 结构。

### Review Or Refactor

- 先找行为回归风险，再看风格问题。
- 优先压缩无关重构，保持命名、目录结构、类拆分和代码风格一致。
- 头文件包含尽量精确；能前置声明时优先前置声明，但不要破坏编译。

## Validation

- 如果是现有工程，识别项目当前使用的是 `CMake` 还是 `qmake`，不要混用主流程；如果是新建工程，默认用 `qmake`。
- 编译时优先使用 16 核，例如 `cmake --build build -j16` 或 `make -j16`。
- 若工程没有单元测试项目，而当前任务新增了功能，则补一个单元测试项目并为新增功能编写对应测试。
- 若不能运行构建或测试，明确说明原因、影响范围和残余风险。

## References

- 读取 `references/editing-checklist.md` 以获取更细的 Qt Widgets 编辑约束、常见根因方向和实现提醒。
- 读取 `references/build-and-test.md` 以获取构建、Qt Test、验证和未验证说明的具体要求。
- 读取 `references/test-project-templates.md` 以选择 `CMake` 或 `qmake` 的 Qt Test 模板，并按占位符接入现有工程。
- 读取 `references/qt-crash-checklist.md` 以按症状排查崩溃、野指针、重复释放、跨线程 UI 更新和事件时序问题。
- 读取 `references/signals-threads-lifecycle.md` 以处理连接方式、对象销毁、线程归属、异步回调和 lambda 捕获生命周期问题。
- 读取 `references/qt-object-antipatterns.md` 以规避 `QObject::connect`、`deleteLater` 和 `moveToThread` 的高频误用。
- 读取 `assets/window-close-qttest-sample/tst_window_close_behavior.cpp` 以参考 `QDialog`、`QMainWindow` 的关闭流程、删除时机和 `destroyed` 监听测试。
- 读取 `assets/window-async-close-qttest-sample/tst_async_close_safety.cpp` 以参考窗口关闭时停止定时器、避免关闭后异步回调访问失效对象的测试方式。
