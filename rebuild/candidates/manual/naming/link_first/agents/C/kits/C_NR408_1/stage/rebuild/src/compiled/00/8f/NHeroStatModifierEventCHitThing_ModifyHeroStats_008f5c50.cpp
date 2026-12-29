// NHeroStatModifierEvent::CHitThing::ModifyHeroStats(CTCHeroStats& heroStats) const -- credit a hero's hit: add the configured trainable-stat experience to the hero's experience component (kind 0x68) when enabled, and shift the hero's morality by the hit creature's punch or weapon-hit morality
// Leaf: ?ModifyHeroStats@CHitThing@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F5C50, length 146 bytes.
// Callees: the component map's LowerBound @ 0x0040F020 (inlined GetTC of TCI_HERO_EXPERIENCE, 0x68), __ftol2 @ 0x00BFEA70,
// CTCHeroExperience::AddTrainableStatExperience(EHeroExperienceStatCategory, long) @ 0x006D8300,
// CTCHeroStats::SetMorality(long) @ 0x0057C2E6 (one call per arm).
// Layout (shared headers): CHitThing (24 bytes) vptr, StatsDefOfHitThing +4, Unarmed +8, StatToIncrement +0xc, DoStatIncrement
// +0x10, IncrementAmount +0x14; CCreatureStatsDef MoralityForPunch +0x2c / MoralityForWeaponHit +0x30; CTCHeroStats
// ParentThing +4, Morality +0x28 (Ego_r.pdb +0x30).
// Shape: GetTC leaves the local unset when the thing has no such component (that path reads the dead argument slot, as in
// Fable.exe); the morality sum is written def-first (`mov eax,[def+2Ch] ; add eax,[stats+28h]`).
// Name: both PDB name sets; slot 0, the only one, of the class table 0x01272FA0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_MORALITY
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCHeroStats.h"
#include "engine/CCreatureStatsDef.h"
#include "engine/NHeroStatModifierEvent_CHitThing.h"

void NHeroStatModifierEvent::CHitThing::ModifyHeroStats(CTCHeroStats& heroStats) const
{
    CTCHeroExperience* experience;
    heroStats.GetParentThing().GetTC(TCI_HERO_EXPERIENCE, &experience);
    if (DoStatIncrement)
        experience->AddTrainableStatExperience(StatToIncrement, (long)IncrementAmount);
    if (Unarmed)
        heroStats.SetMorality(StatsDefOfHitThing.MoralityForPunch + heroStats.Morality);
    else
        heroStats.SetMorality(StatsDefOfHitThing.MoralityForWeaponHit + heroStats.Morality);
}
