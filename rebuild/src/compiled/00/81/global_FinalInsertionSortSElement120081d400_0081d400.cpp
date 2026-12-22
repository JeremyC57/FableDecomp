// std::__final_insertion_sort<pair<unsigned long, CSkeletalMorphs::CEntry>*, CKeyPairCompareLess<..>>(first, last, comp) -- STLport 4.6 _algo.c
// Leaf: ??$__final_insertion_sort@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@0V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D400.
// Name: sort<pair<unsigned long, CSkeletalMorphs::CEntry>*, CKeyPairCompareLess<..>> 0x0081E0F0 binds this address with it.
// Callees: __insertion_sort 0x0081C5F0, __unguarded_insertion_sort_aux 0x0081A9E0.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_FINAL_INSERTION_SORT_BODY
#include "engine/CSkeletalMorphs.h"

typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> CMorph;
typedef CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry> CMorphLess;
template void __fastcall std::__final_insertion_sort(CMorph*, CMorph*, CMorphLess);
