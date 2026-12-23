// std::__unguarded_linear_insert over pair<long, CTCHeroMorph::CTextureLayer> -- STLport 4.6 _algo.c: shift every larger key up one slot, put `val` into the hole
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@U10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071F5E0, 106 bytes, __fastcall (/Gr), `ret 1Ch`; no callees. Caller: the landed __linear_insert 0x00720CB0 of the same elements.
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
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> TElem;
typedef CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> TLess;
template void __fastcall std::__unguarded_linear_insert(TElem*, TElem, TLess);
