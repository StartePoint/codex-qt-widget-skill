# Codex Qt Skills

适用于 Codex 的 `Qt Widgets + C++` 专用 skill 集合。

当前仓库包含：

- `qt-widgets-cpp`

## qt-widgets-cpp

面向 `QWidget`、`QDialog`、`QMainWindow`、`.ui`、`.qrc`、`CMake`、`qmake`、`Qt Test` 的开发、调试、代码审查与测试辅助 skill。

适合这些场景：

- 修复 Qt Widgets 崩溃、界面异常、生命周期问题
- 在现有 Widgets 架构上新增功能
- 为新功能补 Qt Test
- 排查信号槽、线程、定时器、关闭流程相关问题
- 审查 C++/Qt Widgets 代码改动

核心约束包括：

- 默认保持 `Qt Widgets` 架构，不无故切到 `QML/Qt Quick`
- 优先做最小必要修改，先定位根因
- 新增界面组件、器件、对话框、窗口类时，默认同步生成配套 `.ui` 文件
- 使用 Qt `5.14.2` 可用 API
- 构造函数初始化优先写在函数体里
- 新增功能时，若项目没有测试项目，优先补测试项目并编写对应测试

## 安装

这个 skill 默认不会出现在官方 `find-skill` / curated 列表里，因为该列表通常只覆盖 `openai/skills` 中收录的 skill。

如果你是从个人 GitHub 仓库发布这个 skill，其他人仍然可以直接安装。

### 方式 1：按 GitHub 仓库路径安装

使用 Codex 自带的 `skill-installer`：

```bash
python3 ~/.codex/skills/.system/skill-installer/scripts/install-skill-from-github.py \
  --repo StartePoint/codex-qt-widget-skill \
  --path qt-widgets-cpp
```

### 方式 2：按 GitHub URL 安装

或者使用 GitHub URL：

```bash
python3 ~/.codex/skills/.system/skill-installer/scripts/install-skill-from-github.py \
  --url https://github.com/StartePoint/codex-qt-widget-skill/tree/main/qt-widgets-cpp
```

安装后重启 Codex。

### 关于 `find-skill`

- 如果你把它发布在个人仓库，默认不会被官方 `find-skill` 列表自动发现
- 但只要知道仓库地址，仍然可以正常安装和使用
- 如果未来希望它能直接出现在官方列表里，通常需要被收录到官方 skill 索引中

## 使用示例

```text
使用 qt-widgets-cpp，帮我修复这个 QDialog 关闭后偶发崩溃
```

```text
使用 qt-widgets-cpp，给这个 QWidget 页面新增一个设置面板，并生成配套 ui 文件和测试
```

```text
使用 qt-widgets-cpp，审查这次 Qt Widgets 改动，重点看生命周期和线程问题
```

## 仓库结构

```text
codex-qt-widget-skill/
├── README.md
└── qt-widgets-cpp/
    ├── SKILL.md
    ├── agents/
    ├── references/
    └── assets/
```
