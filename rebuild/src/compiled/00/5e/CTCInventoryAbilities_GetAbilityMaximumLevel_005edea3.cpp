// Leaf: ?GetAbilityMaximumLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z
// Option S unit for CTCInventoryAbilities: owner 0x005EDEA3 GetAbilityMaximumLevel, thin rows 0x005EEEE6 UpgradeAbility and 0x005EEF84
// ForceAbilityLevelTo (one class, one object: Ego_r.pdb + FableWin.pdb). The callers keep registers live across the call, which VC7.1 does
// only when the callee is compiled earlier in the same TU.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_LEARNABILITY
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_UPGRADEABILITY
#define FABLE_RETAIL_CTCINVENTORYABILITIES_FORCELEVEL
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_AGE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCLASS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroStats.h"
#include "engine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/CTCInventoryAbilities.h"
#pragma optimize("s", on)

template <class T> inline const T& Min(const T& left, const T& right) { return right < left ? right : left; }
static const long MAX_ABILITY_LEVEL = 3;          // 0x01256188

#pragma optimize("y", off)
long CTCInventoryAbilities::GetAbilityMaximumLevel(EHeroAbility ability) const
{
    if (ability != 0) {
        const CHeroAbilityDef* pdef = Abilities[ability].second.Get();
        if (pdef != 0) {
            long level = pdef->ExperienceCostsToUpgrade.size() - 1;
            if (level < 0)
                level = 0;
            return Min(level, MAX_ABILITY_LEVEL);
        }
    }
    return 0;
}

void CTCInventoryAbilities::UpgradeAbility(EHeroAbility ability)
{
    long level = Abilities[ability].first;
    if (level > -1) {
        if (level < GetAbilityMaximumLevel(ability)) {
            ++Abilities[ability].first;
            UpdateWillMorph();
        }
    } else {
        static_cast<CThingPlayerCreature*>(ParentThing)->LearnAbility(ability, true, -1, true);
    }
    CTCHeroStats* pstats;
    if (ParentThing->GetTC(&pstats))
        pstats->SetAge(GetDefinitionManager().PeekGlobalDef().AgeIncreasePerLevelUp + pstats->GetAge());
}
#pragma optimize("y", on)
void CTCInventoryAbilities::ForceAbilityLevelTo(EHeroAbility ability, long level)
{
    long maximum = GetAbilityMaximumLevel(ability);
    if (level < 0)
        level = 0;
    else if (level > maximum)
        level = maximum;
    Abilities[ability].first = level;
    UpdateWillMorph();
}
