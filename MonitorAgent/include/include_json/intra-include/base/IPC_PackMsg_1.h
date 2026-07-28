/* ***************************************************************************
文件名称:    <IPC_PackMsg.h>

简要描述:    <>

设计人员:    <李志刚、范 振>

编制人员:    <李志刚、范 振>

创建日期:    <2012-06-16>

备    注:    <>

更改描述:    [更改人员]    [更改日期]    [更改原因或内容]

*************************************************************************** */


#ifndef __IPC_PROC_MSG_H__
#define __IPC_PROC_MSG_H__


#include "NCU/nc_types.h"
#include "base/MyMessage.h"
#include "NCU/trans/TransStruct.h"
#include "base/StringLite.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define IPC_PACK_MSG_DLL_API __declspec(dllexport)
#else
#define IPC_PACK_MSG_DLL_API __declspec(dllimport)
#endif
#else
#define IPC_PACK_MSG_DLL_API
#endif


namespace NC_IPCCs
{


/*
* the sizeof(CMyMessage.m_nType), index the type of CPackXXXMsg,
* and will be converted to net byte order in CPackXXXMsg::Pack()
*/
#define PACK_MSG_PACK_UNPACK_HEAD_LENGTH sizeof(NCT_uint32)


class IPC_PACK_MSG_DLL_API CPackMsg : public CMyMessage
{
protected:
    CPackMsg(const NCT_int32 nType);

public:
    CPackMsg(void);
    CPackMsg(const CPackMsg& stObj);
    virtual ~CPackMsg(void);

    NCT_uint32 GetExpire(void) const;
    NCT_void SetExpire(const NCT_uint32 nExpire);

    NCT_bool GetFinished(void) const;
    NCT_void SetFinished(const NCT_bool bFlag);

    const NCT_byte* GetMsgStr(void) const;
    NCT_uint16 GetMsgLen(void) const;
    NCT_int32 SetMsg(const NCT_byte* pszData, const NCT_uint16 usLen);
    NCT_int32 AppendMsg(const NCT_byte* pszBuf, const NCT_uint16 usBufLen);
    NCT_int32 EraseMsg(const NCT_uint16 usPos, const NCT_uint16 usCount);
    NCT_void ClearMsg(void);

    NCT_void Reset(void);

    /*
    * for inter-process
    */
    virtual NCT_uint32 Pack(NCT_byte* pszData, const NCT_uint32 nDataLen, NCT_uint32& nGetedLen);
    virtual NCT_uint32 UnPack(const NCT_byte* pszData, const NCT_uint32 nDataLen);

    virtual NCT_uint32 GetSrcIP(void) const;

    virtual NCT_uint32 GetSrcDispatchIP(void) const;

    virtual NCT_uint16 GetSrcPort(void) const;

    virtual const NCT_EndPoint* GetSrcEndPoint(void) const;

    virtual NCT_uint32 GetDstIP(void) const;

    virtual NCT_uint32 GetDstDispatchIP(void) const;

    virtual NCT_uint16 GetDstPort(void) const;

    virtual const NCT_EndPoint* GetDstEndPoint(void) const;

    /*
    * for inter-net
    */
    virtual NCT_uint32 GetBlockData(NCT_byte* pszData, NCT_uint16 usDataLen, NCT_uint16& usGetedLen);
    virtual NCT_uint32 PutBlockData(NCT_byte* pszData, NCT_uint16& usDataLen);

    // 获取组包标志, 由 QRTGram 组包 MQ 时使用
    virtual NCT_bool GetGroupFlag(void) const;

    /*
    * for both
    */
    virtual NCT_uint8 GetPriority(void) const;

private:
    NCT_void Initial(void);

    NCT_uint32 m_nExpire;

    /*
    * for inter-net
    */
    NCT_bool m_bFinished;

    /*
    * for both
    */
    CStringLite m_stMsgData;
};


}


#endif

