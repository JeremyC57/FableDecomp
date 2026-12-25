// std::__copy_backward_ptrs<std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*> (thunk to std::__copy_backward<std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, int>, 0x005F7E23)
// Leaf: ??$__copy_backward_ptrs@PAU?$pair@JW4EHeroAbility@@@std@@PAU12@@std@@YIPAU?$pair@JW4EHeroAbility@@@0@PAU10@00ABU__false_type@0@@Z
// Body: STLport 4.6 _algobase.h __copy_backward_ptrs with the __false_type tag, as in the landed 0x005F82FB. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/EHeroAbility.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30      // the __copy helpers as __fastcall COMDATs
#include "stlport/fable_containers.h"

namespace std {
template <> std::pair<long, EHeroAbility>* FABLE_FASTCALL __copy_backward<std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, int>(std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, const random_access_iterator_tag&, int*);
template std::pair<long, EHeroAbility>* FABLE_FASTCALL __copy_backward_ptrs<std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*>(std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*, const __false_type&);
}
