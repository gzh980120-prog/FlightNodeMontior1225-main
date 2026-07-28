#include "manageclass.h"
#include "infomanage.h"
#include "implement.h"
#include <algorithm>
#include <cstring>

ManageClass::ManageClass()
{
    // 构造期根据历史全局节点信息初始化默认位置，兼容旧协议数据来源。
    switch (IP_info.node_id) {
    case 27:
        m_location.Plat_pos_lon = IP_info.lon_27;
        m_location.Plat_pos_lat = IP_info.lat_27;
        break;
    case 28:
        m_location.Plat_pos_lon = IP_info.lon_28;
        m_location.Plat_pos_lat = IP_info.lat_28;
        break;
    case 29:
        m_location.Plat_pos_lon = IP_info.lon_29;
        m_location.Plat_pos_lat = IP_info.lat_29;
        break;
    default:
        break;
    }

    // 运行标志统一初始化，避免首次周期上报读取未定义状态。
    m_flags_whether_need_send_warning = false;
    m_flags_need_send_init_info = false;

    // 拓扑缓存清零，确保第一次链路分析从空状态开始。
    memset(&m_agent, 0, sizeof(m_agent));
    memset(&m_agent_qyzq, 0, sizeof(m_agent_qyzq));
}

void ManageClass::setAgent(const char *buffer, size_t size)
{
    // 拓扑缓存是共享状态，写入时加锁保证周期上报不会读到半更新数据。
    lock_guard<mutex> lock(m_mtx);

    // 按节点类型选择对应结构体，并限制拷贝长度防止短包或长包越界。
    if (IP_info.node_id <= MAX_GUGAN_NUM)
    {
        // 短包写入前清空目标结构，避免未覆盖字段残留上一帧数据。
        memset(&m_agent, 0, sizeof(m_agent));
        memcpy(&m_agent, buffer, std::min(size, sizeof(GUGAN_UP_FRAME)));
    }
    else
    {
        // 区域增强结构同样先清零，保证部分报文不会留下旧字段。
        memset(&m_agent_qyzq, 0, sizeof(m_agent_qyzq));
        memcpy(&m_agent_qyzq, buffer, std::min(size, sizeof(QYZQ_UP_FRAME)));
    }

}


void ManageClass::getAgent_gugan(GUGAN_UP_FRAME &buffer)
{
    // 读取骨干拓扑时复制到调用方栈对象，减少锁持有时间。
    lock_guard<mutex> lock(m_mtx);
    memcpy(&buffer, &m_agent, sizeof(GUGAN_UP_FRAME));
}
void ManageClass::getAgent_qyzq(QYZQ_UP_FRAME &buffer)
{
    // 读取区域增强拓扑时同样加锁，避免与接收线程写入交叉。
    lock_guard<mutex> lock(m_mtx);
    memcpy(&buffer, &m_agent_qyzq, sizeof(QYZQ_UP_FRAME));
}

void ManageClass::setLocation(const location *buffer, size_t size)
{
    // 位置结构固定大小，当前 size 仅保留接口兼容。
    (void)size;

    // 写入位置缓存时加锁，保证上报读取到完整结构体。
    lock_guard<mutex> lock(m_mtx);
    memcpy(&m_location, buffer, sizeof(location));
    m_location.PlatformCode = IP_info.node_id;
}

void ManageClass::getLocation(location *buffer) const
{
    // 位置读取复制到调用方缓冲区，避免外部持有内部对象引用。
    lock_guard<mutex> lock(m_mtx);
    memcpy(buffer, &m_location, sizeof(location));
}


