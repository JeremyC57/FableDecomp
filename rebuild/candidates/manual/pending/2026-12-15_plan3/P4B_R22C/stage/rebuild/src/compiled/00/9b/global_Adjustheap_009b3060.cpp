// _global::_Adjust_heap(SKeyedPair*, long, long, SKeyedPair, SKeyLess) -- Dinkumware heap sift-down for 8-byte (unsigned long key, dword value) pairs ordered by an UNSIGNED less-key comparator, then _Push_heap @ 0x009B1D80
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@KK@std@@HU12@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@HHU10@V?$CKeyPairCompareLess@KK@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009b3060, 106 bytes.
// Callee: 0x009B1D80 _Push_heap (same instantiation).  first arrives in ecx, hole in edx (link-time
// __fastcall); bottom, the pair by value (8 bytes, built in its argument slot by the user copy
// constructor: `sub esp,8 ; mov eax,esp`) and the empty comparator (4-byte slot) follow (`ret 10h`).
// Shape: VC7.1 <algorithm> `_Adjust_heap`: idx = 2*idx+2, step to the left child when
// pred(right, left), take the lone child at the bottom, push the saved value back up.  The compare
// is an UNSIGNED `cmp ; jae` (key < key) over an 8-byte element: a (unsigned long key, dword value)
// pair.  The propagated label pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<..>>
// cannot be right as written: the PDB gives CParticleUpdateParamDesc<ulong,ulong> 12 bytes, which
// would make a 16-byte element; the 8-byte stride says the second member is a single dword.
// PLAN5 round 22 (agent B, kit P4B_R22C): the local SPair / SLess / FableHeap pair and comparator models are retired. The
//   row is the STLport 4.6 _heap.c __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall)
//   on the shared stlport std::pair and the engine comparator header (CVectorMap.h / CKeyPairCompareGreater.h). Its own spelling is the
//   ??$__adjust_heap one its partial_sort and sort_heap callers bind; leaf COMDAT equal to HEAD under the __push_heap pair; the __push_heap
//   is emitted out of line as in retail (callee address in the header comment).
#define FABLE_RETAIL_STLP_DECAL_HEAP

#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
template void std::__adjust_heap(std::pair<unsigned long,unsigned long >*,int,int,std::pair<unsigned long,unsigned long >,CKeyPairCompareLess<unsigned long,unsigned long >);
