// std::__copy for C3DGeneratorObject -- STLport 4.6
// Leaf: ??$__copy@PAVC3DGeneratorObject@@PAV1@H@std@@YIPAVC3DGeneratorObject@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32170, 103 bytes (+ int3 padding), `ret 0Ch` (__fastcall: first in ecx,
//   Callee: CCharString::operator=(const CCharString&) @ 0x0099EFB0.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DGeneratorObject.h"
template C3DGeneratorObject* __fastcall std::__copy(C3DGeneratorObject*, C3DGeneratorObject*, C3DGeneratorObject*, const std::random_access_iterator_tag&, int*);
