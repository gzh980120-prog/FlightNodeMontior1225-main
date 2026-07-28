#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <map>
#include <string>

struct NodeConfig
{
    // 节点身份与基础网络地址，直接影响协议身份和发送目标。
    int nodeId = 0;
    int nodeType = 0;
    int mode = 0;
    std::string version;
    std::string localIp;
    std::string groundIp;
    std::string groundIp2;
    std::string jichengIp;
    std::string tincIp;
};

struct PortConfig
{
    // 所有 UDP 端口集中配置，避免不同平台部署时修改源码常量。
    int topologyReceive = 19852;
    int forwardingSend = 19851;
    int tincSend = 19858;
    int tincReceive = 8083;
    int groundSend = 8082;
    int groundReceive = 19855;
    int secondaryGroundSend = 8082;
    int secondaryGroundReceive = 19854;
    int radioControlReceive = 19856;
};

struct PathConfig
{
    // 文件路径集中配置，Windows 与 Ubuntu 可使用各自的本地路径。
    std::string configFile = "../mAgent_drone/attrs_all1.txt";
    std::string adsbDatabase = "/home/TestProject/MsgTransmit/Obj/data.db";
    std::string iperfLog = "/home/kjuser/log.json";
};

struct TimingConfig
{
    // 周期和延迟参数集中配置，便于现场按网络状态调整。
    int groundReportIntervalMs = 2000;
    int flowTablePollIntervalMs = 1000;
    int rfHttpTimeoutMs = 5000;
    int rfRestoreDelaySeconds = 10;
};

struct FlowTableConfig
{
    std::string url = "http://127.0.0.1:18080/flow-table";
    std::string groundIp;
    int groundPort = 0;
};

struct GeoLocation
{
    // 默认位置仅保存经纬度，用于设备未上报有效位置时兜底。
    double longitude = 0.0;
    double latitude = 0.0;
};

struct AppConfig
{
    AppConfig();

    // 配置按职责拆分，业务代码只读取需要的配置子结构。
    NodeConfig node;
    PortConfig ports;
    PathConfig paths;
    TimingConfig timing;
    FlowTableConfig flowTable;
    std::map<int, int> nodeRadioMap;
    std::map<int, int> radioNodeMap;
    std::map<int, std::string> rfConfigUrls;
    std::map<int, GeoLocation> defaultLocations;
};

extern AppConfig gAppConfig;

// 从 key=value 文本配置加载运行参数，失败时通过 errorMessage 返回中文错误。
bool loadAppConfig(const std::string& configPath, AppConfig& config, std::string* errorMessage = nullptr);

// 解析“电台编号,节点编号;...”格式的节点电台映射。
std::map<int, int> parseNodeRadioMap(const std::string& value);

// 解析“整数键,字符串值;...”格式的通用映射。
std::map<int, std::string> parseIntStringMap(const std::string& value);

// 解析“节点编号,经度,纬度;...”格式的默认位置映射。
std::map<int, GeoLocation> parseDefaultLocations(const std::string& value);

#endif // APPCONFIG_H
