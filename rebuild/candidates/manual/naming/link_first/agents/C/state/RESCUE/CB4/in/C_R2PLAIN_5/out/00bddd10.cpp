// CLocalDetailCacheMap::CQuadTreeElement::CanRelocateData(long blockType) const -- the element's memory may be moved unless its cache map is locked against relocation
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDD10, length 17 bytes.
// Leaf: ?CanRelocateData@CQuadTreeElement@CLocalDetailCacheMap@@UBE_NJ@Z
// No callees. Name: vtable 0x012A7DF0 slot 2; FableWin.pdb gives the element's CMovableResource overrides
// ?RelocateData@CQuadTreeElement@CLocalDetailCacheMap@@UAEXJPAX0J@Z and
// ?CanRelocateData@CQuadTreeElement@CLocalDetailCacheMap@@UBE_NJ@Z (const, one long argument: `ret 4`, unused).
// Layout: Ego_r.pdb CQuadTreeElement (as the landed OnPostRelocation 0x00BDDCB0): Map (CLocalDetailCacheMap*)
// +0x28; the map's first member is bool LockedFromMemoryRelocation (engine/CLocalDetailCacheMap.h).
// Shape: `return !Map->LockedFromMemoryRelocation;` -- the byte loaded into dl, `xor ecx,ecx ; test ; sete cl`,
// copied to al.
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_QUADTREE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CLocalDetailCacheMap.h"

bool CLocalDetailCacheMap::CQuadTreeElement::CanRelocateData(long blockType) const
{
    return !Map->LockedFromMemoryRelocation;
}
