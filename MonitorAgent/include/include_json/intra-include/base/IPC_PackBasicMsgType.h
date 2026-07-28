#ifndef __IPC_PACK_BASIC_MSG_TYPE_H__
#define __IPC_PACK_BASIC_MSG_TYPE_H__


#define IPC_PACK_BASIC_MSG 0

#define IPC_PACK_RESERVE_MSG 1000


// this is reserved for CPackThreadLockMsg
#define IPC_PACK_THREAD_LOCK_MSG (IPC_PACK_BASIC_MSG + 1)

// this is reserved for CPackControlDebug
#define IPC_PACK_CONTROL_DEBUG_MSG (IPC_PACK_BASIC_MSG + 2)


#endif

