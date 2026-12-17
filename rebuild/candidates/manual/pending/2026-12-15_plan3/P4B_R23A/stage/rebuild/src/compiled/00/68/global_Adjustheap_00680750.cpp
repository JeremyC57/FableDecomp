// _global::_Adjust_heap(SPair*, long, long, SPair, SLess) -- Dinkumware heap sift-down for 8-byte (long key, dword value) pairs, then _Push_heap @ 0x00680460
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@W4EReactionSpeechType@@J@std@@HU12@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@std@@YIXPAU?$pair@W4EReactionSpeechType@@J@0@HHU10@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00680750, 106 bytes (+ int3 padding).
// Callee: 0x00680460 _Push_heap (same instantiation).  Caller: 0x00680E00 sort_heap (landed),
// which passes first in ecx, hole in edx (link-time __fastcall), then bottom, the pair by value
// (8 bytes, built in its slot by the user copy constructor) and the empty comparator (4-byte slot).
// Shape: VC7.1 <algorithm> `_Adjust_heap`: walk the hole down to the larger child while
// `idx = 2*idx+2 < bottom` (`lea eax,[eax+eax+2]`), take the only child at the bottom, then push
// the saved value back up from `top`.  The comparison is a SIGNED dword `jge`, so the key is a
// long, not a float as the propagated label pair<float,EConversationAttitude> says.
// PLAN5 round 23 (agent B, kit P4B_R23A): the local stand-in models above are retired. The row is the STLport 4.6 _heap.c
//   __adjust_heap by explicit instantiation (FABLE_RETAIL_STLP_DECAL_HEAP body; /Gr makes it __fastcall) on
//   the shared stlport std::pair and the engine comparator header (CVectorMap.h, CKeyPairCompareLess).
//   Its own spelling is the ??$__adjust_heap one its STLport callers bind; leaf COMDAT equal to HEAD under the __push_heap
//   pair; the __push_heap is emitted out of line as in retail (callee address in the header comment).
#define FABLE_RETAIL_STLP_DECAL_HEAP

#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EReactionSpeechType.h"
template void std::__adjust_heap(std::pair<EReactionSpeechType,long >*,int,int,std::pair<EReactionSpeechType,long >,CKeyPairCompareLess<EReactionSpeechType,long >);
