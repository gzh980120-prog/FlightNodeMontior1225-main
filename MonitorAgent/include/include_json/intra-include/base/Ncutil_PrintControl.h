/* ***************************************************************************
文件名称:   <Ncutil_PrintControl.h>

简要描述:   <>

设计人员:   <李志刚、范 振>

编制人员:   李志刚、范 振>

创建日期:   <2012-06-16>

备    注:   <>

更改描述:   [更改人员]   [更改日期]   [更改原因或内容]

*************************************************************************** */


#ifndef _NCUTIL_PRINT_CONTROL_H
#define _NCUTIL_PRINT_CONTROL_H


#include "NCU/InterHead.h"
#include "NCU/base/PlatFormTypes.h"
#include "NCU/base/LibNcUtil.h"


namespace NC_IPCCs
{

    class CNcuilPrintControl 
    {
    public:
        CNcuilPrintControl();
        ~CNcuilPrintControl();

        NCT_uint32 Control(NCT_int32 iControlFlag);

    private:
        void ClosePrint();
        void OpenPrint();

        char m_szConsole[100];
        bool m_bOpened;
    };

}


#endif

