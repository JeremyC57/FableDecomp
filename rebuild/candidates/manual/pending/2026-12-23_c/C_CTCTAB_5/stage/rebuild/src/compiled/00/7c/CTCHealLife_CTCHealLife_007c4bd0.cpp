// CTCHealLife::CTCHealLife(CThing& parent) -- the heal-life component: empty lists, fetches its def and the owner's level of the ability, starts the healing effect
// Leaf: ??0CTCHealLife@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C4BD0, `ret 4`; vtable 0x0126E36C.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_VT_CTCHEALLIFE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCHealLife.h"

CTCHealLife::CTCHealLife(CThing& parent)
    : CTCBase(parent), TotalHealthAccum(0), LoopingSound(0), SpellLevel(0), PItemRemoved(0), PHealingTarget(0)
{
    long def_index;
    {
        CCharString def_name("SPECIAL_ABILITIES_HEAL_LIFE_DEF");
        def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(def_name, 1);
    }
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    const CTCInventoryAbilities* inventory_abilities;
    if (GetParentThing().PeekTC(&inventory_abilities))
        SpellLevel = inventory_abilities->GetAbilityLevel(HERO_ABILITY_HEAL_LIFE_SPELL);
    StartHealingEffect();
}
