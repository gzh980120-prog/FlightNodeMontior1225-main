#include "appconfig.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

AppConfig gAppConfig;

namespace
{
std::string trim(const std::string& value)
{
    // 从左侧跳过空白字符，保留第一个有效字符的位置。
    std::string::size_type begin = 0;
    while (begin < value.size() && std::isspace(static_cast<unsigned char>(value[begin])))
    {
        ++begin;
    }

    // 从右侧回退空白字符，避免配置值尾部空格进入业务字段。
    std::string::size_type end = value.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(value[end - 1])))
    {
        --end;
    }

    return value.substr(begin, end - begin);
}

std::string normalizeKey(const std::string& key)
{
    // 配置键统一转为小写字母、数字和下划线，兼容不同书写风格。
    std::string normalized;
    for (size_t i = 0; i < key.size(); ++i)
    {
        const unsigned char ch = static_cast<unsigned char>(key[i]);
        if (std::isalnum(ch) || ch == '_')
        {
            normalized.push_back(static_cast<char>(std::tolower(ch)));
        }
    }
    return normalized;
}

std::vector<std::string> split(const std::string& value, char delimiter)
{
    // 使用标准流按分隔符切片，每一段再去除首尾空白。
    std::vector<std::string> parts;
    std::stringstream stream(value);
    std::string part;
    while (std::getline(stream, part, delimiter))
    {
        parts.push_back(trim(part));
    }
    return parts;
}

int toInt(const std::string& value)
{
    // 配置文件中的整数字段统一在这里转换，便于后续集中增强校验。
    return std::atoi(value.c_str());
}

double toDouble(const std::string& value)
{
    // 经纬度等浮点字段统一在这里转换，保持解析入口一致。
    return std::atof(value.c_str());
}

void setNodeType(NodeConfig& node)
{
    // 节点编号 1 到 32 视为骨干节点，其余节点视为区域增强节点。
    node.nodeType = (node.nodeId >= 1 && node.nodeId <= 32) ? 1 : 2;
}

void printConfigLine(size_t lineNumber, const std::string& line)
{
    // 首次读取配置文件时打印原始行，便于确认实际加载到的配置内容。
    std::cout << "配置文件第" << lineNumber << "行: " << line << std::endl;
}

