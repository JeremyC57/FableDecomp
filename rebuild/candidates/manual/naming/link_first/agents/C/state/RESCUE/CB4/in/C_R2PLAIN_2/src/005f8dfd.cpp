// std::__copy_backward_aux<std::pair<long, EHeroAbility>*, std::pair<long, EHeroAbility>*> (thunk to std::__copy_backward, 0x005F7E23)
// Leaf: ??$__copy_backward_aux@PAU?$pair@JW4EHeroAbility@@@std@@PAU12@@std@@YIPAU?$pair@JW4EHeroAbility@@@0@PAU10@00ABU__false_type@0@@Z
// Body: STLport 4.6 _algobase.h __copy_backward_aux with the __false_type tag; the __copy_backward_ptrs copy of the same types is 0x005F870C.
// Name: descriptive; the bytes fit __copy_backward_ptrs and __copy_backward_aux, and the first has its copy at 0x005F870C.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/EHeroAbility.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"

namespace std {
template <class BidirectionalIter1, class BidirectionalIter2>
BidirectionalIter2 FABLE_FASTCALL __copy_backward_aux(BidirectionalIter1 first, BidirectionalIter1 last, BidirectionalIter2 result, const __false_type&)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}
template <> pair<long, EHeroAbility>* FABLE_FASTCALL __copy_backward<pair<long, EHeroAbility>*, pair<long, EHeroAbility>*, int>(pair<long, EHeroAbility>*, pair<long, EHeroAbility>*, pair<long, EHeroAbility>*, const random_access_iterator_tag&, int*);
template pair<long, EHeroAbility>* FABLE_FASTCALL __copy_backward_aux<pair<long, EHeroAbility>*, pair<long, EHeroAbility>*>(pair<long, EHeroAbility>*, pair<long, EHeroAbility>*, pair<long, EHeroAbility>*, const __false_type&);
}
