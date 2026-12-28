// std::__copy(first, last, result, tag, distance) -- assign the pairs from first to last to the ones at result, return the end
// Leaf: ??$__copy@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@PAU12@H@std@@YIPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00819440, 74 bytes, fastcall, `ret 0Ch`. STLport 4.6 stl/_algobase.h.
//   The element is that of CSkeletalMorphs::Morphs (12 bytes); the caller names it.
// Caller: resize 0x0081D9F0, by way of the erase expanded in it.
// Callees: none.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "engine/CSkeletalMorphs.h"

template std::pair<unsigned long, CSkeletalMorphs::CEntry>* __fastcall std::__copy(std::pair<unsigned long, CSkeletalMorphs::CEntry>*, std::pair<unsigned long, CSkeletalMorphs::CEntry>*, std::pair<unsigned long, CSkeletalMorphs::CEntry>*, const std::random_access_iterator_tag&, int*);
