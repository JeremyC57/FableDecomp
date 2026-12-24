// std::__make_heap of std::pair<EHeroMorphType, CTextureMorphEntry >
// Leaf: ??$__make_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@U12@H@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@0V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081BAD0, 123 bytes (+int3 pad), `ret 0Ch` (link-time __fastcall /Gr TU: first in
// Callers: 0x0081BEE9 (make_heap front end) and 0x0081D461 (the 24-byte __partial_sort 0x0081D450).
// Identity: the 0x2AAAAAAB / sar 2 divide is the 24-byte stride of the landed sort_heap 0x0081C670 / __pop_heap 0x0081B910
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
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CTextureMorphEntry > SElement;
typedef CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry > SCompare;
template void __fastcall std::__make_heap(SElement*, SElement*, SCompare, SElement*, int*);
