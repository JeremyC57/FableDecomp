// CHandleBasedMemoryPool::CombineAreas(CHeader* first, CHeader* second) -- merge two physically adjacent areas: unlink both from their free lists, splice `second` out of the physical chain, grow `first` by second's size plus its 32-byte header, mark it free and re-insert it
// Leaf: ?CombineAreas@CHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A01E40, length 141 bytes.
// Callees: CHandleBasedMemoryPool::InsertFreeArea(CHeader*) @ 0x00A01DA0.
// Shape: the free-list unlink is an inline helper applied to each area (null back-link and 'N' type test, type
// cleared before the link store, the successor's back link re-pointed, both links zeroed); 'N' lives in cl and
// zero in ebx for the whole body. The size grows by `second->Size + sizeof(CHeader)` (the 0x20 added to the
// second size first).
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::CombineAreas(CHeader* first, CHeader* second)
{
    RemoveFreeArea(first);
    RemoveFreeArea(second);
    CHeader* next = second->NextContiguous;
    first->NextContiguous = next;
    if (next)
        next->PrevContiguous = first;
    first->Size += second->Size + sizeof(CHeader);
    first->Status = 'N';
    InsertFreeArea(first);
}