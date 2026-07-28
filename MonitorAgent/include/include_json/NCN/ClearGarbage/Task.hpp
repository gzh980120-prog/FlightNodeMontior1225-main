#ifndef __TASK_HPP__
#define __TASK_HPP__


#include "NCU/nc_types.h"
#include "NCU/InterHead.h"
#include "NCN/ClearGarbage/ClearGarbageDLLDeclare.h"


#ifdef __USE_NAMESPACE_CLEAR_GARBAGE__
namespace CLEAR_GARBAGE
{
#endif


class _CLEAR_GARBAGE_LIB CTask
{
public:
    CTask(const NCT_uint32 nInterval = 1);
    virtual ~CTask(void) {}

    NCT_int32 Do(void);

    NCT_uint32 GetInterval(void) const;
    NCT_void SetInterval(const NCT_uint32 nInterval);

    time_t GetTime(void) const;
    NCT_void SetTime(const time_t stTime);

private:
    // not necessary
    virtual NCT_int32 Init(void);

    // should not block
    virtual NCT_int32 Logic(void) = 0;

private:
    NCT_uint32 m_nInterval;     // interval, second
    time_t m_stTime;            // last operate time
    NCT_bool m_bInit;           // if init
};


#ifdef __USE_NAMESPACE_CLEAR_GARBAGE__
}
#endif


#endif

