// CSkeletalMorphs::Add(unsigned long type, const CEntry& entry) -- insert the entry under its morph type and sort the map again
// Leaf: ?Add@CSkeletalMorphs@@QAEXKABVCEntry@1@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081B220, 116 bytes, thiscall, `ret 8`.
// Identity: Ego_r.pdb / FableWin.pdb ?Add@CSkeletalMorphs@@QAEXKABVCEntry@1@@Z (tc_hero_morph_def.obj). The key comes by value, as in
//   Add; CVectorMap::Insert, the name it was landed under, takes it by reference. Nothing calls it.
// Callees: the vector's _M_insert_overflow 0x0081CA90, std::sort 0x0081E0F0 (__fastcall).
// Text: the shared CSkeletalMorphs header; /Gr as the unit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CSKELETALMORPHS_ADD
#include "engine/CSkeletalMorphs.h"

void CSkeletalMorphs::Add(unsigned long type, const CEntry& entry)
{
    Morphs.Insert(type, entry);
    Morphs.Update();
}
