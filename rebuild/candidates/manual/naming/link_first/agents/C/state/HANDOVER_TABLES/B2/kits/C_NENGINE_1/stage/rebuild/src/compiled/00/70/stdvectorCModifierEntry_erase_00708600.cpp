// std::vector<CModifierEntry>::erase(iterator position) -- STLport single-element erase of an 8-byte CTCHeroAttachableAppearanceModifiers::CModifierEntry: copy the tail down one slot, drop the last element, return the position
// Leaf: ?erase@?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAEPAVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@PAV34@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00708600, 63 bytes, `ret 4`.
// Identity: the only caller is CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier 0x00706370, `entries.erase(it)` on AppearanceModifiers[type].
// Name: Ego_d.pdb and FableWin.pdb have the vector on this element; the iterator is a plain pointer in STLport.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
template CTCHeroAttachableAppearanceModifiers::CModifierEntry* std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::erase(CTCHeroAttachableAppearanceModifiers::CModifierEntry*);
