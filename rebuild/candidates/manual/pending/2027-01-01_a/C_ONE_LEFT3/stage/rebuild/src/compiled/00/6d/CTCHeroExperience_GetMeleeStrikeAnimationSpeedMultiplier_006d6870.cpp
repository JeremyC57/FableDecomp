// CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplier() const -- the melee strike animation speed: the combat definition's low value plus the hero's stat share of the way to its high value
// Leaf: ?GetMeleeStrikeAnimationSpeedMultiplier@CTCHeroExperience@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6870, 82 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CHeroAbilityStatWeight::GetParameter 0x00851BD0; the definition's slot 1 when the copied pointer lets go of it.
// Form: the low value is a named local and both values are read through PHeroCombatDef again, not through the copied pointer. CFloatRange::GetValue
// with a reference to the range puts the range's address into a register first.
// Every class comes from the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKESPEED
#define FABLE_RETAIL_CTCHEROEXPERIENCE_GETPHEROCOMBATDEF
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCHeroExperience.h"

float CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplier() const
{
    CDefPointer<const CHeroCombatDef> combat = GetPHeroCombatDef();
    float fraction = combat->MeleeStrikeAnimationSpeedWeighting.GetParameter(*this);
    float low = PHeroCombatDef->MeleeStrikeAnimationSpeedFractionWithStats.LowValue;
    return low + (PHeroCombatDef->MeleeStrikeAnimationSpeedFractionWithStats.HighValue - low) * fraction;
}
