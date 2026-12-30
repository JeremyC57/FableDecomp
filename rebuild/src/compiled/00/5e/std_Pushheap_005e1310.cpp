// std::__push_heap(std::pair<unsigned long,CAnimationEntry>* first, int hole, int top, std::pair<unsigned long,CAnimationEntry> val, CKeyPairCompareLess<unsigned long,CAnimationEntry> pred) -- percolate a CRC-keyed animation entry up a max-heap, then release the by-value entry's component map
// Leaf: ??$__push_heap@PAU?$pair@KVCAnimationEntry@@@std@@HU12@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@HHU10@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z
// Retail: Fable.exe @ 0x005E1310, 237 bytes (/O2). No direct calls: the component map's virtual slot 1
// (destroy on the last reference) is the only callee.
// Shape: STLport `__push_heap` (`hole > top` test, rotated loop) over a 20-byte element
// (`lea eax,[ebx+ebx*4]` * 4): unsigned long key +0, CAnimationEntry +4 (Ego_r.pdb: BankIndex,
// CDefString AnimName, GroupName, CIVCountedPointer<CAnimComponentMap> Components), as labelled. The
// implicit pair/entry operator= moves four dwords and then runs the intrusive CIVCountedPointer
// assignment (release the old object: `dec [obj+4]`, slot 1 at zero, store 0; adopt and add a
// reference) -- both sites expanded inline, as in the landed __copy_backward 0x005E0E70 of this TU.
// The key test is UNSIGNED (`jae`); the by-value entry's pointer is released at the end without a
// zero store (its destructor). /Gr: first=ecx, hole=edx; `ret 1Ch` = top + 20-byte pair + comparator.
// Flags: /Gr
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> TElem;
template void std::__push_heap(TElem*, int, int, TElem, CKeyPairCompareLess<unsigned long, CAnimationEntry>);
