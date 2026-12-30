exec(open('SCRATCH/lanes/CB3/nc6/mk1.py').read().split('# 0065c2d0')[0])
t=open(N+'hsrc/005eea9b.cpp').read()
h=t[:t.index('enum EMessageEventType;')]
w('005eea9b','// CTCInventoryAbilities::OnSpecialAbilityUsed(EHeroAbility ability, bool from_quick_access) -- cast a special ability: if allowed, use it through the special-abilities component, post the cast message, charge the will cost and train the stat; else play the cast-failed sound\n// Leaf: ?OnSpecialAbilityUsed@CTCInventoryAbilities@@QAEXW4EHeroAbility@@_N@Z\n'+D('CVECTORMAP_LOWERBOUND_SPEED_OWNER CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27 TRADE_COMPONENT_QUERY_PASS33 CTHING_COMPONENT_QUERY_PASS27 CTCBASE CTHING CTHING_GETTC_EXPANDED STLP_BITSET_TEST_DECL CCHARSTRING CWIDESTRING CCLASS DEF_CLASS_BASE STLP_LIST CTCINVENTORYBASE CTCINVENTORYABILITIES CTCINVENTORYABILITIES_ASSIGN CTCINVENTORYABILITIES_ONSPECIALABILITYBUTTONPRESSED CTCHEROSTATS CTCHEROSTATS_SERIALISE CTCHEROSTATS_MODIFYSTAMINA CTCHERO_TITLE CTCSUMMONSPELL CTCSPECIALABILITIES_FULL CTCSPECIALABILITIES_GUI_DRAW_PASS23 CTCSPECIALABILITIES_USE CTCSPECIALABILITIES_TOGGLEUSINGABILITY CTCHEROEXPERIENCE CTCSOUNDPLAYER CWORLD CWORLD_MESSAGEEVENTMANAGER CTCBASE_GETWORLD CMAINGAMECOMPONENT')+inc('fable_string.h engine/ETCInterfaceType.h engine/CThing.h engine/CTCHeroStats.h engine/CTCHero.h engine/CTCSummonSpell.h engine/CTCSpecialAbilities.h engine/CTCHeroExperience.h engine/CTCSoundPlayer.h engine/CHeroAbilityDef.h engine/CMessageEventManager.h engine/EMessageEventType.h engine/CWorld.h engine/CMainGameComponent.h engine/CTCInventoryAbilities.h')+SZ+'''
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
''')
