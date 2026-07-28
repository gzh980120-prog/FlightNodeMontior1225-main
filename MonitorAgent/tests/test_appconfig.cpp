#include "appconfig.h"

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    const std::string configPath = "test_appconfig_runtime.conf";
    std::ofstream config(configPath.c_str());
    config << "node_id=28\n";
    config << "version=gzh_250317\n";
    config << "mode=1\n";
    config << "local_ip=192.200.2.28\n";
    config << "ground_ip=192.200.33.112\n";
    config << "ground_ip2=192.200.34.112\n";
    config << "jicheng_ip=192.200.2.1\n";
    config << "tinc_ip=10.0.0.254\n";
    config << "topology_receive_port=19852\n";
    config << "ground_send_port=8082\n";
    config << "ground_receive_port=19855\n";
    config << "radio_control_receive_port=19856\n";
    config << "adsb_database_path=/tmp/data.db\n";
    config << "iperf_log_path=/tmp/log.json\n";
    config << "ground_report_interval_ms=1500\n";
    config << "rf_http_timeout_ms=4500\n";
    config << "rf_restore_delay_seconds=7\n";
    config << "node_radio_map=80,27;81,29;84,28;86,33\n";
    config << "rf_config_urls=28,http://192.168.1.84/config;33,http://192.168.1.86/config\n";
    config << "default_locations=27,118.1,32.1;28,118.2,32.2;29,118.3,32.3\n";
    config << "flow_table_poll_interval_ms=1000\n";
    config << "flow_table_url=http://127.0.0.1:18080/flow-table\n";
    config << "flow_table_ground_ip=127.0.0.1\n";
    config << "flow_table_ground_port=8082\n";
    config.close();

    AppConfig appConfig;
    std::string errorMessage;
    std::ostringstream capturedOutput;
    std::streambuf* oldOutputBuffer = std::cout.rdbuf(capturedOutput.rdbuf());
    const bool configLoaded = loadAppConfig(configPath, appConfig, &errorMessage);
    std::cout.rdbuf(oldOutputBuffer);
    if(!configLoaded)
    {
        std::cerr << "loadAppConfig failed: " << errorMessage << std::endl;
        return 1;
    }
    if(!errorMessage.empty())
    {
        std::cerr << "unexpected error message: " << errorMessage << std::endl;
        return 1;
    }

    const std::string printedConfig = capturedOutput.str();
    assert(printedConfig.find("配置文件第1行: node_id=28") != std::string::npos);
    assert(printedConfig.find("配置文件第20行: default_locations=27,118.1,32.1;28,118.2,32.2;29,118.3,32.3") != std::string::npos);

    assert(appConfig.node.nodeId == 28);
    assert(appConfig.node.nodeType == 1);
    assert(appConfig.node.mode == 1);
    assert(appConfig.node.version == "gzh_250317");
    assert(appConfig.node.localIp == "192.200.2.28");
    assert(appConfig.node.groundIp == "192.200.33.112");
    assert(appConfig.ports.topologyReceive == 19852);
    assert(appConfig.ports.groundSend == 8082);
    assert(appConfig.ports.groundReceive == 19855);
    assert(appConfig.ports.radioControlReceive == 19856);
    assert(appConfig.paths.adsbDatabase == "/tmp/data.db");
    assert(appConfig.paths.iperfLog == "/tmp/log.json");
    assert(appConfig.timing.groundReportIntervalMs == 1500);
    assert(appConfig.timing.flowTablePollIntervalMs == 1000);
    assert(appConfig.flowTable.url == "http://127.0.0.1:18080/flow-table");
    if(appConfig.flowTable.groundIp != "127.0.0.1")
    {
        std::cerr << "unexpected flow table ground ip: " << appConfig.flowTable.groundIp << std::endl;
        return 1;
    }
    if(appConfig.flowTable.groundPort != 8082)
    {
        std::cerr << "unexpected flow table ground port: " << appConfig.flowTable.groundPort << std::endl;
        return 1;
    }
    assert(appConfig.timing.rfHttpTimeoutMs == 4500);
    assert(appConfig.timing.rfRestoreDelaySeconds == 7);

    assert(appConfig.nodeRadioMap.at(84) == 28);
    assert(appConfig.radioNodeMap.at(28) == 84);
    assert(appConfig.rfConfigUrls.at(28) == "http://192.168.1.84/config");
    assert(appConfig.defaultLocations.at(28).longitude == 118.2);
    assert(appConfig.defaultLocations.at(28).latitude == 32.2);

    std::remove(configPath.c_str());
    return 0;
}
