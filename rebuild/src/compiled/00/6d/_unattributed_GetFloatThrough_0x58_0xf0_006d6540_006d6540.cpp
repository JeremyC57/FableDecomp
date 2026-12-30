// CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplierLimitHigh() const -- the high end of the hero combat definition's strike speed range
// Leaf: ?GetMeleeStrikeAnimationSpeedMultiplierLimitHigh@CTCHeroExperience@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D6540, 10 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Debug build: FableWin 0x01EF60B0, which reads the same member through PeekHeroCombatDef.
// Every class but the ones named here comes from the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STRIKESPEED
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCHeroExperience.h"

float CTCHeroExperience::GetMeleeStrikeAnimationSpeedMultiplierLimitHigh() const
{
    return PHeroCombatDef->MeleeStrikeAnimationSpeedFractionWithStats.HighValue;
}
