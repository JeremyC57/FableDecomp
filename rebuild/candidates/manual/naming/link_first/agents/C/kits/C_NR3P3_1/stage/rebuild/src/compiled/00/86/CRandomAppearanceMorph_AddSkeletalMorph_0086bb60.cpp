// CRandomAppearanceMorph::AddSkeletalMorph(unsigned long, const CCharString&, bool) -- add a named skeletal morph to the group's entries and sort the map again
// Leaf: ?AddSkeletalMorph@CRandomAppearanceMorph@@QAEXKABVCCharString@@_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086BB60, 166 bytes, thiscall, `ret 0Ch`.
// Identity: Ego_r.pdb / FableWin.pdb ?AddSkeletalMorph@CRandomAppearanceMorph@@QAEXKABVCCharString@@_N@Z.
// Callees: CDefString::SetString 0x009D5060 (the CCharString constructor is inline), the vector's _M_insert_overflow 0x0086CC50, std::sort 0x0086DD80 (__fastcall).
// Shape: the map's inline Insert and Update; Update tests the Dirty flag that Insert has just set, and retail reads it again.
// Pick-any: ??0CDefString@@QAE@ABVCCharString@@@Z (19 bytes, inline in retail) is written unreferenced; the copy equals the constructor at 0x005DF530, which has no caller in Fable.exe.
// Text: the shared CRandomAppearanceMorph header; /Gr as the unit.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_ADD
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING               // the constructor is inline: one call of CDefString::SetString 0x009D5060
#include "engine/CRandomAppearanceMorph.h"

void CRandomAppearanceMorph::AddSkeletalMorph(unsigned long groupID, const CCharString& name, bool allowVariation)
{
    SkeletalMorphs.Insert(groupID, CSkeletalMorph(groupID, name, allowVariation));
    SkeletalMorphs.Update();
}
