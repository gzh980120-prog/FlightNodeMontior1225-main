#ifndef MANAGECLASS_H
#define MANAGECLASS_H
#include <mutex>
#include <map>

#include "infomanage.h"

using namespace std;

class ManageClass
{
public:
    static ManageClass& GetInstance(){
        // 函数内静态单例由 C++ 保证线程安全初始化。
        static ManageClass inst;
        return inst;
    }

    // 管理类维护共享缓存，禁止复制避免多个实例产生状态分裂。
    ManageClass(const ManageClass&) = delete;
    ManageClass& operator=(const ManageClass&) = delete;

    // 更新当前节点拓扑缓存，内部加锁保护共享状态。
    void setAgent(const char* buffer,size_t size);

    // 获取骨干节点拓扑快照，调用方只拿到拷贝。
    void getAgent_gugan(GUGAN_UP_FRAME &buffer);

    // 获取区域增强节点拓扑快照，调用方只拿到拷贝。
    void getAgent_qyzq(QYZQ_UP_FRAME &buffer);

    // 更新当前位置缓存，内部加锁保护共享状态。
    void setLocation(const location * buffer,size_t size);

    // 获取当前位置快照，调用方只拿到拷贝。
    void getLocation(location * buffer) const;

    // 根据最新拓扑快照分析链路变化并准备告警事件。
    void ready_to_send_ground_warning_info();

    // 原子式取出告警事件并复位告警标志。
    bool takeWarningEvent(Some_event& event, unsigned char nodeId);

    // 原子式取出初始化事件并复位初始化标志。
    bool takeInitEvent(Some_event& event, unsigned char nodeId);


private:

    ManageClass();

    // 保护拓扑、位置、链路历史和事件标志等共享状态。
    mutable mutex m_mtx;

    // 告警和初始化标志只允许通过 take* 接口取出并复位。
    bool m_flags_whether_need_send_warning;
    bool m_flags_need_send_init_info;

    // 链路历史表用于比较本轮拓扑与上一轮拓扑的差异。
    map<FlightNodeLinkKey, FlightNodeLinkValue> m_mapGGLinks;

    // 管理类维护一个骨干 agent 结构体。
    GUGAN_UP_FRAME m_agent;

    // 管理类维护一个区域增强 agent 结构体。
    QYZQ_UP_FRAME m_agent_qyzq;

    // 当前节点位置结构体。
    location m_location;

};
#endif // MANAGECLASS_H
