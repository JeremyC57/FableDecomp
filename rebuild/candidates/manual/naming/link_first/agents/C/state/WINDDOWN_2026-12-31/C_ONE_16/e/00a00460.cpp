// std::__copy_backward_ptrs(first, last, result, __false_type) for CGraphicInfo -- STLport 4.6: assign from the last element to the first
// Leaf: ??$__copy_backward_ptrs@PAVCGraphicInfo@@PAV1@@std@@YIPAVCGraphicInfo@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A00460, 108 bytes.
// Caller: vector::_M_fill_insert 0x00A01290.
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfo.h"
template CGraphicInfo* __fastcall std::__copy_backward_ptrs<CGraphicInfo*, CGraphicInfo*>(CGraphicInfo*, CGraphicInfo*, CGraphicInfo*, const std::__false_type&);
