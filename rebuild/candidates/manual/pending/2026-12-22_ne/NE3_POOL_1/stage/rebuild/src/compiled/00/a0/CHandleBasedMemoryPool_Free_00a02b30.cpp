// CHandleBasedMemoryPool::Free(long handle) -- under the pool lock: mark the handle's area free, put it on its free list, account the allocation change, merge it with free physical neighbours (next, then previous) and push the handle slot onto the free-handle chain
// Leaf: ?Free@CHandleBasedMemoryPool@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A02B30, 201 bytes, `ret 4`.
// Callees: EnterCriticalSection / LeaveCriticalSection through their imports (0x0143FE0C / 0x0143FE10) when MultiThreaded,
//   CHandleBasedMemoryPool::InsertFreeArea @ 0x00A01DA0, CHandleBasedMemoryPool::CombineAreas(CHeader* first, CHeader*
//   second) @ 0x00A01E40 (both landed).
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names, retail layout).
// Shape: the handle slot's byte offset kept in ebp (`lea ebp,[ebx*4]`); the sizes are read back after InsertFreeArea
//   (which folded Padding into Size); NumAllocations is bumped on free as on allocation (retail behaviour); the slot is
//   cleared, then re-addressed as a CHandleInfo reference that is cleared again and given the old chain head.
//   The final MultiThreaded test reads `this` through a reference (`CHandleBasedMemoryPool* const& self = this`): the
//   FirstUnusedHandle store then stays before the MultiThreaded reload (a direct member read lets VC sink the store past
//   the load and the pops, since both are provably disjoint `this` offsets; through the reference they may alias).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::Free(long handle)
{
    if (MultiThreaded)
        EnterCriticalSection(&CriticalSection);
    CHeader* area = Handles[handle].Header;
    area->Status = 'N';
    area->Locked = 0;
    InsertFreeArea(area);
    ++NumAllocations;
    AllocatedSize -= area->Padding + area->Size + 0x20;
    if (area->NextContiguous && area->NextContiguous->Status == 'N')
        CombineAreas(area, area->NextContiguous);
    if (area->PrevContiguous && area->PrevContiguous->Status == 'N')
        CombineAreas(area->PrevContiguous, area);
    Handles[handle].Header = 0;
    CHandleInfo& slot = Handles[handle];
    slot.Header = 0;
    slot.NextFree = FirstUnusedHandle;
    FirstUnusedHandle = handle;
    CHandleBasedMemoryPool* const& self = this;
    if (self->MultiThreaded)
        LeaveCriticalSection(&self->CriticalSection);
}