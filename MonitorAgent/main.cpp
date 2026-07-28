#include <QCoreApplication>
#include <QDebug>

#include "appconfig.h"
#include "infomanage.h"
#include "monitoragent.h"

#include <cstring>

namespace
{
void copyString(char* destination, size_t destinationSize, const std::string& source)
{
    // 空目标缓冲区无法写入，直接返回避免越界访问。
    if (destinationSize == 0)
    {
        return;
    }

    // 先清零再复制，确保旧协议定长字符串始终以 '\0' 结尾。
    std::memset(destination, 0, destinationSize);
    std::strncpy(destination, source.c_str(), destinationSize - 1);
}

void populateLegacyNodeInfo(const AppConfig& config)
{
    // 将集中配置同步到历史协议结构，兼容原有二进制报文代码。
    IP_info.node_id = static_cast<unsigned char>(config.node.nodeId);
    IP_info.node_type = static_cast<unsigned char>(config.node.nodeType);
    IP_info.mode = static_cast<unsigned char>(config.node.mode);

    // 字符串字段使用定长安全复制，避免配置值过长覆盖相邻内存。
    copyString(IP_info.version, sizeof(IP_info.version), config.node.version);
    copyString(IP_info.local_ip, sizeof(IP_info.local_ip), config.node.localIp);
    copyString(IP_info.ground_ip, sizeof(IP_info.ground_ip), config.node.groundIp);
    copyString(IP_info.ground_ip2, sizeof(IP_info.ground_ip2), config.node.groundIp2);
    copyString(IP_info.jicheng_ip, sizeof(IP_info.jicheng_ip), config.node.jichengIp);
    copyString(IP_info.tinc_ip, sizeof(IP_info.tinc_ip), config.node.tincIp);

    // 默认经纬度只在配置存在时写入，保留未配置节点的零值语义。
    if (config.defaultLocations.count(27) > 0)
    {
        IP_info.lon_27 = config.defaultLocations.at(27).longitude;
        IP_info.lat_27 = config.defaultLocations.at(27).latitude;
    }
    if (config.defaultLocations.count(28) > 0)
    {
        IP_info.lon_28 = config.defaultLocations.at(28).longitude;
        IP_info.lat_28 = config.defaultLocations.at(28).latitude;
    }
    if (config.defaultLocations.count(29) > 0)
    {
        IP_info.lon_29 = config.defaultLocations.at(29).longitude;
        IP_info.lat_29 = config.defaultLocations.at(29).latitude;
    }
}
}

int main(int argc, char* argv[])
{
    // 无界面后台程序使用 QCoreApplication 提供事件循环和 Qt 网络能力。
    QCoreApplication application(argc, argv);

    // 命令行第一个参数优先作为配置路径，未提供时使用默认配置路径。
    const std::string configPath = argc > 1
        ? argv[1]
        : AppConfig().paths.configFile;

    // 启动阶段必须成功加载配置，否则端口、路径和节点身份都不可信。
    std::string errorMessage;
    if (!loadAppConfig(configPath, gAppConfig, &errorMessage))
    {
        qCritical() << QString::fromStdString(errorMessage);
        return 1;
    }

    // 历史全局结构仍被协议层使用，因此启动前统一填充一次。
    populateLegacyNodeInfo(gAppConfig);

    // Agent 绑定端口失败时直接退出，避免后台进程处于半可用状态。
    MonitorAgent agent(gAppConfig);
    if (!agent.start())
    {
        return 2;
    }

    // Qt 事件循环负责驱动 UDP、HTTP 和周期定时上报。
    return application.exec();
}
