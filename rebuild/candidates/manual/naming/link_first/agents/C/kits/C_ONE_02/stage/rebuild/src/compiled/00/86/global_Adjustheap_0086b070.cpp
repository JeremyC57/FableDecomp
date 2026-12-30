// void std::__adjust_heap<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, int, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>>(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, int, int, std::pair<long, CRa
// Leaf: ??$__adjust_heap@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@HU12@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@HHU10@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086B070, 171 bytes.
// Callee: 0x0086A7F0 std::__push_heap over the same pair (
// the propagated label pair<EHeroMorphType,CTextureMorphEntry> is
// wrong -- the element is 16 bytes).  Link-time __fastcall: first in ecx, hole in edx, then bottom,
// the 16-byte pair by value and the 4-byte comparator; `ret 0x18`.
// Element (16 bytes): long key +0, CRandomAppearanceMorph::CSkeletalMorph +4 (PDB, 12 bytes: long
// GroupID, CDefString Name, bool AllowVariation).  Assignment is the implicit 4-dword copy; the
// by-value pair is built in the __push_heap slot through `mov eax,esp`, the key stored, then
// `add eax,4` and the morph copied word by word: the morph's inline copy constructor is written as
// an assignment (`*this = other`), as in the sibling 0x0081AA50.
// Shape: the bottom case reuses idx (`first[idx - 1]`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"

typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> TSkeletalMorphPair;
template void __fastcall std::__adjust_heap(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>*, int, int, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>);
