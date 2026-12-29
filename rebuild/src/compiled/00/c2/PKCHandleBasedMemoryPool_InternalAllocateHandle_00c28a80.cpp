// PKCHandleBasedMemoryPool::InternalAllocateHandle() -- pop the free-handle chain (+0x44c threads free slots of the handle vector at +0x43c through the slots themselves; -1 ends it): the popped slot is marked -1 and its index returned; otherwise grow the vector by one null slot (push_back @ 0x00C29C30) and return the old size
// Leaf: ?InternalAllocateHandle@PKCHandleBasedMemoryPool@@AAEJXZ
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 <vector>, as the other rows of the pool 0x00C28870 and 0x00C28DC0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28A80, length 91 bytes.
// Shape: a 4-byte frame for the pushed null, the chain pop through `lea edx,[edx+eax*4]`, `add ecx,43Ch` for the vector `this`, the null-checked size in esi.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

inline PKCHandleBasedMemoryPool::CHandleInfo::CHandleInfo() : Header(0) { }

long PKCHandleBasedMemoryPool::InternalAllocateHandle()
{
    long index = FirstUnusedHandle;
    if (index != -1) {
        CHandleInfo& slot = Handles[index];
        FirstUnusedHandle = slot.NextUnusedHandle;
        slot.NextUnusedHandle = -1;
        return index;
    }
    long count = Handles.size();
    Handles.push_back(CHandleInfo());
    return count;
}
