#ifndef __APPLICATION_H__
#define __APPLICATION_H__


#include "NCU/base/MsgHandler.h"
#include "base/MessageQueue.h"
#include "base/Thread.h"


class NCUTIL_API Application : virtual public IceUtilCs::Thread, virtual public MessageQueue, public MsgHandler
{
private:
    std::string itsAppName;
    virtual void run(void);
    virtual void destroy(void);

public:
    Application(void);
    Application(const NCT_int8* pszAppName);
    virtual ~Application(void);

    //注意: 此消息实现者不能删除
    //系统自动删除
    virtual void handleMsg(Message* msg);
    virtual void onMessage(Message* msg) = 0;
};


#endif

