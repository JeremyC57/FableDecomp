// void std::__push_heap<NGraphicAppearance::CMeshInfo *, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst>(NGraphicAppearance::CMeshInfo *, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst)
// Leaf: ??$__push_heap@PAVCMeshInfo@NGraphicAppearance@@HV12@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@HHV12@VCSortPrimaryMeshesFirst@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C1F80, 100 bytes, `ret 0x14`.  No callees.
// Called by the landed _Adjust_heap @ 0x004C2C70 (same instantiation; its model is reused here).
// Element: Ego_r.pdb NGraphicAppearance::CMeshInfo (0x0C) = long Index +0, float SizeX +4,
// uchar PrimaryMesh:1 +8.  CSortPrimaryMeshesFirst reads only its FIRST argument:
// `test byte ptr [parent+8],1 ; je` = pred(a, b) = a.PrimaryMesh.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 12-byte record
// by value and the empty comparator (4 + 12 + 4 = 0x14).  Element moves are three dword copies
// (implicit operator=: the bitfield word moves whole); the drop stores the three value words.
// Label note: egor_pdb_names maps 0x004C1F80 to CTCGraphicAppearance::GetDummyObjectAssumingObjectAt,
// which does not fit these bytes (a debug-build address collision).
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
template void __fastcall std::__push_heap(NGraphicAppearance::CMeshInfo*, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst);
