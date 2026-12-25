// std::__pop_heap of std::pair<EHeroMorphType, CTextureMorphEntry >
// Leaf: ??$__pop_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@H@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@00U10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081B910, length 127 bytes, `ret 24h` (result, the 24-byte value, the comparator
// Identity: the element is 24 bytes (`imul 2AAAAAABh ; sar edx,2`); the callee 0x0081AA50 carries the manifest name
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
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
#define FABLE_RETAIL_CSUBDEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_HEAP
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CTextureMorphEntry > SElement;
typedef CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry > SCompare;
template void __fastcall std::__pop_heap(SElement*, SElement*, SElement*, SElement, SCompare, int*);
