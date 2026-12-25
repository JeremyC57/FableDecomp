// CTCGhostSword::CTCGhostSword(CThing& parent) -- the ghost-sword component: empty lists, fetches its def, sets the fade-in timer and the owner's level of the ability
// Leaf: ??0CTCGhostSword@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C5560, `ret 4`; vtable 0x0126E494.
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
#define FABLE_RETAIL_CTCGHOSTSWORD
#define FABLE_RETAIL_CTCGHOSTSWORD_FRAME
#define FABLE_RETAIL_VT_CTCGHOSTSWORD
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CSpecialAbilitiesGhostSwordDef.h"
#include "engine/CTCGhostSword.h"

CTCGhostSword::CTCGhostSword(CThing& parent)
    : CTCBase(parent), FadeInTimer(0), SpellLevel(0), PItemRemoved(0), CutSceneCancelled(false)
{
    long def_index;
    {
        CCharString def_name("SPECIAL_ABILITIES_GHOST_SWORD_DEF");
        def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(def_name, 1);
    }
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    FadeInTimer = (long)(CMainGameComponent::GetConstantFPS() * PDef->FadeInTime);
    const CTCInventoryAbilities* inventory_abilities;
    if (GetParentThing().PeekTC(&inventory_abilities))
        SpellLevel = inventory_abilities->GetAbilityLevel(HERO_ABILITY_GHOST_SWORD_SPELL);
}
