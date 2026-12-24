// std::__copy_ptrs<EHeroAbility*, EHeroAbility*> (thunk to std::__copy<EHeroAbility*, EHeroAbility*, int>, 0x005F7B76)
// Leaf: ??$__copy_ptrs@PAW4EHeroAbility@@PAW41@@std@@YIPAW4EHeroAbility@@PAW41@00ABU__false_type@0@@Z
// Body: STLport 4.6 _algobase.h __copy_ptrs with the __false_type tag, as in the landed 0x005F82FB. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/EHeroAbility.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"

namespace std {
template <> EHeroAbility* FABLE_FASTCALL __copy<EHeroAbility*, EHeroAbility*, int>(EHeroAbility*, EHeroAbility*, EHeroAbility*, const random_access_iterator_tag&, int*);
template EHeroAbility* FABLE_FASTCALL __copy_ptrs<EHeroAbility*, EHeroAbility*>(EHeroAbility*, EHeroAbility*, EHeroAbility*, const __false_type&);
}
