// PKCHandleBasedMemoryPool::Allocate(long* handle, long size) -- when a failure handler is installed: ask it to free memory until the pool has `size` bytes left (0 when it gives up); while the largest free area is too small keep asking it until the free total reaches the defrag threshold (+0x20) above `size`, then try a partial defragment; failing that ask again up to the failure threshold (+0x24), try a second partial defragment and, when the full-defrag flag (+0x28) is set, defragment the whole pool (0 when it is clear); finally allocate (InternalAllocate)
// Leaf: ?Allocate@PKCHandleBasedMemoryPool@@QAEHPAJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28C20, length 219 bytes, `ret 8`.
// Callees: the failure handler's virtual slot 1 (free memory for a request, BOOL), PartialDefragment(long) @ 0x00C28870,
//   Defragment() @ 0x00C28400, InternalAllocate(long*, long) @ 0x00C28B80. The only caller is 0x00C22152.
// Name: the second (0x00C27xxx-0x00C28xxx) build of the pool; its 0x00A0xxxx twin is Ego_r.pdb
//   `?Allocate@CHandleBasedMemoryPool@@QAE_NPAJKK@Z` @ 0x00A03180 (landed). This build has no scoped lock, no flags word
//   and no shutdown test, compares signed, and adds a full Defragment() fallback behind the +0x28 flag.
// Layout: libpk/PKCHandleBasedMemoryPool.h, as in the constructor 0x00C28AE0 (which stores the defaults +0x20 = 0x80000,
//   +0x24 = 0x100000, +0x28 = 1, +0x2c = 0x10 and FailureHandler +0x38 = &the embedded default handler at +0x34).
// Shape: the handler waits are written as in the landed 0x00A03180 (`while (largest < size) { if (a) break; if (!b) break; }`,
//   rotated with the tests duplicated at the loop exits); the result of InternalAllocate is returned directly.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_PANEL_FAILURE_HANDLER
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

int PKCHandleBasedMemoryPool::Allocate(long* handle, long size)
{
    if (FailureHandler) {
        while (size > PoolSize - AllocatedSize) {
            if (!FailureHandler->HandleFailedAllocation(size))
                return 0;
        }
        while (LargestFreeArea < size) {
            if (PoolSize - AllocatedSize >= MaxFreeSizeBeforeDefrag + size)
                break;
            if (!FailureHandler->HandleFailedAllocation(size))
                break;
        }
        if (LargestFreeArea < size && !PartialDefragment(size)) {
            while (LargestFreeArea < size) {
                if (PoolSize - AllocatedSize >= MaxFreeSizeBeforeFailure + size)
                    break;
                if (!FailureHandler->HandleFailedAllocation(size))
                    break;
            }
            if (LargestFreeArea < size && !PartialDefragment(size)) {
                if (EnableFullDefragIfPartialFails)
                    Defragment();
                else
                    return 0;
            }
        }
    }
    return InternalAllocate(handle, size);
}
