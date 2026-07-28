# 任务计划：Qt 无界面后台监控 Agent 跨平台改造

## 目标

将当前偏 Linux/POSIX/libhv 的 `monitorAgent` 改造为基于 Qt 的无界面后台监控 Agent，使主干代码能够在 Ubuntu 和 Windows 下使用同一套 Qt/CMake 工程编译运行。

## 阶段

- [x] 阶段 1：确认需求为无界面后台 Agent
- [x] 阶段 2：检查当前 Qt 工具链和既有主干结构
- [ ] 阶段 3：将文档、计划和进度记录统一改为中文
- [x] 阶段 4：新增 qmake 工程，使用 Qt Core、Qt Network、Qt Sql
- [x] 阶段 5：保留并完善集中配置模块，兼容现有 `key=value` 配置文件
- [x] 阶段 6：新增 Qt 后台 Agent 主类，替换 POSIX UDP、libhv UDP/HTTP、sleep 定时逻辑
- [x] 阶段 7：清理跨平台编译问题，包括 packed 宏、头文件依赖和 Linux 专用 include
- [x] 阶段 8：运行配置测试和 Qt MinGW 构建验证
- [x] 阶段 9：进一步整理注释、线程安全和内存安全
- [x] 阶段 10：更新项目主干代码说明文档

## 设计决策

- 程序入口使用 `QCoreApplication`，不引入 Qt Widgets 或 Qt Quick。
- Windows 构建使用 Qt MinGW kit，不使用 MSVC。
- 网络使用 `QUdpSocket` 和 `QNetworkAccessManager`。
- 周期任务使用 `QTimer`。
- ADS-B 查询优先使用 `QtSql` 的 SQLite 驱动。
- 继续兼容现有 `attrs_all1.txt` 的 `key=value` 配置格式。
- 保留二进制协议结构体字段名，不做协议字段大规模改名。
- 新增/更新的所有文档均使用中文。

## 风险与处理

| 风险 | 处理方式 |
| --- | --- |
| 当前 Windows 沙箱访问 Visual Studio SDK 受限 | 优先用 qmake/Qt CMake 能力检查，最终验证时如被权限阻断则记录原因 |
| 原代码依赖 libhv 和 POSIX socket | 用 Qt Network 替换主干运行路径 |
| `__attribute__((packed))` 在 MSVC 下不可用 | 引入跨平台 packed 宏或仅依赖 `#pragma pack` |
| 原 `main.cpp` 职责过重 | 新增 `MonitorAgent` 类承接运行逻辑，`main.cpp` 只做启动 |
| 原配置和文档混有英文 | 统一改为中文，配置键名保留机器可读英文 |

