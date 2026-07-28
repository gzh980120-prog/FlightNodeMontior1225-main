#ifndef __MY_MESSAGE_H__
#define __MY_MESSAGE_H__


#include "NCU/BdhCommonTypes.h"


class NCUTIL_API CMyMessage
{
public:
    CMyMessage(const NCT_uint32 nType);
    CMyMessage(const CMyMessage& stObj);
    virtual ~CMyMessage(void);

    NCT_uint32 GetType(void) const;

    virtual NCT_bool IsSame(const NCT_uint32 nType) const;

private:
    const NCT_uint32 m_nType;
};


#endif

