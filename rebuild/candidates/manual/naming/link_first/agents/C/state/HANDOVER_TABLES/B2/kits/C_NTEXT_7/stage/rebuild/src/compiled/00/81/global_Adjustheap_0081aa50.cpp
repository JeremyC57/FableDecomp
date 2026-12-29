// std::__adjust_heap over the texture morphs of the hero -- moves the hole down along the larger children to the bottom, then hands the value to __push_heap
// Leaf: ??$__adjust_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@HU12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@HHU10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081AA50, 208 bytes, `ret 20h`. Callee: std::__push_heap 0x00819B10.
// Element: 24 bytes, EHeroMorphType +0x00 (compared as a signed number) and CTextureMorphEntry +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; called by 0x0081B910 and 0x0081BAD0.

#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::__adjust_heap(std::pair<EHeroMorphType, CTextureMorphEntry>*, int, int, std::pair<EHeroMorphType, CTextureMorphEntry>, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>);
