# 测试项目模板

当工程没有测试项目，而当前任务新增了功能时，优先基于现成模板接入 `Qt Test`。

## 选择模板

- `CMake` 工程：使用 `assets/cmake-qttest-template/`
- `qmake` 工程：使用 `assets/qmake-qttest-template/`

## 模板内容

- 最小可运行测试入口
- 一个基础的 `QObject` 测试类
- `initTestCase` / `cleanupTestCase`
- 示例断言
- `QSignalSpy` 用法示例
- 一个 `QAbstractTableModel` + `QTableView` 场景测试样例：`assets/modelview-qttest-sample/tst_model_view_feature.cpp`
- 一个 `QDialog` / `QMainWindow` 关闭流程与资源释放测试样例：`assets/window-close-qttest-sample/tst_window_close_behavior.cpp`
- 一个窗口关闭阶段异步回调安全样例：`assets/window-async-close-qttest-sample/tst_async_close_safety.cpp`

## 占位符

模板里会出现这些占位符，接入时替换为真实值：

- `{{TEST_TARGET}}`：测试目标名
- `{{SRC_UNDER_TEST}}`：被测源文件
- `{{HEADER_UNDER_TEST}}`：被测头文件
- `{{CLASS_UNDER_TEST}}`：被测类名

## 接入要求

- 复用项目当前工具链，不要为了测试切换到另一套构建系统。
- 若被测对象依赖 `QWidget`，测试中创建控件前确认测试进程具备 GUI 环境。
- 若行为依赖事件循环，使用 `QTRY_VERIFY`、`QTRY_COMPARE` 或 `QSignalSpy::wait`，不要硬编码 `sleep`。
- 若对象由父对象托管，测试里保持与生产代码一致的所有权模型，避免人为制造误报。

## 典型测试点

- 默认状态与构造结果
- 公开槽函数、副作用与状态变化
- 信号是否按预期发出，参数是否正确
- 边界输入、空值、重复调用
- 对话框或页面关闭时是否正确清理对象和连接
- Model/View 场景下的 `rowCount`、`columnCount`、`data`、`index`、`modelReset`、`layoutChanged` 和视图绑定行为
- `QDialog::accept()` / `reject()` / `close()`、`QMainWindow::close()` 是否触发预期状态变化与销毁时机
- 窗口关闭时是否正确停止 `QTimer`、延迟回调或其他异步事件源

## Model/View 样例使用

当改动涉及 `QAbstractItemModel`、`QAbstractTableModel`、`QTableView` 或自定义委托时，优先参考：

- `assets/modelview-qttest-sample/tst_model_view_feature.cpp`

该样例覆盖：

- 行列数量断言
- `data()` 结果断言
- `QTableView` 绑定模型后的基础可用性检查
- `modelReset` 信号监听
- 避免在测试里依赖硬编码延时

## 窗口关闭样例使用

当改动涉及 `QDialog`、`QMainWindow`、关闭事件、资源释放或关闭后回调时，优先参考：

- `assets/window-close-qttest-sample/tst_window_close_behavior.cpp`

该样例覆盖：

- `accept()`、`reject()` 对结果码的影响
- `close()` 后窗口隐藏与关闭流程
- `Qt::WA_DeleteOnClose` 下的对象销毁验证
- `destroyed` 信号监听
- 使用事件循环等待销毁完成，而不是硬编码 `sleep`

## 异步关闭安全样例使用

当问题发生在窗口关闭后、`deleteLater()` 之后或延迟回调触发阶段，优先参考：

- `assets/window-async-close-qttest-sample/tst_async_close_safety.cpp`

该样例覆盖：

- 关闭时主动停止定时器
- 关闭后不再处理延迟回调
- 使用 `QPointer` 观察对象是否已失效
- 使用 `QTRY_VERIFY` 等待事件队列处理完成
