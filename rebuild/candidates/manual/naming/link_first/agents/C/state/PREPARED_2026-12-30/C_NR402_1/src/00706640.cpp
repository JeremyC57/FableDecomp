// CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(EHeroAttachableAppearanceModifierType) -- clears the modifier list of the given type and marks the component changed
// Leaf: ?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXW4EHeroAttachableAppearanceModifierType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706640, length 86 bytes.
// Callees: CTCBase::PeekWorld @ 0x00686A80, CWorld::GetFrame @ 0x0049D870.
// Shape: clear() is STLport's erase(begin(), end()): the copy of the 8-byte entries from the end to the end has the count `mov ecx,eax ; sub ecx,eax`, always 0,
// but its loop is still written. PeekWorld() is called for its object expression and its result is not used, because GetFrame is static.
// Model: shared classes, as in the landed OnCreate 0x007079E0: engine/CTCHeroAttachableAppearanceModifiers.h with its typed members (AppearanceModifiers +0x30,
// a vector of vectors of CModifierEntry {DefIndex, Rendered}).
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVEALL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

void CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(EHeroAttachableAppearanceModifierType type)
{
    AppearanceModifiers[type].clear();
    Changed = true;
    FrameLastChanged = PeekWorld().GetFrame();
}
