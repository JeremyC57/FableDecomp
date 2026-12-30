// void std::__push_heap<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, int, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>>(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, int, int, std::pair<long, CRand
// Leaf: ??$__push_heap@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@HU12@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@HHU10@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x0086A7F0, 118 bytes (/O2). Called from the landed _Adjust_heap @ 0x0086B070.
// Shape: STLport `__push_heap` (`hole > top` test, rotated loop) over a 16-byte element:
// long key +0, CRandomAppearanceMorph::CSkeletalMorph +4 (Ego_r.pdb, 12 bytes: long GroupID,
// CDefString Name, bool AllowVariation). The morph's operator= is implicit and trivial, so VC copies
// the element as four dwords (the bool's padding included); the key test is SIGNED (`jge`).
// /Gr: first=ecx, hole=edx; `ret 18h` = top + 16-byte pair + the empty comparator.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"

typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> TSkeletalMorphPair;
template void __fastcall std::__push_heap(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>*, int, int, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>);
