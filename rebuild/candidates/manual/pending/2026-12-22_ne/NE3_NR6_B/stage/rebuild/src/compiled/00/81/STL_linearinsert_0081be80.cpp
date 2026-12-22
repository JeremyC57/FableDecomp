// std::__linear_insert<pair<unsigned long, CSkeletalMorphs::CEntry>*, .., CKeyPairCompareLess<..>>(first, last, val, comp) -- STLport 4.6 _algo.c
// Leaf: ??$__linear_insert@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@U12@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@0U10@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081BE80, 91 bytes, `ret 10h`.
// Name: it calls __unguarded_linear_insert 0x00819A60 and __copy_backward 0x00819720 of the sort over pair<unsigned long, CSkeletalMorphs::CEntry>
//   (0x0081E0F0 .. 0x0081C5F0); 12-byte elements, unsigned long key. The landed __insertion_sort 0x0081C5F0 expands it. No PDB set lists this instance.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/CSkeletalMorphs.h"

typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> CMorph;
typedef CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry> CMorphLess;
template void __fastcall std::__linear_insert(CMorph*, CMorph*, CMorph, CMorphLess);
