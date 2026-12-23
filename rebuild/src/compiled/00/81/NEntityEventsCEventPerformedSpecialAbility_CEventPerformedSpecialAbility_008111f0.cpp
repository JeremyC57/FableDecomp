// NEntityEvents::CEventPerformedSpecialAbility::CEventPerformedSpecialAbility(EHeroAbility ability) -- the "hero performed a special ability" event: aggressive unless the ability's CHeroAbilityDef says otherwise
// Leaf: ??0CEventPerformedSpecialAbility@NEntityEvents@@QAE@W4EHeroAbility@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_INDEX_CHEROABILITYDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE
#include "fable_string.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NEntityEvents_CEventPerformedSpecialAbility.h"

namespace NEntityEvents {

CEventPerformedSpecialAbility::CEventPerformedSpecialAbility(EHeroAbility ability)
    : Ability(ability), Aggressive(true)
{
    CDefinitionManager& manager = CGameDefinitionManager::Get();
    long count = manager.GetNoInstantiatedDefsOfType("HERO_ABILITY");
    for (long i = 1; i < count; ++i) {
        CDefPointer<const CHeroAbilityDef> def;
        manager.GetDef("HERO_ABILITY", i, &def);
        if (def->Ability == Ability) {
            Aggressive = def->Aggressive;
            return;
        }
    }
}

}
