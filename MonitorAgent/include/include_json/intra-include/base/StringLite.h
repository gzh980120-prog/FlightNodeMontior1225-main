#ifndef __STRING_LITE_H__
#define __STRING_LITE_H__


#include "NCU/nc_types.h"
#include "NCU/trans/MQMsgMacros.h"


#if (defined(_WINDOWS) || defined (_WIN32)) && defined(_MSC_VER)
#if defined(NCUTIL_EXPORTS)
#define STRING_LITE_DLL_API __declspec(dllexport)
#else
#define STRING_LITE_DLL_API __declspec(dllimport)
#endif
#else
#define STRING_LITE_DLL_API
#endif


/*
* the behavior is same as std::string
*/
class STRING_LITE_DLL_API CStringLite
{
    // here, m_usCapacity is just constant, not readonly variable
    const static NCT_uint16 m_usCapacity = NCM_MAX_RECV_SEND_BUFLEN;

public:
    CStringLite(void);
    ~CStringLite(void) {}

    CStringLite(const CStringLite& stObj);

    CStringLite& operator = (const CStringLite& stObj);

    NCT_int32 Assign(const NCT_int8* pData, const NCT_uint16 usLen);

    NCT_int32 Append(const NCT_int8* pData, const NCT_uint16 usLen);

    NCT_int32 Erase(const NCT_uint16 usPos, const NCT_uint16 usLen);

    NCT_void Clear(void);

    NCT_uint16 Size(void) const;

    const NCT_int8* Data(void) const;

    static NCT_uint16 GetCapacity(void);

private:
    NCT_uint16 m_usHead;                // head
    NCT_uint16 m_usSize;                // size
    NCT_int8 m_acBuf[m_usCapacity];     // buffer
};


#endif

