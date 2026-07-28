/********************************************************
文件注释 总联网络消息类
文件名称:NCNetMessage.h
设计人员:崔自峰
编制人员:崔自峰
创建日期:2012-2-24
文件简要概述:
更改人员:
更改日期:
更改描述:
*********************************************************/
#ifndef __NC_NET_MESSAGE_H__
#define __NC_NET_MESSAGE_H__


#include "NCU/nc_types.h"
#include "NCU/trans/TransStruct.h"
#include "NCU/base/Message.h"
#include "NCU/BdhCommonTypes.h"


///////////////////////////////////////////////////////////////////////
// CKnetString
///////////////////////////////////////////////////////////////////////
class NCUTIL_API CKnetString
{
public:
    CKnetString(void);
    ~CKnetString(void);

    CKnetString(const CKnetString& stObj);
    CKnetString& operator = (const CKnetString& stObj);

    NCT_void Assign(const NCT_int8* pData, const NCT_uint32 nSize);

    const NCT_int8* Data(void) const;

    NCT_uint32 Size(void) const;

    NCT_bool IsValid(void) const;

    NCT_void Clear(void);

private:
    NCT_int8* m_pData;
    NCT_uint32 m_nSize;
};


///////////////////////////////////////////////////////////////////////
// CKnetUserMsg
///////////////////////////////////////////////////////////////////////
class NCUTIL_API CKnetUserMsg
{
public:
    struct NCUTIL_API CAppend
    {
        CAppend(void);
        ~CAppend(void);

        CAppend(const CAppend& stObj);
        CAppend(const NCT_AppendFileMap& stObj);
        CAppend& operator = (const CAppend& stObj);
        CAppend& operator = (const NCT_AppendFileMap& stObj);

        std::string m_stBase;   // base name
        std::string m_stPath;   // path name
        NCT_uint8 m_ucFlag;     // operator flag
    };

    typedef std::vector<CAppend> AppendVector_t;

public:
    CKnetUserMsg(void);
    ~CKnetUserMsg(void);

    CKnetUserMsg(const CKnetUserMsg& stObj);
    CKnetUserMsg& operator = (const CKnetUserMsg& stObj);
    CKnetUserMsg& operator = (const NCT_UserMsg& stObj);

    // should with tail const attribute
    NCT_void Get(NCT_UserMsg& stObj);

public:
    NCT_uint8 m_ucVersion;              // 版本号
    CKnetString m_stBody;               // 消息体
    AppendVector_t m_stAppend;          // 附件
    NCT_MsgAttribute m_stAttribute;     // 属性
    std::string m_stID;                 // 标识
};


///////////////////////////////////////////////////////////////////////
// KnetMessage
// do not register this class to plugin
///////////////////////////////////////////////////////////////////////
#define NC_KNET_MSG_NAME "knetmessage"

class NCUTIL_API KnetMessage : public Message
{
private:
    CKnetUserMsg m_stUserMsg;       // main msg
    NCT_NETTRANSIP m_stTransIP;     // msg src ip
    NCT_MsgAddrSet m_stAddrSet;     // msg addr set
    NCT_uint32 m_nProtocol;         // msg protocol

public:
    KnetMessage(void);
    ~KnetMessage(void);

    KnetMessage(const KnetMessage& stObj);
    KnetMessage& operator = (const KnetMessage& stObj);

    NCT_void Clear(void);

    // total member
    CKnetUserMsg& GetUserMsg(void);
    const CKnetUserMsg& GetUserMsg(void) const;
    NCT_void SetUserMsg(const CKnetUserMsg& stUserMsg);

    NCT_NETTRANSIP& GetTransIP(void);
    const NCT_NETTRANSIP& GetTransIP(void) const;
    NCT_void SetTransIP(const NCT_NETTRANSIP& stTransIP);

    NCT_MsgAddrSet& GetAddrSet(void);
    const NCT_MsgAddrSet& GetAddrSet(void) const;
    NCT_void SetAddrSet(const NCT_MsgAddrSet& stAddrSet);

    NCT_uint32 GetProtocol(void) const;
    NCT_void SetProtocol(const NCT_uint32 nProtocol);

    // part member
    NCT_uint32 GetSrcIP(void) const;
    NCT_void SetSrcIP(const NCT_byte* pszSrcIP);
    NCT_void SetSrcIP(const NCT_uint32 nSrcIP);

    NCT_uint8 GetFileFlag(void) const;

    NCT_uint8 GetPriority(void) const;

    NCT_uint16 GetMsgType(void) const;
};


#endif

