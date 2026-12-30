// Leaf: ??$sort_heap@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@0V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z
// void std::sort_heap<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>>(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> *, CKeyPairCompareLess<long, CRandomApp
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086C950, length 162 bytes, `ret 4`.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"

typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> TSkeletalMorphPair;
template void __fastcall std::sort_heap(std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>*, std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>*, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph>);
