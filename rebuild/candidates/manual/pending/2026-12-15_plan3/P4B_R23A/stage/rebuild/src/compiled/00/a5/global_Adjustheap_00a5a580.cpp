// _global::_Adjust_heap(float*, long, long, float, SFloatLess) -- Dinkumware heap sift-down over a float array (less-than), then _Push_heap @ 0x00A586D0
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAMHMU?$less@M@std@@@std@@YIXPAMHHMU?$less@M@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5A580, 82 bytes.
// Callee: 0x00A586D0 _Push_heap (same instantiation).  Link-time __fastcall: first in ecx, hole in
// edx, then bottom, the float value (one dword slot) and the empty comparator; `ret 0xc`.
// The propagated label (CAStarState** / CAStarStateTotalGreaterThan) is wrong: the elements are
// 4-byte floats compared directly (`fld [first+idx*4] ; fcomp [first+idx*4-4] ; test ah,5 ; jp`
// = `first[idx] < first[idx-1]`), i.e. a max-heap of floats under a less-than predicate.
// Shape: VC7.1 <algorithm> `_Adjust_heap`; the bottom case reuses idx (`first[idx - 1]`).
// PLAN5 round 23 (agent B, kit P4B_R23A): the local stand-in models above are retired. The row is the STLport 4.6 _heap.c
//   __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall) on
//   std::less<float> of the shared stlport header (the local SFloatLess model is retired).
//   Its own spelling is the ??$__adjust_heap one its STLport callers bind; leaf COMDAT equal to HEAD under the __push_heap
//   pair; the __push_heap is emitted out of line as in retail (callee address in the header comment).
#define FABLE_RETAIL_STLP_DECAL_HEAP

#include "stlport/fable_containers.h"
template void std::__adjust_heap(float*,int,int,float,std::less<float >);
