// Leaf: ?MoveResource@PKCHandleBasedMemoryPool@@UAEXPAXJ00K@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk handle pool. See PROOF.md.
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSTRING_BUILDERS
#include "rebuild_abi.h"
#include "libpk/PKCHandleBasedMemoryPool.h"
FABLE_STATIC_ASSERT(sizeof(PKCHandleBasedMemoryPool)==0x454);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,DefaultFailureHandler)==0x34);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Handles)==0x43c);
FABLE_STATIC_ASSERT(offsetof(PKCHandleBasedMemoryPool,Name)==0x450);

extern "C" __declspec(dllimport) void* __cdecl memmove(void*,const void*,unsigned int);
void PKCHandleBasedMemoryPool::MoveResource(void*,long,void* from,void* to,unsigned long size)
{
    memmove(to,from,size);
}
