// std::__make_heap(pair<long, CTCHeroMorph::CTextureLayer>* first, pair<long, CTCHeroMorph::CTextureLayer>* last, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> comp, pair<long, CTCHeroMorph::CTextureLayer>*, int*) -- SGI make_heap of the hero texture-layer table by key: sift every parent down from (len-2)/2 to the root with __adjust_heap, each fed a by-value copy of the parent
// Leaf: ??$__make_heap@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@U12@H@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@0V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720710, 184 bytes, `ret 0Ch` (__fastcall: first in ecx, last in edx, the
// empty comparator's slot, the value-type pointer and the Distance* on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: std::__adjust_heap(first, holeIndex, len, T value, comp) @ 0x0071FF00 (landed; same instantiation).
// Types (Ego_r.pdb): CTCHeroMorph::CTextureLayer (20 bytes) = long TextureID +0, CCompositeBlendDesc Blend +4;
// CCompositeBlendDesc (16) = ulong TextureIndex, ECompositeBlendType BlendType, CRGBColour DiffuseColour, SpecularColour;
// CRGBColour = B, G, R, A bytes. The pair is 24 bytes, key at +0.
// Shape: `if (last - first < 2) return; len = last - first; parent = (len - 2) / 2; for (;;) { __adjust_heap(first,
// parent, len, T(*(first + parent)), comp); if (parent == 0) return; parent--; }` -- the count divides by 24 (0x2AAAAAAB,
// `sar edx,2`). Here the pair's implicit copy runs CCompositeBlendDesc's implicit copy constructor INLINE (four words,
// then each CRGBColour through the landed four-channel Set: R, G, B, A stores from the B/G/R/A loads), built straight
// into the argument area from a strength-reduced `first + parent*24 + 11h` pointer (the 0x00720610 pop_heap of the same
// TU calls the out-of-line 0x005BA48A instead -- that call site copies a by-value argument).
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
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> TLayer;
typedef CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> TLess;
template void __fastcall std::__make_heap<TLayer*, TLess, TLayer, int>(TLayer*, TLayer*, TLess, TLayer*, int*);
