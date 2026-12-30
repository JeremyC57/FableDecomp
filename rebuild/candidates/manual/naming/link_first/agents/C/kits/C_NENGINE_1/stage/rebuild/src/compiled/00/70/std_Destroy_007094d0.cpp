// std::_Destroy(V* first, V* last), V = std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> -- destroy every vector of the range (free its block)
// Leaf: ??$_Destroy@PAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@std@@YIXPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007094D0, __fastcall. Caller: operator= 0x00709660 of the vector of these vectors.
// Callee: free 0x00BFEA14 (the elements need no destructor call).
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> TModifierEntries;
template void __fastcall std::_Destroy(TModifierEntries*, TModifierEntries*);
