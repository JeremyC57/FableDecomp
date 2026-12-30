// std::vector<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >::~vector() -- destroy every inner vector (free its block), then free the own block
// Leaf: ??1?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00709580, 57 bytes.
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
template std::vector<TModifierEntries>::~vector();
