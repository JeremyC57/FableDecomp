// std::swap(pair<long, CTCHeroMorph::CTextureLayer>& a, pair<long, CTCHeroMorph::CTextureLayer>& b) -- STLport 4.6
// Leaf: ??$swap@U?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@@std@@YIXAAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@0@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071FDF0, `__fastcall`. Caller: std::__unguarded_partition 0x00720C00. Callee: CCompositeBlendDesc(const CCompositeBlendDesc&) 0x005BA48A.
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
template void std::swap(CLayerPair&, CLayerPair&);
