// CTCTurncoatSpell::CTCTurncoatSpell(CThing& parent) -- the turncoat component: marks the ability as the current one, fetches its def and the owner's level, sets stamina and resistance cost per frame and the experience timer
// Leaf: ??0CTCTurncoatSpell@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C6760, `ret 4`; vtable 0x0126E5C4.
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
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_DIVINE_WRATH_CTOR_PASS28
#define FABLE_RETAIL_CTCTURNCOATSPELL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EHeroAbility.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CSpecialAbilitiesTurncoatSpellDef.h"
#include "engine/CTCTurncoatSpell.h"

CTCTurncoatSpell::CTCTurncoatSpell(CThing& parent)
    : CTCBase(parent), Timer(HERO_ABILITY_TURNCOAT_SPELL, GetParentThing()), LevelOfSpell(0), LoopingSound(0), PItemRemoved(0),
      AccModifyStamina(0), AccModifyResistance(0), TurncoatingEffectOnMeOutOfRange(0), InRange(false), CurXPFrameCounter(0), XPFrameCounter(0)
{
    CTCSpecialAbilities* special_abilities;
    if (GetParentThing().GetTC(&special_abilities))
        special_abilities->LockAbilitiyMutex(HERO_ABILITY_TURNCOAT_SPELL);
    long def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("SPECIAL_ABILITIES_TURNCOAT_SPELL_DEF", 1);
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    const CTCInventoryAbilities* inventory_abilities;
    if (GetParentThing().PeekTC(&inventory_abilities))
        LevelOfSpell = inventory_abilities->GetAbilityLevel(HERO_ABILITY_TURNCOAT_SPELL);
    float stamina = PDef->StaminaCostPerSec[LevelOfSpell] / CMainGameComponent::GetConstantFPS();
    StaminaModify = (long)stamina;
    PerFrameStaminaModify = stamina - StaminaModify;
    float resistance = PDef->ResistanceDamagePerSec[LevelOfSpell] / CMainGameComponent::GetConstantFPS();
    ResistanceModify = (long)resistance;
    PerFrameResistanceModify = resistance - ResistanceModify;
    CurXPFrameCounter = XPFrameCounter = (long)(CMainGameComponent::GetConstantFPS() * PDef->TurncoatXPUpEveryNSecs[LevelOfSpell]);
}
