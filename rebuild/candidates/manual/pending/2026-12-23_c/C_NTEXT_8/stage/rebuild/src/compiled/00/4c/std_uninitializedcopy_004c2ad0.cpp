// std::__uninitialized_copy(NGraphicAppearance::CMeshInfo* first, NGraphicAppearance::CMeshInfo* last, NGraphicAppearance::CMeshInfo* result, const __false_type&) -- copy-construct a range of 12-byte elements into raw storage
// Leaf: ??$__uninitialized_copy@PAVCMeshInfo@NGraphicAppearance@@PAV12@@std@@YIPAVCMeshInfo@NGraphicAppearance@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C2AD0, 56 bytes, `__fastcall` (/Gr: first in ecx, last in edx), `ret 8`.
// Identity: callers vector<NGraphicAppearance::CMeshInfo>::reserve 0x004C46C0 (landed).
// Shape (family K113, representative 0x004C2AD0): STLport 4.6 __uninitialized_copy(..., const __false_type&): the null-tested
//   placement copy (`test eax,eax ; je`), the trivially copied element as three dword moves.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NGraphicAppearance_CMeshInfo.h"
template NGraphicAppearance::CMeshInfo* FABLE_FASTCALL std::__uninitialized_copy<NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*>(NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, NGraphicAppearance::CMeshInfo*, const std::__false_type&);
