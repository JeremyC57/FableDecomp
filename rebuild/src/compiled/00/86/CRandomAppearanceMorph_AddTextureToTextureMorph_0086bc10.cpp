// CRandomAppearanceMorph::AddTextureToTextureMorph(TTextureMorphMap&, long, const CTextureMorph&) -- insert the texture morph under the texture's key and sort the map again
// Leaf: ?AddTextureToTextureMorph@CRandomAppearanceMorph@@IAEXAAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@JABVCTextureMorph@1@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086BC10, 118 bytes, thiscall, `ret 0Ch` (`this` is not used).
// Identity: Ego_r.pdb / FableWin.pdb ?AddTextureToTextureMorph@CRandomAppearanceMorph@@IAEXAAV?$CVectorMap@...@@JABVCTextureMorph@1@@Z.
// Callees: the vector's _M_insert_overflow 0x0086CB30, std::sort 0x0086DD20 (__fastcall).
// Text: the shared CRandomAppearanceMorph header; /Gr as the unit.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_ADD
#include "engine/CRandomAppearanceMorph.h"

void CRandomAppearanceMorph::AddTextureToTextureMorph(TTextureMorphMap& map, long key, const CTextureMorph& morph)
{
    map.Insert(key, morph);
    map.Sort();
}