void ManageClass::ready_to_send_ground_warning_info()
{
    // 链路历史、告警标志和拓扑缓存共同更新，整段分析过程由同一把锁保护。
    lock_guard<mutex> lock(m_mtx);

    // 先复制当前骨干拓扑到局部变量，后续分析使用稳定快照。
    GUGAN_UP_FRAME temp_agent;
    memcpy(&temp_agent, &m_agent, sizeof(GUGAN_UP_FRAME));

    // 骨干建链、断链、速率切换
    for (int y = 0; y < MAX_GUGAN_NUM; ++y)
    {
        // 当前节点到自身的链路没有业务意义，跳过自环分析。
        if (y == IP_info.node_id - 1)
            continue;

        // 链路键由本节点和对端节点组成，用于在历史表中定位上一状态。
        FlightNodeLinkKey stuLink(IP_info.node_id, y + 1);
        int nMWS = 0, nLLS = 0, nMWQ = 0, nLLQ = 0;
        // 拓扑字节按两位编码激光质量、微波质量、激光速率、微波速率。
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01))
            nLLQ += 1;
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01 << 1))
            nLLQ += 2;
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01 << 2))
            nMWQ += 1;
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01 << 3))
            nMWQ += 2;
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01 << 4))
            nLLS += 1;
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01 << 5))
            nLLS += 2;
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01 << 6))
            nMWS += 1;
        if (temp_agent.topo[IP_info.node_id - 1][y] & (0x01 << 7))
            nMWS += 2;

        FlightNodeLinkValue stuStatuNew(nMWS, nMWQ, nLLS, nLLQ);

        // 与历史状态对比，只有状态变化或首次建链时才生成告警。
        map<FlightNodeLinkKey, FlightNodeLinkValue>::iterator it = m_mapGGLinks.find(stuLink);

        if (it != m_mapGGLinks.end())
        {
            // 已知链路发生变化时编码变化事件，并标记需要上报告警。
            if (it->second != stuStatuNew)
            {
                link_analyse(stuLink, it->second, stuStatuNew);
                m_flags_whether_need_send_warning = true;
            }
        }
        else
        {
            // 首次发现有效链路时按“从无到有”生成建链告警。
            if (nMWS != 0 || nLLS != 0)
            {
                FlightNodeLinkValue oldValue;
                link_analyse(stuLink, oldValue, stuStatuNew);
                m_flags_whether_need_send_warning = true;
            }
        }

        // 无论是否产生告警，都更新历史状态供下一轮对比。
        m_mapGGLinks[stuLink] = stuStatuNew;
    }
    // 骨干与增强
    // 增强节点数量来自报文首字节，但最多只能读取结构体中定义的 6 组数据。
    const int qyzq_count = std::min<int>(m_agent.qyzq_info[0], 6);
    for (int i = 0; i < qyzq_count; i++)
    {
        // 区域增强信息中每 18 字节描述一个增强节点链路状态。
        const unsigned char qyzqNodeId = m_agent.qyzq_info[1 + 18 * i];

        // 构造骨干到增强节点的链路键，用同一张历史表进行变化检测。
        FlightNodeLinkKey stuLink(IP_info.node_id, qyzqNodeId);
        int nMWS = 0, nLLS = 0, nMWQ = 0, nLLQ = 0;

        // 增强链路状态字节沿用骨干链路的位编码规则。
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01))
            nLLQ += 1;
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01 << 1))
            nLLQ += 2;
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01 << 2))
            nMWQ += 1;
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01 << 3))
            nMWQ += 2;
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01 << 4))
            nLLS += 1;
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01 << 5))
            nLLS += 2;
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01 << 6))
            nMWS += 1;
        if (m_agent.qyzq_info[2 + 18 * i] & (0x01 << 7))
            nMWS += 2;

        FlightNodeLinkValue stuStatuNew(nMWS, nMWQ, nLLS, nLLQ);

        // 复用历史链路表判断增强链路是否发生建链、断链或速率变化。
        map<FlightNodeLinkKey, FlightNodeLinkValue>::iterator it = m_mapGGLinks.find(stuLink);

        if (it != m_mapGGLinks.end())
        {
            // 已存在链路只有状态不同才需要生成告警。
            if (it->second != stuStatuNew)
            {
                link_analyse(stuLink, it->second, stuStatuNew);
                m_flags_whether_need_send_warning = true;
            }
        }
        else
        {
            // 首次出现有效增强链路时按建链事件处理。
            if (nMWS != 0 || nLLS != 0)
            {
                FlightNodeLinkValue oldValue;
                link_analyse(stuLink, oldValue, stuStatuNew);
                m_flags_whether_need_send_warning = true;
            }
        }

        // 更新增强链路历史状态，保证下一轮比较有基准。
        m_mapGGLinks[stuLink] = stuStatuNew;
    }
}

bool ManageClass::takeWarningEvent(Some_event& event, unsigned char nodeId)
{
    // 告警缓冲和标志为共享状态，取出和复位必须在同一锁内完成。
    lock_guard<mutex> lock(m_mtx);
    if (!m_flags_whether_need_send_warning)
    {
        return false;
    }

    // 第 0 字节记录告警条目数量，real_num 指向下一次可写位置。
    warning.link_state_change[0] = static_cast<unsigned char>((real_num - 1) / 4);
    real_num = 1;
    warning.node_id = nodeId;

    // 输出事件使用局部结构重新组装，避免外部直接持有全局 warning。
    memset(&event, 0, sizeof(Some_event));
    event.node_id = nodeId;
    event.extent = 1;
    event.num = 1;
    memcpy(event.link_state_change, warning.link_state_change, sizeof(event.link_state_change));

    // 告警已经被调用方取走，清除标志防止重复上报。
    m_flags_whether_need_send_warning = false;
    return true;
}

bool ManageClass::takeInitEvent(Some_event& event, unsigned char nodeId)
{
    // 初始化事件同样采用取出即复位语义，避免多周期重复发送。
    lock_guard<mutex> lock(m_mtx);
    if (!m_flags_need_send_init_info)
    {
        return false;
    }

    // 初始化事件字段沿用原协议约定，统一在这里填充。
    memset(&event, 0, sizeof(Some_event));
    event.node_id = nodeId;
    event.extent = 1;
    event.num = 5;
    event.content = 1;

    // 事件构造完成后复位标志，下一次需由业务逻辑重新置位。
    m_flags_need_send_init_info = false;
    return true;
}








