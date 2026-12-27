// CTCHeroExperience::UpdateComboMultiplier(bool) -- the multiplier has changed: flourish, best multiplier, scoreboard, and the sound for a locked or a higher multiplier
// Leaf: ?UpdateComboMultiplier@CTCHeroExperience@@AAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D7F20, 435 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CTCCombat::SetMeleeFlourishValid 0x00733E10, CTCHeroOnlineScoreboard::UpdateScoreForActivity 0x0055F3B0, GetExperienceFallbackMultiplierForMultiplier 0x006D73D0 (twice),
//   PlayCombatMultiplierSound 0x006D7640 (anonymous namespace), GetRunningNumHits 0x006D63A0, CVectorMap::lower_bound 0x0040F020, __ftol2. The argument is not used.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_PICKUP_MULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FALLBACKMULTIPLIER_INLINE
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#define FABLE_RETAIL_CTCHEROEXPERIENCE_MULTISTRIKE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_COMBODECREASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_STLP_MULTIMAP_CONSTFIND
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CHeroExperienceDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CThing.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
#include "engine/CHitParameters.h"
#include "engine/CTCCombat.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHeroOnlineScoreboard.h"

namespace {
void FABLE_FASTCALL PlayCombatMultiplierSound(CThing& thing, const std::map<long, CDefString>& sounds, long multiplier);   // 0x006D7640
}

void CTCHeroExperience::UpdateComboMultiplier(bool)
{
    long multiplier = GetExperiencePickUpMultiplier();
    long last_multiplier = GetLastExperiencePickupMultiplier();
    if (multiplier > last_multiplier) {
        CTCCombat* combat;
        GetParentThing().GetTC(TCI_COMBAT, &combat);
        combat->SetMeleeFlourishValid(true);
    }
    CTCHeroStats* stats;
    if (GetParentThing().GetTC(TCI_HERO_STATS, &stats)) {
        if (multiplier > stats->MaximumMultiplier)
            stats->MaximumMultiplier = multiplier;
    }
    CTCHeroOnlineScoreboard* scoreboard;
    GetParentThing().GetTC(TCI_HERO_ONLINE_SCOREBOARD, &scoreboard);
    scoreboard->UpdateScoreForActivity((CTCHeroOnlineScoreboard::EOnlineScoreboardActivity)2, (float)multiplier, false);   // OSA_MULTIPLIER
    long fallback_multiplier = GetExperienceFallbackMultiplier();
    if (fallback_multiplier > GetExperienceFallbackMultiplierForMultiplier(last_multiplier))
        PlayCombatMultiplierSound(GetParentThing(), PDef->ComboMultiplierLock, fallback_multiplier);
    else if (multiplier > last_multiplier)
        PlayCombatMultiplierSound(GetParentThing(), PDef->ComboMultiplierIncrease, multiplier);
    else {
        const long num_hits = GetRunningNumHits();
        PlayCombatMultiplierSound(GetParentThing(), PDef->ComboMultiplierRunningHitsIncrease, num_hits);
    }
}
