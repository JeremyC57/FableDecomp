// void std::__adjust_heap<NGraphicAppearance::CMeshInfo *, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst>(NGraphicAppearance::CMeshInfo *, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst)
// Leaf: ??$__adjust_heap@PAVCMeshInfo@NGraphicAppearance@@HV12@VCSortPrimaryMeshesFirst@@@std@@YIXPAVCMeshInfo@NGraphicAppearance@@HHV12@VCSortPrimaryMeshesFirst@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004c2c70, 150 bytes (+ int3 padding).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
template void __fastcall std::__adjust_heap(NGraphicAppearance::CMeshInfo*, int, int, NGraphicAppearance::CMeshInfo, CSortPrimaryMeshesFirst);