void applyConfigValue(const std::string& key, const std::string& value, AppConfig& config)
{
    // 节点身份字段决定本机协议身份和默认节点类型。
    if (key == "node_id")
    {
        config.node.nodeId = toInt(value);
        setNodeType(config.node);
    }
    // 版本字段随上报协议传递，直接保存原始配置值。
    else if (key == "version")
    {
        config.node.version = value;
    }
    // 工作模式字段保留原协议数值含义，由配置文件控制。
    else if (key == "mode")
    {
        config.node.mode = toInt(value);
    }
    // IP 地址类字段只做集中存储，具体绑定和发送由 Qt 网络层完成。
    else if (key == "local_ip")
    {
        config.node.localIp = value;
    }
    else if (key == "ground_ip")
    {
        config.node.groundIp = value;
    }
    else if (key == "ground_ip2")
    {
        config.node.groundIp2 = value;
    }
    else if (key == "jicheng_ip")
    {
        config.node.jichengIp = value;
    }
    else if (key == "tinc_ip")
    {
        config.node.tincIp = value;
    }
    // UDP 端口类字段全部来自配置，避免跨平台部署时修改源码。
    else if (key == "topology_receive_port")
    {
        config.ports.topologyReceive = toInt(value);
    }
    else if (key == "forwarding_send_port")
    {
        config.ports.forwardingSend = toInt(value);
    }
    else if (key == "tinc_send_port")
    {
        config.ports.tincSend = toInt(value);
    }
    else if (key == "tinc_receive_port")
    {
        config.ports.tincReceive = toInt(value);
    }
    else if (key == "ground_send_port")
    {
        config.ports.groundSend = toInt(value);
    }
    else if (key == "ground_receive_port")
    {
        config.ports.groundReceive = toInt(value);
    }
    else if (key == "secondary_ground_send_port")
    {
        config.ports.secondaryGroundSend = toInt(value);
    }
    else if (key == "secondary_ground_receive_port")
    {
        config.ports.secondaryGroundReceive = toInt(value);
    }
    else if (key == "radio_control_receive_port")
    {
        config.ports.radioControlReceive = toInt(value);
    }
    // 文件路径类字段放入配置，适配 Windows 和 Ubuntu 不同目录结构。
    else if (key == "adsb_database_path")
    {
        config.paths.adsbDatabase = value;
    }
    else if (key == "iperf_log_path")
    {
        config.paths.iperfLog = value;
    }
    // 定时类字段集中配置，便于现场调整上报周期和电台恢复延迟。
    else if (key == "ground_report_interval_ms")
    {
        config.timing.groundReportIntervalMs = toInt(value);
    }
    else if (key == "flow_table_poll_interval_ms")
    {
        config.timing.flowTablePollIntervalMs = toInt(value);
    }
    else if (key == "flow_table_url")
    {
        config.flowTable.url = value;
    }
    else if (key == "flow_table_ground_ip")
    {
        config.flowTable.groundIp = value;
    }
    else if (key == "flow_table_ground_port")
    {
        config.flowTable.groundPort = toInt(value);
    }
    else if (key == "rf_http_timeout_ms")
    {
        config.timing.rfHttpTimeoutMs = toInt(value);
    }
    else if (key == "rf_restore_delay_seconds")
    {
        config.timing.rfRestoreDelaySeconds = toInt(value);
    }
    // 节点与电台映射同时生成正向和反向表，避免运行时重复计算。
    else if (key == "g_ipmap" || key == "node_radio_map")
    {
        config.nodeRadioMap = parseNodeRadioMap(value);
        config.radioNodeMap.clear();
        for (std::map<int, int>::const_iterator it = config.nodeRadioMap.begin(); it != config.nodeRadioMap.end(); ++it)
        {
            config.radioNodeMap[it->second] = it->first;
        }
    }
    // 电台 HTTP 配置地址按节点编号索引，发送电台控制时直接查表。
    else if (key == "rf_config_urls")
    {
        config.rfConfigUrls = parseIntStringMap(value);
    }
    // 默认经纬度支持批量配置，位置报文缺省时用于兜底上报。
    else if (key == "default_locations")
    {
        config.defaultLocations = parseDefaultLocations(value);
    }
    // 兼容旧配置项 lon_27/lat_27 等写法，降低部署文件迁移成本。
    else if (key == "lon_27")
    {
        config.defaultLocations[27].longitude = toDouble(value);
    }
    else if (key == "lat_27")
    {
        config.defaultLocations[27].latitude = toDouble(value);
    }
    else if (key == "lon_28")
    {
        config.defaultLocations[28].longitude = toDouble(value);
    }
    else if (key == "lat_28")
    {
        config.defaultLocations[28].latitude = toDouble(value);
    }
    else if (key == "lon_29")
    {
        config.defaultLocations[29].longitude = toDouble(value);
    }
    else if (key == "lat_29")
    {
        config.defaultLocations[29].latitude = toDouble(value);
    }
}
}

AppConfig::AppConfig()
{
    // 默认节点与电台映射沿用历史部署值，配置文件可覆盖这些默认值。
    nodeRadioMap[80] = 28;
    nodeRadioMap[81] = 29;
    nodeRadioMap[84] = 30;
    nodeRadioMap[86] = 33;

    // 反向映射由默认正向映射生成，保证两张表保持一致。
    for (std::map<int, int>::const_iterator it = nodeRadioMap.begin(); it != nodeRadioMap.end(); ++it)
    {
        radioNodeMap[it->second] = it->first;
    }

    // 默认电台 URL 保留原现场地址，部署时优先通过配置文件覆盖。
    rfConfigUrls[29] = "http://192.168.1.81/config";
    rfConfigUrls[28] = "http://192.168.1.84/config";
    rfConfigUrls[27] = "http://192.168.1.80/config";
    rfConfigUrls[33] = "http://192.168.1.86/config";
    rfConfigUrls[34] = "http://192.168.1.82/config";
}

