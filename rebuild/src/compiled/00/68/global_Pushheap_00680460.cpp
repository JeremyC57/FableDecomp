// _global::_Push_heap(SPair*, long, long, SPair, SLess) -- heap sift-up for 8-byte (long key, dword value) pairs
// Leaf: ??$__push_heap@PAU?$pair@W4EReactionSpeechType@@J@std@@HU12@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@std@@YIXPAU?$pair@W4EReactionSpeechType@@J@0@HHU10@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00680460, 79 bytes, `ret 0x10`.  No callees.
// Called by the landed _Adjust_heap @ 0x00680750 (same instantiation; its model is reused here).
// Label correction: the propagated pair<float,EConversationAttitude> label is wrong -- the compare is
// a SIGNED dword `cmp [parent],ebx ; jge` (value.first loaded once into ebx), so the key is a long.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the pair by value
// (8 bytes) and the empty comparator (4 + 8 + 4 = 0x10).  Moves are two dword copies; the drop
// stores ebx and the value's second word.  Byte twin of 0x004CB640.
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EReactionSpeechType.h"
template void __fastcall std::__push_heap(std::pair<EReactionSpeechType, long>*, int, int, std::pair<EReactionSpeechType, long>, CKeyPairCompareLess<EReactionSpeechType, long>);
