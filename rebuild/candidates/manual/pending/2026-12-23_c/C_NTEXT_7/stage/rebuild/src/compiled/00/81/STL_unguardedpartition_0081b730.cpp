// std::__unguarded_partition over the texture morphs of the hero -- the quicksort partition around a pivot; returns the cut
// Leaf: ??$__unguarded_partition@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@PAU10@0U10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0081B730, 179 bytes, `ret 1Ch`. No callees.
// Element: 24 bytes, EHeroMorphType +0x00 (compared as a signed number) and CTextureMorphEntry +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; the landed caller 0x0081DB70 spells it so.

#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template std::pair<EHeroMorphType, CTextureMorphEntry>* __fastcall std::__unguarded_partition(std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>*, std::pair<EHeroMorphType, CTextureMorphEntry>, CKeyPairCompareLess<EHeroMorphType, CTextureMorphEntry>);
