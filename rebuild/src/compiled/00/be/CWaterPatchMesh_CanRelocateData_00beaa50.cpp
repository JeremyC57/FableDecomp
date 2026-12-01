// CWaterPatchMesh::CanRelocateData(long handle) const -- the mesh's blocks may be moved unless its landscape map (+0x04) is locked from memory freeing (CEngineLandscapeMap +0x5C)
// Leaf: ?CanRelocateData@CWaterPatchMesh@@EBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEAA50, 18 bytes, thiscall, `ret 4`; reached only through vftable slot 2.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 2 of vftable 0x012A8134, RTTI .?AVCWaterPatchMesh@@): the self's class onto
//   engine/CWaterPatchMesh.h (FABLE_RETAIL_CWATERPATCHMESH, declaration line 76: private virtual const, slot 2) as the landed slot 1 row
//   0x00BEAB20's declaration names it; Ego_r.pdb 0x00AA2760 / FableWin.pdb 0x02E682F0 ?CanRelocateData@CWaterPatchMesh@@EBE_NJ@Z. Second check
//   (NF542-2): Ego_r's vftable 0x010BA1F0 and FableWin's 0x0447685C put this member at slot 2 after RelocateData (slot 1, agree_pdb,
//   `ret 10h`: a different N), the deleting destructor at slot 0; FableWin's body calls CEngineLandscapeMap::IsLockedFromMemoryFreeing, which
//   retail reads in place (+0x5C; Ego_r +0x60). Was the stand-in ?CanRelocateData@CEngineLandscapePatch@@QBE_NJ@Z on the candidates header.
// Layout: CEngineLandscapeMap from its quarantined engine header engine/_quarantine/CEngineLandscapeMap.h (NF563-3: a quarantined header
//   counts as existing; MemoryFreeingLocked asserted at retail +0x5C, Ego_r +0x60), read directly as the landed 0x00BFD390 / 0x00BFDDB0 do.
#define FABLE_RETAIL_CWATERPATCHMESH
#include "engine/CWaterPatchMesh.h"

#include "engine/_quarantine/CEngineLandscapeMap.h"   // NF565 (NF563-3): the quarantined engine header (MemoryFreeingLocked +0x5C, asserted); was a row-local one-member model

bool CWaterPatchMesh::CanRelocateData(long handle) const
{
    return Map->MemoryFreeingLocked == false;
}
