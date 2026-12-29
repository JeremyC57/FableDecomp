// std::sort_heap over the texture morphs of the hero -- takes the largest element off to the back until one is left
// Leaf: ??$sort_heap@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@0V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081C670, 139 bytes, `ret 4`. Callee: std::__pop_heap 0x0081B910, called out of line.
// Element: 24 bytes, EHeroMorphType +0x00 (compared as a signed number) and CTextureMorphEntry +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; called by 0x0081D450; FableWin.pdb has the same name.

#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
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
template void __fastcall std::sort_heap(std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>);
