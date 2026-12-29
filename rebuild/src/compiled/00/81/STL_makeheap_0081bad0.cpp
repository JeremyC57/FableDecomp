// std::__make_heap over the texture morphs of the hero -- sifts every parent down, from the last one to the first element
// Leaf: ??$__make_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@U12@H@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@0V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@0PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081BAD0, 123 bytes, `ret 0Ch`. Callee: std::__adjust_heap 0x0081AA50. Callers: 0x0081BEE9 and 0x0081D461.
// Element: 24 bytes, EHeroMorphType +0x00 (compared as a signed number) and CTextureMorphEntry +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; called by 0x0081D450.

#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::__make_heap(std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>, std::pair<EHeroMorphType, CTextureMorphEntry>*, int*);
