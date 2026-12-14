// Leaf: ?IsWearingAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QBE_NJW4EHeroAttachableAppearanceModifierType@@@Z
// Flags: /O2 /Oy /W3
// FableWin 01E09320, Ego_r 0055B720. The category parameter selects the inner vector.
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_WEARING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

bool CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier(long def_index, EHeroAttachableAppearanceModifierType type) const
{
    const std::vector<CModifierEntry>& modifiers = AppearanceModifiers[type];
    for (std::vector<CModifierEntry>::const_iterator it = modifiers.begin(); it != modifiers.end(); ++it) {
        if (it->DefIndex == def_index)
            return true;
    }
    return false;
}
