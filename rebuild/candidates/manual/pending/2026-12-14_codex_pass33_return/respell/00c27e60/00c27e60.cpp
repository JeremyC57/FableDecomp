// Leaf: ?ReleaseBuffer@PKCHandleBasedMemoryPool@@QAEXXZ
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

void __fastcall PoolFree(void*);

void PKCHandleBasedMemoryPool::ReleaseBuffer()
{
    if (UnalignedBuffer) {
        PoolFree(UnalignedBuffer);
        UnalignedBuffer=0;
        Buffer=0;
        PoolSize=0;
    }
    AllocatedSize=0;
    NumAllocations=0;
    LockCount=0;
    LargestFreeArea=0;
}
