// std::__copy_ptrs(CFadeInFadeOutBase* first, last, result, __false_type) -- passes the range to std::__copy 0x005926CE
// Leaf: ??$__copy_ptrs@PAVCFadeInFadeOutBase@@PAV1@@std@@YIPAVCFadeInFadeOutBase@@PAV1@00ABU__false_type@0@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00592D68, 21 bytes.
// Body: the shared template of stlport/fable_containers.h, instantiated on the proven types. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CFadeInFadeOutBase.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"

namespace std {
template <> CFadeInFadeOutBase* FABLE_FASTCALL __copy<CFadeInFadeOutBase*, CFadeInFadeOutBase*, int>(CFadeInFadeOutBase*, CFadeInFadeOutBase*, CFadeInFadeOutBase*, const random_access_iterator_tag&, int*);
template CFadeInFadeOutBase* FABLE_FASTCALL __copy_ptrs<CFadeInFadeOutBase*, CFadeInFadeOutBase*>(CFadeInFadeOutBase*, CFadeInFadeOutBase*, CFadeInFadeOutBase*, const __false_type&);
}
