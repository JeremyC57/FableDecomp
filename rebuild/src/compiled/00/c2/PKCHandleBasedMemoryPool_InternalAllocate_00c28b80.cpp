// PKCHandleBasedMemoryPool::InternalAllocate(long* handle, long size) -- round the request up to 16 bytes, take the best-fit free area (FindFreeArea), unlink it, mark it taken ('T'), split off the tail (ResizeArea), count the allocation and its bytes (size + padding + the 0x20-byte header), refresh the largest-free-area word when the taken area was the largest, then give it a handle (InternalAllocateHandle): store the handle, point the handle slot at the area and the area back at its handle; 1 on success, 0 when no free area fits
// Leaf: ?InternalAllocate@PKCHandleBasedMemoryPool@@AAEHPAJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C28B80, length 147 bytes, `ret 8`.
// Callees: FindFreeArea(long) @ 0x00C27FD0, RemoveFreeArea(CHeader*) @ 0x00C27F50, ResizeArea(CHeader*, long) @ 0x00C28290
//   (catalog "Thiscall_BlockAllocationShrink"), UpdateLargestFreeArea() @ 0x00C28080, InternalAllocateHandle() @ 0x00C28A80
//   (all landed or named from their bodies). The only caller is Allocate @ 0x00C28C20 (the tail call at 0x00C28CEA).
// Name: the second (0x00C27xxx-0x00C28xxx) build of the pool; its 0x00A0xxxx twin is Ego_r.pdb
//   `?InternalAllocate@CHandleBasedMemoryPool@@AAE_NPAJK@Z` @ 0x00A030D0 (the same body with a bool result and an inline
//   RemoveFreeArea). This build returns a BOOL in eax (`mov eax,1` / `xor eax,eax`).
// Layout: libpk/PKCHandleBasedMemoryPool.h (engine/CHandleBasedMemoryPool.h is the Ego_r layout: FreeLists +0x38, Handles +0x438; this build has an
//   embedded default failure handler at +0x34, FailureHandler +0x38, FreeLists +0x3c and the handle table pointer at +0x440).
// Shape: the round-up is an unsigned `>> 4 << 4` (`shr ebp,4 ; shl ebp,4`); the was-largest flag is an int compare
//   (`sub ; neg ; sbb ; inc`, tested as a dword) taken before RemoveFreeArea; the handle slot is written through a
//   reference and the area's handle word is written THROUGH the slot (`slot.Header->Handle = *handle`): the slot address
//   is a common subexpression of the store and the (forwarded-away) re-read, so VC7.1 materialises it (`lea eax,[edx+eax*4]
//   ; mov [eax],edi`), then re-reads *handle into the dead eax; `area->Handle = ...` folds the address (145 v 147).
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

int PKCHandleBasedMemoryPool::InternalAllocate(long* handle, long size)
{
    size = (long)(((unsigned long)size + 15) / 16 * 16);
    CHeader* area = FindFreeArea(size);
    if (area) {
        int wasLargest = (area->Size == LargestFreeArea);
        RemoveFreeArea(area);
        area->Status = 'T';
        ResizeArea(area, size);
        ++NumAllocations;
        AllocatedSize += area->Padding + area->Size + (long)sizeof(CHeader);
        if (wasLargest)
            UpdateLargestFreeArea();
        long index = InternalAllocateHandle();
        *handle = index;
        CHandleInfo& slot = Handles[index];
        slot.Header = area;
        slot.Header->Handle = *handle;
        return 1;
    }
    return 0;
}
