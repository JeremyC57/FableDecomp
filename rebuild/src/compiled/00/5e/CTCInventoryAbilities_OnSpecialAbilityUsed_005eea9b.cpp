// CTCInventoryAbilities::OnSpecialAbilityUsed(EHeroAbility ability, bool from_quick_access) -- cast a special ability: if allowed, use it through the special-abilities component, post the cast message, charge the will cost and train the stat; else play the cast-failed sound
// Leaf: ?OnSpecialAbilityUsed@CTCInventoryAbilities@@QAEXW4EHeroAbility@@_N@Z
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ASSIGN
#define FABLE_RETAIL_CTCINVENTORYABILITIES_ONSPECIALABILITYBUTTONPRESSED
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCSUMMONSPELL
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GUI_DRAW_PASS23
#define FABLE_RETAIL_CTCSPECIALABILITIES_USE
#define FABLE_RETAIL_CTCSPECIALABILITIES_TOGGLEUSINGABILITY
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CTCBASE_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCHero.h"
#include "engine/CTCSummonSpell.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CHeroAbilityDef.h"
#include "engine/CMessageEventManager.h"
#include "engine/EMessageEventType.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCInventoryAbilities.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

void CTCInventoryAbilities::OnSpecialAbilityUsed(EHeroAbility ability, bool from_quick_access)
{
    CTCSpecialAbilities* special_abilities;
    if (!ParentThing->GetTC(&special_abilities))
        return;
    if (special_abilities->ToggleUsingAbility(ability))
        return;
    if (IsAbleToUseAbility(ability, true)) {
        CTCHeroStats* stats = 0;
        ParentThing->GetTC(&stats);
        const CTCHero* hero;
        if (!ParentThing->PeekTC(&hero))
            return;
        if (!hero->WillUsable)
            return;
        std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >* ability_list = &Abilities;                                 // read through the pointer: Fable.exe has the index before the start in the address
        std::vector<std::pair<long, CDefPointer<const CHeroAbilityDef> > >& abilities = *ability_list;
        CDefPointer<const CHeroAbilityDef> def = abilities[ability].second;
        long stamina_change = -def->StaminaCost[abilities[ability].first];
        if (ability == HERO_ABILITY_SUMMON_SPELL) {
            const CTCSummonSpell* summon_spell;
            if (ParentThing->PeekTC(&summon_spell))
                stamina_change = -summon_spell->GetResetCreatureManaCost();
        }
        if (special_abilities->UseSpecialAbility(ability)) {
            CurrentSpecialAbilityUsedFromQuickAccess = from_quick_access;
            CThing* parent = ParentThing;
            long frames = CMainGameComponent::GetConstantFPS();
            CMessageEventManager& messages = GetWorld().GetMessageEventManager();
            messages.AddMessage(MESSAGE_EVENT_HERO_CAST_SPELL, frames, parent->GetPos(), 0, 0, 0.0f, 0.0f, ability);
            stats->ModifyStaminaBy(stamina_change);
            ++stats->NumberOfTimesUsedAbility[ability];
            if (ability != HERO_ABILITY_LIGHTNING_SPELL && ability != HERO_ABILITY_TURNCOAT_SPELL && ability != HERO_ABILITY_DIVINE_WRATH_SPELL
                && ability != HERO_ABILITY_UNHOLY_POWER_SPELL) {
                CTCHeroExperience* experience = 0;
                ParentThing->GetTC(&experience);
                experience->AddTrainableStatExperience(def->Stat, def->StatExperienceGainedOnUse);
            }
        }
    } else {
        CTCSoundPlayer* sound_player;
        if (ParentThing->GetTC(&sound_player))
            sound_player->PlayAttachedCriteria("HERO_ABILITY_CAST_FAILED", true, false, false, -1);
    }
}
