// NHeroStatModifierEvent::CKnockedThingUnconscious::ModifyHeroStats(CTCHeroStats& hero_stats) const -- add the def's morality for a kill to the hero's morality, then add the def's renown
// Leaf: ?ModifyHeroStats@CKnockedThingUnconscious@NHeroStatModifierEvent@@UBEXAAVCTCHeroStats@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F5BF0, length 48 bytes.
// Identity: slot 0 of the class table 0x01272334 (RTTI .?AVCKnockedThingUnconscious@NHeroStatModifierEvent@@); the name stands in Ego_r.pdb and FableWin.pdb.
//   0x008F5BF0 and 0x008F5C20 have the same bytes and are the functions of two classes.
// Callees: CTCHeroStats::SetMorality(long) 0x0057C2E6, CTCHeroStats::AddRenown(long) 0x0057D8BE.
// Layout: CCreatureStatsDef MoralityForKill +0x28 and RenownWorth +0x38, CTCHeroStats Morality +0x28 (shared headers).
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_MORALITY
#define FABLE_RETAIL_CTCHEROSTATS_ADDRENOWN
#define FABLE_RETAIL_NHEROSTATMODIFIEREVENT_KILLS
#include "engine/CTCHeroStats.h"
#include "engine/CCreatureStatsDef.h"
#include "engine/NHeroStatModifierEvent_CHitThing.h"

void NHeroStatModifierEvent::CKnockedThingUnconscious::ModifyHeroStats(CTCHeroStats& hero_stats) const
{
    hero_stats.SetMorality(StatsDefOfUnconsciousThing.MoralityForKill + hero_stats.Morality);
    hero_stats.AddRenown(StatsDefOfUnconsciousThing.RenownWorth);
}
