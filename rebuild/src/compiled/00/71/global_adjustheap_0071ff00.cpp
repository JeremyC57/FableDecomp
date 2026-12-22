// _global::__adjust_heap(pair<EHeroMorphType,CTextureMorphEntry>*, int, int, pair<EHeroMorphType,CTextureMorphEntry>, CKeyPairCompareLess<EHeroMorphType,CTextureMorphEntry>) -- SGI heap sift-down of the hero texture-morph table by morph type, then __push_heap @ 0x0071F710
// Leaf: ??$__adjust_heap@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@HU12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@HHU10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071FF00, 199 bytes.  Called by the landed SGI
// __pop_heap 0x00720610, whose element model this source reuses.
// Callees: CCompositeBlendDesc copy ctor @ 0x005BA48A, __push_heap @ 0x0071F710 (same instantiation).
// The SGI algorithm TUs are /Gr: first in ecx, holeIndex in edx, then len, the 24-byte pair by
// value and the empty comparator (4-byte slot); `ret 0x20`.
// Element (retail, 24 bytes): pair { EHeroMorphType first; CTextureMorphEntry second = { long
// TextureLayer; CCompositeBlendDesc Blend (16 bytes) } }.  Assignment is the implicit 6-dword copy;
// the by-value copy for __push_heap is built in the argument area by the implicit pair copy ctor
// (two words inline, the blend description through its out-of-line copy ctor).
// Shape: SGI `__adjust_heap` (`secondChild = 2 * (secondChild + 1)`; the bottom case uses
// `secondChild - 1`); the compare is the signed key `jge`.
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
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> TLayer;
typedef CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> TLess;
template void __fastcall std::__adjust_heap<TLayer*, int, TLayer, TLess>(TLayer*, int, int, TLayer, TLess);
