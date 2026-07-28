#include "implement.h"

// 告警写入位置从 1 开始，第 0 字节由发送前逻辑写入条目数量。
int real_num = 1;

// 全局告警缓冲保留原协议接口，实际读写由 ManageClass 加锁保护。
WARNING warning;

NetTest::NetTest()
{
    // iperf 测试状态类当前使用默认构造，字段由地面指令和测试逻辑填充。
}

NetTest* NetTest::GetInstance()
{
    // 函数内静态单例由 C++ 运行时保证线程安全初始化，避免手动 new 泄漏。
    static NetTest instance;
    return &instance;
}

namespace
{
const int kWarningStartIndex = 1;
const int kWarningEntrySize = 4;

void appendLinkChange(int peerNode, int linkType, int oldSpeed, int newSpeed)
{
    // 写入前计算最后可写起点，保证四字节事件不会越过告警数组边界。
    const int maxStartIndex = static_cast<int>(sizeof(warning.link_state_change)) - kWarningEntrySize;
    if (real_num < kWarningStartIndex || real_num > maxStartIndex)
    {
        return;
    }

    // 单条链路变化按“对端节点、链路类型、旧速率、新速率”四字节编码。
    warning.link_state_change[real_num] = static_cast<unsigned char>(peerNode);
    warning.link_state_change[real_num + 1] = static_cast<unsigned char>(linkType);
    warning.link_state_change[real_num + 2] = static_cast<unsigned char>(oldSpeed);
    warning.link_state_change[real_num + 3] = static_cast<unsigned char>(newSpeed);
    real_num += kWarningEntrySize;
}
}

void link_analyse(FlightNodeLinkKey key, FlightNodeLinkValue oldValue, FlightNodeLinkValue newValue)
{
    // 微波从无到有表示建链，旧速率字段按原协议填入新速率。
    if (oldValue.m_LinkMWSpeed == 0 && newValue.m_LinkMWSpeed != 0)
    {
        appendLinkChange(key.m_nEndNodeNum, 0, newValue.m_LinkMWSpeed, newValue.m_LinkMWSpeed);
    }
    // 微波从有到无表示断链，速率字段统一写 0。
    else if (oldValue.m_LinkMWSpeed != 0 && newValue.m_LinkMWSpeed == 0)
    {
        appendLinkChange(key.m_nEndNodeNum, 0, 0, 0);
    }
    // 微波两次非零速率不同表示速率切换。
    else if (oldValue.m_LinkMWSpeed != newValue.m_LinkMWSpeed)
    {
        appendLinkChange(key.m_nEndNodeNum, 0, oldValue.m_LinkMWSpeed, newValue.m_LinkMWSpeed);
    }

    // 激光从无到有表示建链，链路类型字段使用 1。
    if (oldValue.m_LinkLLSpeed == 0 && newValue.m_LinkLLSpeed != 0)
    {
        appendLinkChange(key.m_nEndNodeNum, 1, newValue.m_LinkLLSpeed, newValue.m_LinkLLSpeed);
    }
    // 激光从有到无表示断链，同时保留原协议断链标志。
    else if (oldValue.m_LinkLLSpeed != 0 && newValue.m_LinkLLSpeed == 0)
    {
        appendLinkChange(key.m_nEndNodeNum, 1, 0, 0);
        warning.LL1_link_disconn = 1;
    }
    // 激光速率变化需要编码事件，并设置原协议速率切换标志。
    else if (oldValue.m_LinkLLSpeed != newValue.m_LinkLLSpeed)
    {
        appendLinkChange(key.m_nEndNodeNum, 1, oldValue.m_LinkLLSpeed, newValue.m_LinkLLSpeed);
        warning.LL1_speed_change = 1;
    }
}
