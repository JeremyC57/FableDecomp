// CTCSummonSpell::CTCSummonSpell(CThing& parent) -- the summon-spell component: fetches its def, looks up the base creature's def once for the class, sets the fade-in timers and the owner's level of the ability
// Leaf: ??0CTCSummonSpell@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079A6E0, 305 bytes, `ret 4`; vtable 0x0126C2B4.
// TU: the destructor 0x0079A620 is in the same file. Only then the deleting destructor 0x0079BDF0 beside the class table takes it in line, as Fable.exe has it.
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
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CTCSUMMONSPELL
#define FABLE_RETAIL_CTCSUMMONSPELL_MINION
#define FABLE_RETAIL_VT_CTCSUMMONSPELL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CSpecialAbilitiesSummonSpellDef.h"
#include "engine/CTCSummonSpell.h"

CTCSummonSpell::CTCSummonSpell(CThing& parent)
    : CTCBase(parent), JustReleased(true), FadeInTimer(0), CurFadeInTimer(0), SpellLevel(0), CurTimer(0),
      PItemRemoved(0), CutSceneCancelled(false)
{
    long def_index;
    {
        CCharString def_name("SPECIAL_ABILITIES_SUMMON_SPELL_DEF");
        def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(def_name, 1);
    }
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    if (CurrentCreatureGlobalDefNum == -1)
        CurrentCreatureGlobalDefNum = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(PDef->BaseSummonCreatureName.GetString());
    FadeInTimer = CurFadeInTimer = (long)(CMainGameComponent::GetConstantFPS() * PDef->FadeInTime);
    const CTCInventoryAbilities* inventory_abilities;
    if (GetParentThing().PeekTC(&inventory_abilities))
        SpellLevel = inventory_abilities->GetAbilityLevel(HERO_ABILITY_SUMMON_SPELL);
}

// 0x0079A620: destroys PItemRemoved and Minion, releases PDef, then ~CTCBase
CTCSummonSpell::~CTCSummonSpell()
{
}
