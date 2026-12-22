// std::__pop_heap(pair<EHeroMorphType, CTextureMorphEntry>* first, ..., pair value, CKeyPairCompareLess comp, int*) -- SGI pop_heap core for the hero texture-morph heap: *result = *first, then sift `value` down from the root
// Leaf: ??$__pop_heap@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@H@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@00U10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00720610, 116 bytes (`ret 24h`: result, the 24-byte value, the empty comparator and the
//   distance pointer on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr `__fastcall`).
// Label correction: the catalog name CObjectAugmentationParticleSet::CObjectAugmentationParticleSet (a copy ctor) is propagated;
//   the callee 0x0071FF00 carries the manifest name `_Adjust_heap<pair<EHeroMorphType,CTextureMorphEntry>*,int,...,
//   CKeyPairCompareLess<EHeroMorphType,CTextureMorphEntry>>`, so this is the matching __pop_heap (the same family as the landed
//   pop-heap rows of chunk 139, e.g. 0x00A462A0).
// Callees: CCompositeBlendDesc::CCompositeBlendDesc(const CCompositeBlendDesc&) @ 0x005BA48A (label "CCompositeBlendDesc"),
//   __adjust_heap @ 0x0071FF00.
// Element (retail, 24 bytes): pair { EHeroMorphType first; CTextureMorphEntry second = { long TextureLayer; CCompositeBlendDesc
//   Blend (16 bytes: TextureIndex, BlendType, two CRGBColour) } }.
// Shape: the implicit assignment copies the six words through edx; the CCompositeBlendDesc copy constructor's body is in the
//   TU (the landed 0x005BA48A text: CRGBColour copies through the inline four-channel Set) -- without it VC7.1 loads
//   TextureLayer after the first argument-area store; the by-value copy for __adjust_heap is built in the argument
//   area by the implicit pair copy ctor (two words inline, the blend description through its out-of-line copy ctor); the count is
//   the reciprocal multiply by 0x2AAAAAAB with `sar edx,2` (divide by 24).
// B_SH_MORPHS (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; renamed to its std:: instance; 0x005BA48A is the shared CCompositeBlendDesc copy constructor, equal to its home.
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
#define FABLE_RETAIL_STLP_HEAP
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> TLayer;
typedef CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> TLess;
template void __fastcall std::__pop_heap<TLayer*, TLayer, TLess, int>(TLayer*, TLayer*, TLayer*, TLayer, TLess, int*);
