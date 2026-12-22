// CTCHeroMorph::AddCompositeTexture(EHeroMorphType type, float strength, CVectorMap<long, CTextureLayer>& layers) const -- for a morph of a noticeable strength, add one composite texture layer per texture-morph entry of that type in the hero's morph def: the entry's bank texture blended in with a white diffuse colour whose alpha is the strength
// Leaf: ?AddCompositeTexture@CTCHeroMorph@@ABEXW4EHeroMorphType@@MAAV?$CVectorMap@JVCTextureLayer@CTCHeroMorph@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@@@Z
//
// Retail 0x0071DBD0, 384 bytes (`ret 0Ch`; the only caller is 0x0071DEF8).
// Callees: CDefClassBase::GetSubDef<const CHeroMorphDef>(CDefPointer*) const @ 0x0071F930, CTextureMorphs::GetAllMorphsOfType
// @ 0x0081B0A0, CCompositeBlendDesc::CCompositeBlendDesc(ECompositeBlendType, unsigned long, const CRGBColour&, const CRGBColour&)
// @ 0x006CABA0 (landed), CCompositeBlendDesc copy ctor @ 0x005BA48A (landed), the inlined push_back's growth path
// `_M_insert_overflow` @ 0x00721060, `_ftol` @ 0x00BFEA70, CRT `free` @ 0x00BFEA14 (the local vector's storage), the def's
// virtual slot 1 on release.
// Shape: the two colours live in the dead `type` / `strength` argument slots; the descriptor, the CTextureLayer and the
// pair<long, CTextureLayer> are three frame temporaries per entry (the copies go through the out-of-line copy ctor); the vector
// map's push_back is inlined and the map is flagged dirty after every insert.
// Layout: retail CVectorMap = 12-byte STLport vector + Compare (+0x0c) + Dirty (+0x0d); CTextureMorphEntry (20 bytes) = MorphType,
// TextureLayer, ReplacingTextureIndex, BankIndex, BlendType; CHeroMorphDef TextureMorphs at +0x28; CThing PDef +0x70.
// B_SH_MORPHS (2026-12-22): this row is now an Option S thin row of 0x0071DE80 (CTCHeroMorph::UpdateTextureMorphs), whose file holds the body; the notes above describe the former row-local text.
// CTCHeroMorph::AddCompositeTexture
// Option S thin row: an ordinary function of the translation unit of CTCHeroMorph::UpdateTextureMorphs 0x0071DE80; that unit holds the body and this row has no code of its own.
#include "../src/compiled/00/71/CTCHeroMorph_UpdateTextureMorphs_0071de80.cpp"
