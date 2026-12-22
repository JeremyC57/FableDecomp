// CVectorMap::Add(const long& key, const CTCHeroMorph::CTextureLayer& value) -- append a {key, texture layer} pair to the map's vector (in place, or through the out-of-line growth path) and mark the map dirty (re-sorted on the next lookup)
// Leaf: ?Insert@?$CVectorMap@JVCTextureLayer@CTCHeroMorph@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@@QAEXABJABVCTextureLayer@CTCHeroMorph@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721A50, 125 bytes, `ret 8`. No direct callers (an out-of-line copy of the
//   inline Add). Instantiation: CVectorMap<long, CTCHeroMorph::CTextureLayer, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> >
//   (Ego_r.pdb: CTCHeroMorph::AddCompositeTexture / UpdateTattoos take this map).
// Label correction: the catalog "Vector_InsertRange_CCompositeBlendDesc" is descriptive; the body is the CVectorMap::Add
//   shape of the landed 0x006FCF40 / 0x00759570 (`Data.push_back(pair(key, value)); Dirty = true;`).
// Callees: CCompositeBlendDesc::CCompositeBlendDesc(const CCompositeBlendDesc&) @ 0x005BA48A (x2: the pair temporary,
//   then the in-place element), vector::_M_insert_overflow(pos, x, const __false_type&, fill_len, atend) @ 0x00721060.
// Layout: CVectorMap = STLport vector (12 bytes retail) + empty Compare (+0xc) + bool Dirty (+0xd); the element is
//   pair<long, CTextureLayer { long TextureID; CCompositeBlendDesc Blend; }> (24 bytes).
// Shape: the pair temporary is built by STLport's `pair(const T1& a, const T2& b)` in a 24-byte frame; push_back is
//   inlined (placement copy through pair's memberwise copy constructor behind the null test, `add [esi+4],18h`; the
//   growth call's empty tag on the dead key slot); the Dirty store is duplicated into both arms.
// Recipe (chunk 422): both out-of-line callees that receive the temporary's address (the blend copy constructor and
//   _M_insert_overflow) get same-TU `auto_inline(off)` + `__declspec(noinline)` stand-in bodies that do not capture it;
//   VC7.1 then treats the temporary's leading words as uncaptured and loads key and TextureID before the first store
//   of the placement copy, as retail. With either callee opaque the store lands between the two loads.
// B_SH_MORPHS (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; Add is CVectorMap::Insert; 0x005BA48A is the shared CCompositeBlendDesc copy constructor, equal to its home.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_UNINIT_BODIES
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> TLayer;
typedef CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> TLess;
template void CTCHeroMorph::CTextureLayerMap::Insert(const long&, const CTCHeroMorph::CTextureLayer&);
