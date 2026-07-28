#ifndef IMPLEMENT_H
#define IMPLEMENT_H

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
using namespace std;

#include "appconfig.h"
#include "infomanage.h"

#include "json.h"

class NetTest
{
public:
    // 获取 iperf 测试状态单例，避免多个测试对象写同一份结果。
    static NetTest* GetInstance();

    // 保留原连接接口，当前仅记录连接状态供旧调用方兼容。
    bool connect()
    {
        // 当前没有真实 TCP 连接动作，只打印目标信息并置为已连接。
        cout<<"Connecting to iperf server at "<< serverAddress << ":" <<port<<"..."<<endl;
        connected = true;
        return connected;
    }

    // iperf3 输出 JSON 后再解析结果。该调用会阻塞，后续如恢复使用应放到工作线程。
    void getResult(int node_id ,int b_ms)
    {
        // 打印测试参数，便于现场确认地面端下发的目标节点和带宽。
        cout<<"node_id: "<<node_id<<endl;
        cout<<"b_ms: "<<b_ms<<endl;
        cout<<"进入get_result"<<endl;

        // iperf3 的带宽参数使用 bit/s，因此将 Mbit/s 转换为 bit/s。
        long b_ms_l = b_ms * 1000000;

        // 日志路径来自配置，重定向时加引号以兼容 Windows 空格路径。
        string command_string = "iperf3 -c 192.200."+ to_string(node_id) + ".253 -u -b "+ to_string(b_ms_l) + " -t 3 -i 1 -J > \"" + gAppConfig.paths.iperfLog + "\"";
        const char* command = command_string.c_str();

        // 通过系统命令运行 iperf3，返回码为 0 表示命令执行成功。
        int result = system(command);
        if(result == 0)
        {
            cout<<"get:result: iperf测试指令发送成功！"<<endl;
        }
        else{
            cout<<"错误：iperf测试指令发送失败！"<<endl;
        }

        // 等待 iperf3 输出文件落盘，后续建议改为进程结束后立即读取。
        std::this_thread::sleep_for(std::chrono::seconds(1));

        // 使用固定缓冲区读取 JSON 文件，并预留 1 字节写入字符串结束符。
        char buffer[12040] = {0};
        FILE* fp = fopen(gAppConfig.paths.iperfLog.c_str(),"r");
        if (fp == nullptr)
        {
            cout<<"错误：无法打开iperf测试结果文件！"<<endl;
            return;
        }
        const size_t readSize = fread(buffer, sizeof(char), sizeof(buffer) - 1, fp);
        buffer[readSize] = '\0';
        fclose(fp);

        // JSON 解析对象只在当前函数内使用，避免跨线程共享解析状态。
        JsonCs::Reader reader;
        JsonCs::Value root;
        JsonCs::Value subroot;
        std::string strMsg = buffer;

        // 只在 JSON 解析成功时更新测试结果，失败时保留上一次有效值。
        if(reader.parse(strMsg, root))
        {
            // iperf3 汇总结果位于 end.sum_received，按原字段提取三项指标。
            subroot = root["end"];
            subroot = subroot["sum_received"];
            bandwidth = subroot["bits_per_second"].asDouble();
            jitter = subroot["jitter_ms"].asDouble();
            loss_rate = subroot["lost_percent"].asDouble();

            // 上报协议使用 Mbit/s，因此将 bit/s 转换为 Mbit/s。
            bandwidth = bandwidth/1000000;
            cout<<"bandwidth: "<<bandwidth<<endl;
            cout<<"jitter: "<<jitter<<endl;
            cout<<"loss_rate: "<<loss_rate<<endl;
        }
    }

public:
    // 最近一次 iperf 测试结果，由周期上报逻辑读取。
    double bandwidth;
    double jitter;
    double loss_rate;

    // 地面端下发的测试目标节点和带宽参数。
    int end_node;
    int b_ms;

private:
    NetTest();

    // 预留的服务端地址和端口字段，当前连接逻辑尚未实际使用。
    string serverAddress;
    int port;

    // 连接状态仅服务旧接口，当前不参与网络通信。
    bool connected = false;

};

// 根据链路前后状态差异编码告警变化。
void link_analyse(FlightNodeLinkKey key, FlightNodeLinkValue oldValue, FlightNodeLinkValue newValue);

#endif // IMPLEMENT_H
