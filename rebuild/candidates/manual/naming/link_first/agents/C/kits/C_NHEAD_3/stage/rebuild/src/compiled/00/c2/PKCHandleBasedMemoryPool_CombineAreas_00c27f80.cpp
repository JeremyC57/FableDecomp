// PKCHandleBasedMemoryPool::CombineAreas(CHeader* first, CHeader* second) -- merge two physically adjacent free areas: take both off the free lists, splice the second out of the physical chain, grow the first by the second's size plus its header, mark it free, re-insert it and return it
// Leaf: ?CombineAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@0@Z
// Name: descriptive (libpk has no PDB or RTTI): Ego_r.pdb names this function CombineAreas in the engine twin, CHandleBasedMemoryPool.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27F80, 74 bytes (`ret 8`). The libpk build of the engine's
//   CHandleBasedMemoryPool::CombineAreas (engine copy 0x00A01E40, which returns void and inlines the free-list unlink);
//   the manifest's "CHandleBasedMemoryPool_MergeBlocks" is descriptive.
// Callees: RemoveFreeArea @ 0x00C27F50 (out of line here, landed), InsertFreeArea @ 0x00C27EF0 (landed).
// Shape: `this` in edi with `mov ecx,edi` before each call; the size grows by `second->Size + sizeof(CHeader)`
//   (the 0x20 added to the second size first); the 'N' store sits between the push and the InsertFreeArea call.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

PKCHandleBasedMemoryPool::CHeader* PKCHandleBasedMemoryPool::CombineAreas(CHeader* first, CHeader* second)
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
    return first;
}
