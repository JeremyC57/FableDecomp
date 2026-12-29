// std::__push_heap over the texture morphs of the hero -- moves the hole up past every parent with a smaller morph type and drops the value there
// Leaf: ??$__push_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@HU12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@HHU10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00819B10, 145 bytes, `ret 20h`. No callees.
// Element: 24 bytes, EHeroMorphType +0x00 (compared as a signed number) and CTextureMorphEntry +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; called by 0x0081AA50.

#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::__push_heap(std::pair<EHeroMorphType, CTextureMorphEntry>*, int, int, std::pair<EHeroMorphType, CTextureMorphEntry>, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>);
