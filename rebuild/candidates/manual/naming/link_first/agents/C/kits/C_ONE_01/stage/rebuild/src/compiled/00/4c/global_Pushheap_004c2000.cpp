// void std::__push_heap<NGraphicAppearance::CMeshInfo *, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesLast>(NGraphicAppearance::CMeshInfo *, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesLast)
// Leaf: ??$__push_heap@PAVCMeshInfo@NGraphicAppearance@@HV12@VCSortPrimaryMeshesLast@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@HHV12@VCSortPrimaryMeshesLast@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C2000, 105 bytes, `ret 0x14`.  No callees.
// Called by the landed _Adjust_heap @ 0x004C2D10 (same instantiation; its model is reused here).
// Element: Ego_r.pdb NGraphicAppearance::CMeshInfo (0x0C) = long Index +0, float SizeX +4,
// uchar PrimaryMesh:1 +8.  CSortPrimaryMeshesLast reads only its FIRST argument:
// `mov cl,[parent+8] ; not cl ; test cl,1 ; je` = pred(a, b) = !a.PrimaryMesh.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 12-byte record
// by value and the empty comparator (4 + 12 + 4 = 0x14).  Element moves are three dword copies
// (implicit operator=: the bitfield word moves whole); the drop stores the three value words.
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
template void __fastcall std::__push_heap(NGraphicAppearance::CMeshInfo*, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesLast);
