// void std::__adjust_heap<NGraphicAppearance::CMeshInfo *, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesLast>(NGraphicAppearance::CMeshInfo *, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesLast)
// Leaf: ??$__adjust_heap@PAVCMeshInfo@NGraphicAppearance@@HV12@VCSortPrimaryMeshesLast@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@HHV12@VCSortPrimaryMeshesLast@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004c2d10, 152 bytes.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
template void __fastcall std::__adjust_heap(NGraphicAppearance::CMeshInfo*, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesLast);
