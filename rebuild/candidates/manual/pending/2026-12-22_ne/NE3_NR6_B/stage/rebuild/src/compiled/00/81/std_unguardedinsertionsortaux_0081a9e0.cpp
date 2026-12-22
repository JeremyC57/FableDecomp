// std::__unguarded_insertion_sort_aux<pair<unsigned long, CSkeletalMorphs::CEntry>*, .., CKeyPairCompareLess<..>>(first, last, tag, comp) -- STLport 4.6
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@U12@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@00V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081A9E0; 12-byte elements, the unsigned long key first.
// Name: called only by __final_insertion_sort 0x0081D400 of the sort over pair<unsigned long, CSkeletalMorphs::CEntry> 0x0081E0F0.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#include "engine/CSkeletalMorphs.h"

typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> CMorph;
typedef CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry> CMorphLess;
template void __fastcall std::__unguarded_insertion_sort_aux(CMorph*, CMorph*, CMorph*, CMorphLess);
