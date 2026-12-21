// std::make_heap(pair<long, long>* first, pair<long, long>* last, CKeyPairCompareLess<long, long> comp) -- STLport 4.6 _heap.c front end:
//   __make_heap(first, last, comp, (value_type*)0, (ptrdiff_t*)0), out of line and __fastcall in this /Os TU (`push 0 ; push 0 ; push comp ; call ; ret 4`)
// Leaf: ??$make_heap@PAU?$pair@JJ@std@@V?$CKeyPairCompareLess@JJ@@@std@@YIXPAU?$pair@JJ@0@0V?$CKeyPairCompareLess@JJ@@@Z
// Name: FableWin.pdb (one PDB). Retail: Fable.exe @ 0x005F93E6, 16 bytes, unaligned. Callee: __make_heap<pair<long, long>*, ..> 0x005F8E12 (landed under
//   that exact spelling; was the made-up ?del_helper_005f8e12@@YGXPAXHH@Z). Caller: the landed __partial_sort 0x005F9DA3 binds this spelling.
// Shape: the shared header's FABLE_RETAIL_STLP_MAKE_HEAP_FRONT_BODY front end (landed 0x004E36C3 form), explicitly instantiated.
//   Was the made-up ?operator_delete@@YGXPAX@Z (shared with the twin front end 0x005F93C1).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAKE_HEAP_FRONT_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
template void __fastcall std::make_heap(std::pair<long,long>*,std::pair<long,long>*,CKeyPairCompareLess<long,long>);
