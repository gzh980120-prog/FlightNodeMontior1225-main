/********************************************************
文件注释
文件名称:MessageQueue.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2010-5-18
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef __MESSAGEQUEUE_H__
#define __MESSAGEQUEUE_H__


#include "NCU/base/Message.h"
#include "base/Shared.h"
#include "base/SvcMonitor.h"
#include "base/LinkedList.h"


class WakeupMessage : public Message
{
    WakeupMessage(void);
    ~WakeupMessage(void);
};


class NCUTIL_API MessageQueue : public virtual IceUtilCs::Shared, protected virtual LinkedList
{
public:
    //
    // Construct a Queue
    //
    MessageQueue(void);
    virtual ~MessageQueue(void);

    void Put(Message* theMessage);
    //增加把消息放到队列头部,
    //by cuizifeng 20110526
    void PutFront(Message* theMessage);

    Message* Get(IceUtilCs::Time aTime);
    Message* GetNoWait(void);
    NCT_int32 Size(void);

    NCT_void Clear(void);

protected:
    virtual void deleteObject(void* theObject);

private:
    IceUtilCs::MonitorCs<IceUtilCs::MutexCs> _monitor;
};


#endif

