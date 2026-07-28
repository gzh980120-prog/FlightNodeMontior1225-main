#ifndef __MSGHANDLER_H__
#define __MSGHANDLER_H__


#include "NCU/base/Message.h"


class NCUTIL_API MsgHandler
{
public:
    MsgHandler() {}
    virtual ~MsgHandler() {}

    //处理消息
    //注意: 此消息由实现者显示的删除
    //delete msg
    virtual void handleMsg(Message* msg) = 0;
};


#endif

