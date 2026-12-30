// std::__unguarded_linear_insert(NGraphicAppearance::CMeshInfo* last, NGraphicAppearance::CMeshInfo value, CSortPrimaryMeshesLast comp) -- STLport insertion step: shift elements up while comp(value, *next) holds, then drop value into the hole
// Leaf: ??$__unguarded_linear_insert@PAVCMeshInfo@NGraphicAppearance@@V12@VCSortPrimaryMeshesLast@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@V12@VCSortPrimaryMeshesLast@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C1F10, length 68 bytes, `ret 10h` (__fastcall /Gr algorithm TU: last in
// ecx, the 12-byte value and the 4-byte comparator on the stack).
// Callers: the inlined __linear_insert of __insertion_sort<CMeshInfo*, CSortPrimaryMeshesLast> (0x004C4B23, 0x004C5201; the landed 0x004C5190 names this callee).
// Label: the catalog "Insertion_MoveBackward_AndInsert_Inverted" is behavioural.
// Element (Ego_r.pdb): NGraphicAppearance::CMeshInfo { long Index; float SizeX; uchar PrimaryMesh:1; } -- 12-byte POD.
// Comparator: CSortPrimaryMeshesLast reads only its left operand (`!a.PrimaryMesh`: `not bl ; and bl,1`, as the landed __insertion_sort 0x004C5190),
// so the loop condition is invariant: VC7.1 evaluates it once (the bit, spilled to a dead frame byte) and the
// "true" arm becomes an unconditional backward copy loop (no exit, so esi is used without being saved); the
// "false" arm stores value at last.
#define FABLE_RETAIL_CMESHINFO_UNGUARDED_LINEAR_INSERT_BODY
#include "engine/NGraphicAppearance_CMeshInfo.h"
namespace std {
template void __fastcall __unguarded_linear_insert(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesLast);
}
