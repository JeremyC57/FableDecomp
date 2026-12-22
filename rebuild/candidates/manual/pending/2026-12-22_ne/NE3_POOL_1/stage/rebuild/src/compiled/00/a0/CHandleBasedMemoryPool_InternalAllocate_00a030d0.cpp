// CHandleBasedMemoryPool::InternalAllocate(long* handle, unsigned long size) -- round the size up to 16, take a fitting free area off its free list, mark it taken and trim it, account the allocation, refresh the largest-free-area cache when the largest one was used, then hand out a handle slot pointing at the area
// Leaf: ?InternalAllocate@CHandleBasedMemoryPool@@AAE_NPAJK@Z
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint; ruling R11 tier B + caller match): ?InternalAllocate@CHandleBasedMemoryPool@@AAE_NPAJK@Z (private, the
//   handle by pointer) is in the Ego_r and FableWin name sets. Placement: Ego_r object order, name-blind, and the caller match: the landed
//   CHandleBasedMemoryPool::Allocate 0x00A03180 calls this address, and its FableWin proc calls the hint at the same call position (2 of 3).
//   Was ?InternalAllocate@CHandleBasedMemoryPool@@QAE_NAAJK@Z (public, by reference; the caller already bound the pointer form).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A030D0, 176 bytes, `ret 8`.
// Callees: CHandleBasedMemoryPool::FindFreeArea(long size) @ 0x00A01ED0, ResizeArea @ 0x00A02410,
//   UpdateLargestFreeArea @ 0x00A01F80, InternalAllocateHandle @ 0x00A03040 (the last three landed).
// Layout: Ego_r.pdb CHandleBasedMemoryPool names; engine/CHandleBasedMemoryPool.h gives Handles a 16-byte CArray, retail's
//   is 12 bytes (landed ValidateResources 0x00A02AD0 / InternalAllocateHandle 0x00A03040), so everything after +0x438
//   sits 4 bytes lower in retail (FirstUnusedHandle +0x444, CriticalSection +0x44c) and `this` is modelled locally.
//   CHeader is the Ego_r.pdb 32-byte record; CHandleInfo the 4-byte union {Header, NextFree}.
// Shape: the rounding is the unsigned `(size + 15) / 16 * 16` (`shr 4 ; shl 4`); the "was it the largest" test is a bool
//   taken before the free-list unlink (`sete bl`); the unlink is the inline CHeader member shared with MoveArea; the
//   handle is written through the reference and re-read for the area's Handle field; the success path is the `if (area)`
//   body with `return false` after it (an early `if (!area) return false;` places the failure exit first).
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_RESIZEAREA
#include "engine/CHandleBasedMemoryPool.h"

bool CHandleBasedMemoryPool::InternalAllocate(long* handle, unsigned long size)
{
    size = (size + 15) / 16 * 16;
    CHeader* area = FindFreeArea(size);
    if (area) {
        bool wasLargest = area->Size == LargestFreeArea;
        RemoveFreeArea(area);
        area->Status = 'T';
        ResizeArea(area, size);
        ++NumAllocations;
        AllocatedSize += area->Padding + area->Size + 0x20;
        if (wasLargest)
            UpdateLargestFreeArea();
        *handle = InternalAllocateHandle();
        Handles[*handle].Header = area;
        area->Handle = *handle;
        return true;
    }
    return false;
}