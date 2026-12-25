// std::__copy_ptrs<const std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*> (thunk to std::__copy<const std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, int>, 0x005F7C3A)
// Leaf: ??$__copy_ptrs@PBU?$pair@JW4EHeroAbility@@@std@@PAU12@@std@@YIPAU?$pair@JW4EHeroAbility@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Body: STLport 4.6 _algobase.h __copy_ptrs with the __false_type tag, as in the landed 0x005F82FB. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/EHeroAbility.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"

namespace std {
template <> std::pair<long, EHeroAbility>* FABLE_FASTCALL __copy<const std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, int>(const std::pair<long, EHeroAbility>*, const std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, const random_access_iterator_tag&, int*);
template std::pair<long, EHeroAbility>* FABLE_FASTCALL __copy_ptrs<const std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*>(const std::pair<long, EHeroAbility>*, const std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, const __false_type&);
}
