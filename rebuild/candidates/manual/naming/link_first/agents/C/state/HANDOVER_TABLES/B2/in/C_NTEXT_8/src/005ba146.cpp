// std::__uninitialized_copy(EClothingSuitPart* first, EClothingSuitPart* last, EClothingSuitPart* result, const __false_type&) -- STLport 4.6: copy the clothing parts one by one into raw memory, return the end
// Leaf: ??$__uninitialized_copy@PAW4EClothingSuitPart@@PAW41@@std@@YIPAW4EClothingSuitPart@@PAW41@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BA146, length 31 bytes, `ret 8`.
// Form: as row 0x005F79BD (the same template function, other types), shared headers.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/EClothingSuitPart.h"
template EClothingSuitPart* __fastcall std::__uninitialized_copy(EClothingSuitPart*, EClothingSuitPart*, EClothingSuitPart*, const std::__false_type&);
