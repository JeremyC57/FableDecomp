// std::__unguarded_linear_insert(NGraphicAppearance::CMeshInfo* last, NGraphicAppearance::CMeshInfo value, CSortPrimaryMeshesFirst comp) -- STLport insertion step: shift elements up while comp(value, *next) holds, then drop value into the hole
// Leaf: ??$__unguarded_linear_insert@PAVCMeshInfo@NGraphicAppearance@@V12@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@V12@VCSortPrimaryMeshesFirst@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C1EC0, length 66 bytes, `ret 10h` (__fastcall /Gr algorithm TU: last in
// ecx, the 12-byte value and the 4-byte comparator on the stack).
// Callers: the inlined __linear_insert of __insertion_sort<CMeshInfo*, CSortPrimaryMeshesFirst> (0x004C4AC0, 0x004C516D).
// Label: the catalog "Insertion_MoveBackward_AndInsert" is behavioural.
// Element (Ego_r.pdb): NGraphicAppearance::CMeshInfo { long Index; float SizeX; uchar PrimaryMesh:1; } -- 12-byte POD.
// Comparator: CSortPrimaryMeshesFirst reads only its left operand (`a.PrimaryMesh`, as the landed _Push_heap 0x004C1F80),
// so the loop condition is invariant: VC7.1 evaluates it once (the bit, spilled to a dead frame byte) and the
// "true" arm becomes an unconditional backward copy loop (no exit, so esi is used without being saved); the
// "false" arm stores value at last.
#define FABLE_RETAIL_CMESHINFO_UNGUARDED_LINEAR_INSERT_BODY
#include "engine/NGraphicAppearance_CMeshInfo.h"
namespace std {
template void __fastcall __unguarded_linear_insert(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst);
}
