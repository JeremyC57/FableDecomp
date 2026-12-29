// std::__pop_heap over the texture morphs of the hero -- the first element goes to the result, the value is sifted down from the top
// Leaf: ??$__pop_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@H@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@00U10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081B910, 127 bytes, `ret 24h`. Callee: std::__adjust_heap 0x0081AA50. Callers: 0x0081BC79, 0x0081BF79, 0x0081C6D3, 0x0081D4A7.
// Element: 24 bytes, EHeroMorphType +0x00 (compared as a signed number) and CTextureMorphEntry +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; called by 0x0081C670 and 0x0081D450 among others.

#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::__pop_heap(std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>, int*);
