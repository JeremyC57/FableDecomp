// CHandleBasedMemoryPool::CombineAdjacentAreas(CHeader*& area) -- merge the area with its free physical successor, then with its free physical predecessor (the merged area becomes the predecessor, written back through the pointer)
// Leaf: ?CombineAdjacentAreas@CHandleBasedMemoryPool@@AAEXAAPAVCHeader@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A02470, length 80 bytes.
// Callees: CHandleBasedMemoryPool::CombineAreas(CHeader* first, CHeader* second) @ 0x00A01E40 (twice, on `this`). Shape: the area re-read through the argument after the first merge,
// the type byte compared with 'N' (0x4E), `this` in ebp, the predecessor in esi and stored back, `ret 4`.
// Model: the shared engine/CHandleBasedMemoryPool.h (nested CHeader with the Ego_r.pdb member names, retail layout).
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_DEFRAG
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREELISTS
#include "engine/CHandleBasedMemoryPool.h"

void CHandleBasedMemoryPool::CombineAdjacentAreas(CHeader*& area)
{
    CHeader* next = area->NextContiguous;
    if (next && next->Status == 'N')
        CombineAreas(area, next);
    CHeader* prev = area->PrevContiguous;
    if (prev && prev->Status == 'N') {
        CombineAreas(prev, area);
        area = prev;
    }
}
