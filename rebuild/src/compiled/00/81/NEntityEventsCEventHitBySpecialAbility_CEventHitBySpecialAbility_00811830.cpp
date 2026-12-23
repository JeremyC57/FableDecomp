// NEntityEvents::CEventHitBySpecialAbility::CEventHitBySpecialAbility(const CHitParameters& params, EHeroAbility ability) -- a hit event for a hero special ability: aggressive unless the ability's CHeroAbilityDef says otherwise
// Leaf: ??0CEventHitBySpecialAbility@NEntityEvents@@QAE@ABVCHitParameters@@W4EHeroAbility@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_INDEX_CHEROABILITYDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_CTOR
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBYSPECIALABILITY_TYPE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NEntityEvents_CEventHitBy.h"

namespace NEntityEvents {

CEventHitBySpecialAbility::CEventHitBySpecialAbility(const CHitParameters& params, EHeroAbility ability)
    : CEventHitBase(params), Ability(ability), Aggressive(true)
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
