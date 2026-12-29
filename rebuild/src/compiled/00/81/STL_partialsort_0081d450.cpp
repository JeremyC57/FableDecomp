// std::__partial_sort over the texture morphs of the hero -- the smallest elements of the whole range, in order, in [first, middle)
// Leaf: ??$__partial_sort@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@000V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081D450, 120 bytes, `ret 0Ch`. Callees: std::__make_heap 0x0081BAD0, std::__pop_heap 0x0081B910, std::sort_heap 0x0081C670; make_heap is expanded.
// Element: 24 bytes, EHeroMorphType +0x00 (compared as a signed number) and CTextureMorphEntry +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; the landed caller 0x0081DB70 spells it so.

#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::__partial_sort(std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>);
