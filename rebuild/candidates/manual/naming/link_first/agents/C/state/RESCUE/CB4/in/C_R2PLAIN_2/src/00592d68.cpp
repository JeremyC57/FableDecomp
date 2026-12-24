// std::__copy_ptrs<CFadeInFadeOutBase*, CFadeInFadeOutBase*> (thunk to std::__copy<CFadeInFadeOutBase*, CFadeInFadeOutBase*, int>, 0x005926CE)
// Leaf: ??$__copy_ptrs@PAVCFadeInFadeOutBase@@PAV1@@std@@YIPAVCFadeInFadeOutBase@@PAV1@00ABU__false_type@0@@Z
// Body: STLport 4.6 _algobase.h __copy_ptrs with the __false_type tag, as in the landed 0x005F82FB. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/CFadeInFadeOutBase.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"

namespace std {
template <> CFadeInFadeOutBase* FABLE_FASTCALL __copy<CFadeInFadeOutBase*, CFadeInFadeOutBase*, int>(CFadeInFadeOutBase*, CFadeInFadeOutBase*, CFadeInFadeOutBase*, const random_access_iterator_tag&, int*);
template CFadeInFadeOutBase* FABLE_FASTCALL __copy_ptrs<CFadeInFadeOutBase*, CFadeInFadeOutBase*>(CFadeInFadeOutBase*, CFadeInFadeOutBase*, CFadeInFadeOutBase*, const __false_type&);
}
