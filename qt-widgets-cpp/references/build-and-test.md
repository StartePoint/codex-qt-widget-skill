# 构建与测试

先识别项目构建系统：

- 新建工程：默认使用 `qmake`。
- `CMake` 项目：继续用 `cmake`。
- `qmake` 项目：继续用 `qmake`。

推荐验证方式：

- CMake 配置：`cmake -S . -B build`
- CMake 编译：`cmake --build build -j16`
- qmake 生成：`qmake`
- qmake 编译：`make -j16`

若需要新建测试项目，优先复用模板资源：

- `assets/cmake-qttest-template/`
- `assets/qmake-qttest-template/`

模板接入说明见 `references/test-project-templates.md`。

测试要求：

- 若工程已有测试，优先运行与改动最相关的测试。
- 若工程没有单元测试项目，而当前任务新增了功能，则新建一个测试项目并补对应测试。
- Qt 测试优先使用 `Qt Test`，测试新增逻辑、信号行为、边界条件和回归场景。

验证失败时：

- 保留失败现象与错误摘要。
- 说明是环境问题、依赖问题、编译错误还是测试失败。
- 明确哪些改动已验证，哪些仍未验证。

兼容性约束：

- 使用 Qt 5.14.2 可用 API。
- 保持现有工具链和项目结构，不混入另一套主流程。