std::map<int, int> parseNodeRadioMap(const std::string& value)
{
    // 映射表格式为“电台编号,节点编号;...”，空段直接跳过。
    std::map<int, int> result;
    const std::vector<std::string> entries = split(value, ';');
    for (size_t i = 0; i < entries.size(); ++i)
    {
        // 空配置段没有有效映射，继续解析后续条目。
        if (entries[i].empty())
        {
            continue;
        }

        // 每个有效条目必须包含电台编号和节点编号两个字段。
        const std::vector<std::string> pair = split(entries[i], ',');
        if (pair.size() == 2)
        {
            result[toInt(pair[0])] = toInt(pair[1]);
        }
    }
    return result;
}

std::map<int, std::string> parseIntStringMap(const std::string& value)
{
    // 通用“整数键,字符串值;...”解析器用于 URL 等简单映射配置。
    std::map<int, std::string> result;
    const std::vector<std::string> entries = split(value, ';');
    for (size_t i = 0; i < entries.size(); ++i)
    {
        // 跳过连续分号产生的空条目，避免写入无意义键值。
        if (entries[i].empty())
        {
            continue;
        }

        // 至少包含键和值时才写入结果，额外字段暂不参与解析。
        const std::vector<std::string> pair = split(entries[i], ',');
        if (pair.size() >= 2)
        {
            result[toInt(pair[0])] = pair[1];
        }
    }
    return result;
}

std::map<int, GeoLocation> parseDefaultLocations(const std::string& value)
{
    // 默认位置格式为“节点编号,经度,纬度;...”，用于位置缺省兜底。
    std::map<int, GeoLocation> result;
    const std::vector<std::string> entries = split(value, ';');
    for (size_t i = 0; i < entries.size(); ++i)
    {
        // 空条目不是有效位置配置，直接忽略。
        if (entries[i].empty())
        {
            continue;
        }

        // 三段完整时才构造位置对象，避免半截配置污染默认位置。
        const std::vector<std::string> parts = split(entries[i], ',');
        if (parts.size() == 3)
        {
            GeoLocation location;
            location.longitude = toDouble(parts[1]);
            location.latitude = toDouble(parts[2]);
            result[toInt(parts[0])] = location;
        }
    }
    return result;
}

bool loadAppConfig(const std::string& configPath, AppConfig& config, std::string* errorMessage)
{
    // 每次加载都先恢复默认值，保证缺省配置项仍有可用兜底。
    config = AppConfig();
    config.paths.configFile = configPath;

    // 配置文件无法打开时返回明确错误，由启动流程决定是否退出。
    std::ifstream input(configPath.c_str());
    if (!input.is_open())
    {
        if (errorMessage != nullptr)
        {
            *errorMessage = "无法打开配置文件: " + configPath;
        }
        return false;
    }

    std::string line;
    size_t lineNumber = 0;
    while (std::getline(input, line))
    {
        // 每读到一行先输出原始内容，再进行裁剪和解析。
        ++lineNumber;
        printConfigLine(lineNumber, line);

        // 空行和注释行不参与解析，便于配置文件保留说明文字。
        const std::string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#')
        {
            continue;
        }

        // 非 key=value 行不是当前配置格式，忽略以保持向后兼容。
        const std::string::size_type equalPos = trimmedLine.find('=');
        if (equalPos == std::string::npos)
        {
            continue;
        }

        // 键名标准化、值去空白后再分发到对应配置结构。
        const std::string key = normalizeKey(trim(trimmedLine.substr(0, equalPos)));
        const std::string value = trim(trimmedLine.substr(equalPos + 1));
        applyConfigValue(key, value, config);
    }

    // 成功加载后清空错误信息，便于调用方区分历史错误和本次结果。
    if (errorMessage != nullptr)
    {
        errorMessage->clear();
    }
    return true;
}
