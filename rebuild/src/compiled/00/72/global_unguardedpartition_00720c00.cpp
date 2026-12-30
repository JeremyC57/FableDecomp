// std::__unguarded_partition(pair<long, CTCHeroMorph::CTextureLayer>* first, last, pivot, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> comp) -- STLport 4.6
// Leaf: ??$__unguarded_partition@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00720C00, `__fastcall`; a step of the sort of CTCHeroMorph's texture layers. Callee: std::swap 0x0071FDF0.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CThing.h"
#include "engine/EHeroMorphType.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> CLayerPair;
template CLayerPair* std::__unguarded_partition(CLayerPair*, CLayerPair*, CLayerPair, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer>);
