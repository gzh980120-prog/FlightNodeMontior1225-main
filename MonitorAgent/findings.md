# 发现记录：Qt 跨平台改造

## 当前项目结构

- `CMakeLists.txt` 原本构建 `monitorAgent`，源文件包括 `main.cpp`、`src/infomanage.cpp`、`src/manageclass.cpp`、`src/implement.cpp`。
- `main.cpp` 同时承担配置读取、线程启动、UDP 收发、HTTP 控制、ADS-B 查询和定时上报，职责集中。
- `include/infomanage.h` 定义协议结构体和全局变量声明，是二进制协议边界，迁移时不应随意改字段名。
- `include/manageclass.h` 目前包含 POSIX socket 相关头文件，Windows 下不兼容。
- 本机检测到 Qt 5.12.12：`C:\Qt\Qt5.12.12\5.12.12\msvc2017_64\bin\qmake.exe`。

## 需要 Qt 化的点

- `socket`、`bind`、`recvfrom`、`close` 替换为 `QUdpSocket`。
- libhv `UdpClient` 替换为 `QUdpSocket`。
- libhv `HttpClient` 替换为 `QNetworkAccessManager`。
- `sleep` 和 libhv `setInterval` 替换为 `QTimer`。
- SQLite C API 可替换为 `QtSql`。
- 配置读取使用 Qt/标准 C++ 均可，当前保留集中配置模块，后续可用 Qt 类型承接。

## 配置化范围

- 配置文件路径。
- UDP 端口。
- 地面端地址。
- ADS-B 数据库路径。
- iperf 日志路径。
- 地面周期上报间隔。
- RF HTTP 超时时间和恢复延迟。
- 节点到电台 URL 映射。
- 默认经纬度。

## 已发现的原代码问题

- 配置文件打开失败后继续读取，可能空指针崩溃。
- 多处 `memset(&event, 0, sizeof(sizeof(Some_event)))` 只清零了错误长度。
- 周期发送位置时使用 `new location` 且未释放。
- `ManageClass` 构造函数未初始化 `m_flags_need_send_init_info`。
- `m_mapGGLinks.find()` 未命中时仍使用 `it->second`，存在非法迭代器访问风险。

