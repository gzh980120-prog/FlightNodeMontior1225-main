#ifndef _NC_NEW_H_INCLUDED_
#define _NC_NEW_H_INCLUDED_

/*#undef  new*/

#ifdef _WIN32
#pragma warning( disable : 4290 )
#include <exception>
#endif

#include "NCU/base/memleak.h"


#ifdef __cplusplus
extern "C"
{
#endif

MEMLEAK_API void* nci_new(size_t alloc_size, char *szFile, int iLine);
MEMLEAK_API void nci_delete(void *pMem);
MEMLEAK_API void* nci_newarray(size_t alloc_size, char *szFile, int iLine);
MEMLEAK_API void nci_deletearray(void *pMem);

#ifdef __cplusplus
}
#endif


#ifdef _WIN32

inline void* __cdecl operator new(size_t alloc_size,LPCSTR szFile, int iLine) throw()
{
	return nci_new(alloc_size,(char *)szFile,iLine);
}

inline void __cdecl operator delete(void *pMem,LPCSTR szFile, int iLine ) throw()
{
	return nci_delete(pMem);
}

inline void* __cdecl operator new[](size_t alloc_size, LPCSTR szFile, int iLine) throw(std::bad_alloc)
{
	return nci_newarray(alloc_size,(char *)szFile,iLine);
}

inline void __cdecl operator delete[](void *pMem,LPCSTR szFile, int iLine) throw()
{
	return nci_deletearray(pMem);
}

inline void operator delete(void *pMem) throw()
{
	return nci_delete(pMem);
}

inline void operator delete[](void *pMem) throw()
{
	return nci_deletearray(pMem);
}

#else

inline void* operator new(size_t alloc_size,char* szFile, int iLine) throw()
{
	return nci_new(alloc_size,szFile,iLine);
}

inline void operator delete(void *pMem,char* szFile, int iLine ) throw()
{
	return nci_delete(pMem);
}

inline void* operator new[](size_t alloc_size, char* szFile, int iLine) throw(std::bad_alloc)
{
	return nci_newarray(alloc_size,szFile,iLine);
}

inline void operator delete[](void *pMem,char* szFile, int iLine) throw()
{
	return nci_deletearray(pMem);
}

#endif

#define DEBUG_NEW_NC new(__FILE__,__LINE__)
#define new DEBUG_NEW_NC

#define DEBUG_DELETE_NC(X) delete(X,__FILE__,__LINE__)
#define delete(X) DEBUG_DELETE_NC(X)


#endif

