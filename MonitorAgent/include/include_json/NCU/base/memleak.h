#ifndef NC_MEM_LEAK_H
#define NC_MEM_LEAK_H

#if (defined(_WINDOWS) || defined (WIN32)) && defined(_MSC_VER)
#if defined(MEMLEAK_EXPORTS)
#define MEMLEAK_API __declspec(dllexport)
#else
#define MEMLEAK_API __declspec(dllimport)
#endif
#else
#define MEMLEAK_API
#endif

#endif

