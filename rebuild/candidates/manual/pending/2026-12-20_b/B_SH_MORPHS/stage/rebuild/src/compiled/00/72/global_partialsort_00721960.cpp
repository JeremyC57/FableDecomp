// std::__partial_sort(pair<long, CTCHeroMorph::CTextureLayer>* first, pair<long, CTCHeroMorph::CTextureLayer>* middle, pair<long, CTCHeroMorph::CTextureLayer>* last, pair<long, CTCHeroMorph::CTextureLayer>*, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> comp) -- STLport partial_sort core for the hero texture-morph table: heapify [first, middle), pop every smaller later entry into the heap, then sort the heap
// Leaf: ??$__partial_sort@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@000V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721960, 227 bytes (240 with padding), `ret 0Ch`.
// Label correction: the catalog "TimSort_TextureLayer_24byte" is a descriptive auto label; the body is STLport
//   `__partial_sort(first, middle, last, _Tp*, comp)` (call sites 0x00721D1C / 0x00721F60 of the introsort loops).
// Callees: __make_heap @ 0x00720710, __pop_heap @ 0x00720610 (landed; first in ecx, last in edx, then result, the
//   24-byte value, the comparator and the distance-type pointer), sort_heap @ 0x007214A0.
// Convention: /Gr (link-time __fastcall): first in ecx (spilled to the frame), middle in edx (edi), then last, the
//   value-type tag pointer and the empty comparator on the stack.
// Element: the landed __adjust_heap 0x0071FF00 model, except that the blend description's copy constructor is an
//   INLINE memberwise copy here (two dwords, then each CRGBColour through the inline Set(r, g, b, a): the bytes
//   are stored R, G, B, A after loading all four) -- the by-value `_Tp(*i)` is built in the argument area of the
//   out-of-line __pop_heap.  VC7.1 turns the `i < last` loop into a down-counted trip count
//   ((last - middle - 1) / 24 + 1) with `i` strength-reduced to `&i->second.Blend.DiffuseColour.G`.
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
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> TLayer;
typedef CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> TLess;
template void __fastcall std::__partial_sort<TLayer*, TLayer, TLess>(TLayer*, TLayer*, TLayer*, TLayer*, TLess);
