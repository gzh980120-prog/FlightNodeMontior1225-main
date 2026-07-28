#ifndef __TASK_REGISTER_HPP__
#define __TASK_REGISTER_HPP__


#include "NCU/nc_types.h"
#include "NCU/nc_errorcodebase.h"
#include "NCN/ClearGarbage/Task.hpp"


#ifdef __USE_NAMESPACE_CLEAR_GARBAGE__
namespace CLEAR_GARBAGE
{
#endif



#ifdef __linux__
//////////3b-fxy
#ifndef M_SOLARIS
#define REGISTER_PRINT(fmt, ...) \
    fprintf(stderr, "[%s][%d][%s]"  fmt  "\n", __FILE__, \
              __LINE__, __FUNCTION__, ##__VA_ARGS__)
#else
#define REGISTER_PRINT(...) \
    fprintf(stderr, "[%s][%d][%s]\n", __FILE__, \
              __LINE__, "solaris-functions-mode", ##__VA_ARGS__)
#endif	
//////////////3b-fxy  sun solaris ц╩сп__FUNCTION__

#else
#define REGISTER_PRINT(fmt, ...) \
    fprintf(stderr, "[%s][%d][%s]" ## fmt ## "\n", __FILE__, \
              __LINE__, __FUNCTION__, ##__VA_ARGS__)
#endif

#define SYS_OK NCM_SUCCESS


////////////////////////////////////////
// task register function
////////////////////////////////////////
_CLEAR_GARBAGE_LIB NCT_int32 TaskRegister(const NCT_byte* pszName, const CTask* pstTask);


////////////////////////////////////////
// task register class
////////////////////////////////////////
template <class T>
class CTaskRegister
{
public:
    explicit CTaskRegister(const NCT_byte* pszName)
    {
        if (NULL == pszName)
        {
            REGISTER_PRINT("task name null");
            return ;
        }

        T* pstTask = new T();
        if (NULL == pstTask)
        {
            REGISTER_PRINT("new task(%s) error", pszName);
            return ;
        }

        NCT_int32 iRet = TaskRegister(pszName, pstTask);
        if (SYS_OK != iRet)
        {
            REGISTER_PRINT("register task(%s) error(%d)", pszName, iRet);
            delete pstTask;
            return ;
        }

        //REGISTER_PRINT("Register class(%s)", pszName);
    }
};


/////////////////////////////////////////////////////////////////
// REGISTER_TASK
/////////////////////////////////////////////////////////////////
#define REGISTER_TASK(class) \
    const static CTaskRegister<class> CTaskRegister##class(#class)


#ifdef __USE_NAMESPACE_CLEAR_GARBAGE__
}
#endif


#endif

