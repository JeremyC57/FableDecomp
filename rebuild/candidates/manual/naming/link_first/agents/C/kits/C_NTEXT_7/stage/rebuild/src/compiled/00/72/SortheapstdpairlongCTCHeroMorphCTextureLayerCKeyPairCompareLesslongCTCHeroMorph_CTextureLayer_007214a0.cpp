// std::sort_heap over the texture layers of the hero (std::pair<long, CTCHeroMorph::CTextureLayer>) -- takes the largest element off to the back until one is left
// Leaf: ??$sort_heap@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@0V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x007214A0, 334 bytes, `ret 4`. Callee: std::__adjust_heap 0x0071FF00, called out of line; __pop_heap is expanded.
// Element: 24 bytes, the key +0x00 and CTCHeroMorph::CTextureLayer +0x04.
// Name: the STLport 4.6 function of this body on the element and comparator types of engine/CTCHeroMorph.h; the landed caller 0x00721960 spells it so.

#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::sort_heap(std::pair<long, CTCHeroMorph::CTextureLayer>*, std::pair<long, CTCHeroMorph::CTextureLayer>*, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer>);
