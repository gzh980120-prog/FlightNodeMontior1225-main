/********************************************************
文件名称:InterHead.h
简要概述:公共头文件
设计人员:蒋炜、张庆海
编制人员:蒋炜、张庆海
创建日期:2010.5.25
备注:
更改人员:
更改日期:
更改描述:
*********************************************************/


#ifndef __NC_INTER_HEAD_H__
#define __NC_INTER_HEAD_H__


//////////////////////////////////////////
// for different platform
//////////////////////////////////////////
#ifndef _WIN32
#include <pthread.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/sem.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netdb.h>
#include <strings.h>
#include <sys/un.h>
#include <sys/select.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>
#include <dirent.h>
#include <sys/ipc.h>
#include <dlfcn.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <sys/un.h>
#include <sys/param.h>
#include <sys/utsname.h>
#include <sys/statvfs.h>
#include <mqueue.h>
#include <semaphore.h>
#ifndef __hpux
#include <sys/procfs.h>
#include <sys/sysinfo.h>
#include <sys/syscall.h>
#endif

/*
#ifdef __linux__
#include <sys/msg.h>
#include <linux/limits.h>
#else
#include <sys/pstat.h>
#include <sys/proc.h>
#ifndef __hpux
#include <machine/hal_sysinfo.h>
#include <sys/table.h>
#include <mach.h>
#include <mach/machine.h>
#include <mach/mach_types.h>
#include <sys/vm.h>
#include <mach/vm_statistics.h>
#include <mach/mach_interface.h>
#endif
#endif

*/
 ////////3b-fxy solaris 移植头文件
#if defined (__linux__)
#include <sys/msg.h>
	#ifndef M_SOLARIS
#include <linux/limits.h>
	#else
	#include <time.h>
	#include <sys/sockio.h>
	#endif
#else
#include <sys/pstat.h>
#include <sys/proc.h>
#ifndef __hpux
#include <machine/hal_sysinfo.h>
#include <sys/table.h>
#include <mach.h>
#include <mach/machine.h>
#include <mach/mach_types.h>
#include <sys/vm.h>
#include <mach/vm_statistics.h>
#include <mach/mach_interface.h>
#endif
#endif
////////3b-fxy
#else
#include <io.h>
#include <winsock2.h>
#include <windows.h>
#include <ws2ipdef.h>
#include <direct.h>
#include <process.h>
#include <sys/timeb.h>
#include <wtypes.h>
#include <wincon.h>
#include <Nb30.h>
#include <tlhelp32.h>
#include <Iphlpapi.h>
//#include <Psapi.h>//change to LogTool\LogConfigDlg.cpp 
#endif


//////////////////////////////////////////
// for both
//////////////////////////////////////////
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>
#include <signal.h>
#include <time.h>
#include <stddef.h>
#include <memory.h>
#include <malloc.h>
#include <setjmp.h>

//////////////////////3b-fxy
#ifdef __cplusplus
#include <list>
#include <string>
#include <map>
#include <algorithm>
#include <exception>
#include <ostream>
#include <fstream>
#include <climits>
#include <set>
#include <vector>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <cassert>
#include <new>
#endif
///////////////////3b-fxy

#endif

