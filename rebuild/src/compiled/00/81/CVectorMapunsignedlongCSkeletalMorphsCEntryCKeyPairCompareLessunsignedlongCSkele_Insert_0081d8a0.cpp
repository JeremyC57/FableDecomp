// CVectorMap<unsigned long, CSkeletalMorphs::CEntry>::Insert(const unsigned long& key, const CEntry& value) -- append the pair (key, value) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@KVCEntry@CSkeletalMorphs@@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@@QAEXABKABVCEntry@CSkeletalMorphs@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D8A0, 114 bytes, thiscall, `ret 8`.
// Identity (proven): its grow callee 0x0081CA90 is vector<pair<unsigned long, CSkeletalMorphs::CEntry> >::_M_insert_overflow (family L072); FableWin.pdb's name set holds ?Insert@?$CVectorMap@KVCEntry@CSkeletalMorphs@@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@@QAEXABKABVCEntry@CSkeletalMorphs@@@Z (CSkeletalMorphs::Morphs); no direct caller (inlined at its call sites).
// Callee: the vector's _M_insert_overflow 0x0081CA90.
// Text: the shared CVectorMap header. The unit is /Gr: the grow member 0x0081CA90 takes its helper's first two arguments in ecx and edx.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CSkeletalMorphs.h"

template void CVectorMap<unsigned long, CSkeletalMorphs::CEntry,
    CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry> >::Insert(const unsigned long& key, const CSkeletalMorphs::CEntry& value);
