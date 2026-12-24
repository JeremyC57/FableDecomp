// std::__uninitialized_copy(CTextureManagerPoolInfo* first, CTextureManagerPoolInfo* last, CTextureManagerPoolInfo* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result (placement new per element), return the end
// Leaf: ??$__uninitialized_copy@PAVCMapwhoLevelInfo@NThingMap@@PAV12@@std@@YIPAVCMapwhoLevelInfo@NThingMap@@PAV12@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085DB50, 62 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Identity: caller 0085e200 std::vector<CTextureManagerPoolInfo>::_M_insert_overflow; caller 0085e200 std::vector<CTextureManagerPoolInfo>::_M_insert_overflow; binder ??$__uninitialized_copy@PAVCTextureManagerPoolInfo@@PAV1@@std@@YIPAVCTextureManagerPoolInfo@@PAV1@00ABU__false_type@0@@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CTextureManagerPoolInfo.
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"
typedef NThingMap::CMapwhoLevelInfo TLevelInfo;
template TLevelInfo* __fastcall std::__uninitialized_copy(TLevelInfo*, TLevelInfo*, TLevelInfo*, const std::__false_type&);
