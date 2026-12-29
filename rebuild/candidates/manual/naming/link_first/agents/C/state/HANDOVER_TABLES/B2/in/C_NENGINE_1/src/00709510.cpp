// std::vector<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >::_M_clear() -- destroy every inner vector (free its block), then free the own block
// Leaf: ?_M_clear@?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00709510, 57 bytes.
// Callee: free 0x00BFEA14 (both levels; the elements of the inner vectors need no destructor call).
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> TModifierEntries;
template void std::vector<TModifierEntries>::_M_clear();
