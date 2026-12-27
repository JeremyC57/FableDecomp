// CTCHeroExperience::UpdateAbilitiesForStat(EHeroTrainableStatType stat, bool silent) -- the new maximum of health or stamina after a stat change
// Leaf: ?UpdateAbilitiesForStat@CTCHeroExperience@@AAEXW4EHeroTrainableStatType@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D8170, 385 bytes, thiscall, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CThingPhysical::SetMaxHealth 0x006A5260, ModifyHealth (slot 59), CTCHeroStats::SetMaxStamina 0x0057A730, ModifyStaminaBy 0x0057B1DB.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHMODIFIERS
#define FABLE_RETAIL_CTHINGPHYSICAL_MAXHEALTH
#define FABLE_RETAIL_CTCHEROEXPERIENCE_STATVECTORS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CTCHEROEXPERIENCE_UPGRADESTAT
#define FABLE_RETAIL_CHEROSTATSDEF_VECTORS
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_CTCHEROSTATS_EXTRAMAX
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_HUD_STAMINA_PASS30
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroStatsDef.h"
#include "engine/CTCHeroStats.h"

void CTCHeroExperience::UpdateAbilitiesForStat(EHeroTrainableStatType stat, bool silent)
{
    if (stat == HERO_STAT_STRENGTH_HEALTH) {
        CThingPhysical& creature = (CThingPhysical&)GetParentThing();
        float extra = 0.0f;
        const CTCHeroStats* hero_stats;
        if (creature.PeekTC(TCI_HERO_STATS, &hero_stats))
            extra = hero_stats->GetExtraMaxHealth();
        float max_health = PHeroStatsDef->MaxHitPointsPerHealthLevel[std::min(TrainableStatLevels[HERO_STAT_STRENGTH_HEALTH], (long)PHeroStatsDef->MaxHitPointsPerHealthLevel.size() - 1)] + extra;
        float increase = max_health - creature.GetMaxHealth();
        if (increase < 0.0f)
            increase = 0.0f;
        creature.SetMaxHealth(max_health, false);
        if (!silent)
            creature.ModifyHealth(increase, false);
    } else if (stat == HERO_STAT_WILL_MAGIC_POWER) {
        CTCHeroStats* hero_stats;
        if (GetParentThing().GetTC(TCI_HERO_STATS, &hero_stats)) {
            long extra = hero_stats->GetExtraMaxStamina();
            long max_stamina = PHeroStatsDef->MaxStaminaPointsPerMagicPowerLevel[std::min(TrainableStatLevels[HERO_STAT_WILL_MAGIC_POWER], (long)PHeroStatsDef->MaxStaminaPointsPerMagicPowerLevel.size() - 1)] + extra;
            long increase = max_stamina - hero_stats->GetMaxStamina();
            if (increase < 0)
                increase = 0;
            hero_stats->SetMaxStamina(max_stamina);
            if (!silent)
                hero_stats->ModifyStaminaBy(increase);
        }
    }
}
