// PKCHandleBasedMemoryPool::CombineAdjacentAreas(CHeader* area) -- coalesce a freed area with its neighbours: when the next area (+0x1c) is free (state byte +0xe == 'N') it is merged into this one (0x00C27F80 with (area, next)), then when the previous area (+0x18) is free this area is merged into it and that merge's result returned; otherwise the area itself
// Leaf: ?CombineAdjacentAreas@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAV21@@Z
// Name: descriptive (libpk has no PDB or RTTI): Ego_r.pdb names this function CombineAdjacentAreas in the engine twin, CHandleBasedMemoryPool. That one takes a CHeader*& and returns
//   nothing; this one returns the merged area, which its callers 0x00C28690, 0x00C286F0 and 0x00C28870 spell already.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C282E0, length 64 bytes.
// Callees: 0x00C27F80 (`CombineAreas(first, second)`, thiscall, returns the surviving area). The chunk label (CLandscapeLayerMesh::OnPostRelocation) is propagated. Shape: the area in esi, `this` in edi, `ret 4`.
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

PKCHandleBasedMemoryPool::CHeader* PKCHandleBasedMemoryPool::CombineAdjacentAreas(CHeader* area)
{
    if (area->NextContiguous && area->NextContiguous->Status == 'N')
        CombineAreas(area, area->NextContiguous);
    if (area->PrevContiguous && area->PrevContiguous->Status == 'N')
        return CombineAreas(area->PrevContiguous, area);
    return area;
}
