// PKCHandleBasedMemoryPool::Free(long handle) -- release one allocation: mark its area free and put it on the free list, count the release and take the area's bytes (header, payload and padding) off the allocated size, merge it with free neighbours and push the handle onto the free-handle chain
// Leaf: ?Free@PKCHandleBasedMemoryPool@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28690, 82 bytes, thiscall `ret 4`. Callers 0x00C221CC, 0x00C22226, 0x00C261C6,
//   0x00C263D5, 0x00C265D5 (the libpk sample / stream owners). The libpk build of the engine's CHandleBasedMemoryPool::Free
//   (Ego_r.pdb `?Free@CHandleBasedMemoryPool@@QAEXJ@Z`, engine copy 0x00A02B30 landed) on this library's pool (vtable
//   0x012B4098, owner decision 2026-10-31): no critical section, no Locked clear, and the neighbour merge is the pool's
//   CombineAdjacentAreas instead of two CombineAreas calls.
// Callees: InsertFreeArea @ 0x00C27EF0, CombineAdjacentAreas(CHeader*) @ 0x00C282E0,
//   InternalFreeHandle(long) @ 0x00C28610 (all landed).
// Layout: this library's pool (landed MoveArea 0x00C28580 / InternalFreeHandle 0x00C28610): the handle table is a VC7.1 Dinkumware
//   vector at +0x43C (_Myfirst +0x440) after the free lists at +0x3C (libpk/PKCHandleBasedMemoryPool.h).
// Shape: operator[] = `*(begin() + _Pos)` keeps the dead `lea eax,[eax+ebx*4]`; the sizes are read back after
//   InsertFreeArea (which folds the padding into the size); `-0x20 - Padding - Size` is one subtraction chain added to the
//   allocated size read before the count bump.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

void PKCHandleBasedMemoryPool::Free(long handle)
{
    CHeader* area = Handles[handle];
    area->Status = 'N';
    InsertFreeArea(area);
    ++NumAllocations;
    AllocatedSize -= area->Padding + area->Size + 0x20;
    CombineAdjacentAreas(area);
    InternalFreeHandle(handle);
}
