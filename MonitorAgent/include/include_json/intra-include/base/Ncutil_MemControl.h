#ifndef __NCUTIL_MEM_CONTROL_H__
#define __NCUTIL_MEM_CONTROL_H__


#include "NCU/InterHead.h"
#include "NCU/nc_types.h"
#include "base/IPC_ErrCode.h"
#include "NCU/base/LibNcUtil.h"


namespace NC_IPCCs
{

    class CNcuilMemControl 
    {
    public:
        CNcuilMemControl();
        ~CNcuilMemControl();

        NCT_void Control(NCT_int32 iControlFlag);

        NCT_void Dump(void);

        NCT_uint32 SetWorkPath(const NCT_byte * pszWorkPath);

        const NCT_byte * GetWorkPath(void);

    private:
        NCT_byte m_szWorkPath[NC_FILENAME_MAX_LEN];
        NCT_byte m_szDumpFileName[NC_FILENAME_MAX_LEN];

        NCT_uint32 SetDumpFileName(NCT_byte * pszPath);
    };

}


#endif

