// std::__unguarded_linear_insert<pair<unsigned long, CSkeletalMorphs::CEntry>*, .., CKeyPairCompareLess<..>>(last, val, comp) -- STLport 4.6 _algo.c
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@U12@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@U10@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00819A60, 67 bytes, `ret 10h`: last in ecx; the 12-byte value and the empty predicate on the stack.
// Name: every caller that names its element sorts pair<unsigned long, CSkeletalMorphs::CEntry>: __insertion_sort 0x0081C5F0 (landed, reached from
//   CSkeletalMorphs::GetAllMorphsOfType's map) and __unguarded_insertion_sort_aux 0x0081A9E0 / __final_insertion_sort 0x0081D400 of the sort 0x0081E0F0.
//   The element was read as CSoundPair before, from neighbouring catalog labels. No PDB set lists this instance.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "engine/CSkeletalMorphs.h"

typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> CMorph;
typedef CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry> CMorphLess;
template void __fastcall std::__unguarded_linear_insert(CMorph*, CMorph, CMorphLess);
