// std::make_heap(pair<long, EHeroAbility>* first, pair<long, EHeroAbility>* last, CKeyPairCompareLess<long, EHeroAbility> comp) -- STLport 4.6 _heap.c front end:
//   __make_heap(first, last, comp, (value_type*)0, (ptrdiff_t*)0), out of line and __fastcall in this /Os TU (`push 0 ; push 0 ; push comp ; call ; ret 4`)
// Leaf: ??$make_heap@PAU?$pair@JW4EHeroAbility@@@std@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@0V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z
// Name: Ego_r.pdb + FableWin.pdb. Retail: Fable.exe @ 0x005F93C1, 16 bytes, unaligned. Callee: __make_heap<pair<long, EHeroAbility>*, ..> 0x005F8DB7 (landed under
//   that exact spelling; was the made-up ?del_helper@@YGXPAXHH@Z). Caller: the landed __partial_sort 0x005F9D4E binds this spelling.
// Shape: the shared header's FABLE_RETAIL_STLP_MAKE_HEAP_FRONT_BODY front end (landed 0x004E36C3 form), explicitly instantiated.
//   Was the made-up ?operator_delete@@YGXPAX@Z (shared with the twin front end 0x005F93E6).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAKE_HEAP_FRONT_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EHeroAbility.h"
template void __fastcall std::make_heap(std::pair<long,EHeroAbility>*,std::pair<long,EHeroAbility>*,CKeyPairCompareLess<long,EHeroAbility>);
