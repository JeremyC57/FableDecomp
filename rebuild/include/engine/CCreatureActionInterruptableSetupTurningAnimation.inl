void CCreatureAction_InterruptableMidAttackAutoTurn::SetupTurningAnimation(float rotation_angle)
{
    const CThingCreatureBase* ptarget_creature = 0;
    if (IS_THING_ALIVE(PTarget) && (PTarget->GetTypeFlags() & 8))
        ptarget_creature = static_cast<const CThingCreatureBase*>(PTarget.Get());

    if (IsMeleeFlourish() && !PMeleeAbilityDef.IsNull()) {
        CDefPointer<const CMeleeCombatAbilityDef> pmelee_ability = PMeleeAbilityDef;
        if (pmelee_ability->FlourishAnimName != "") {
            const CTCCreatureModeManager* ptc_cmm;
            PCreature->PeekTC(&ptc_cmm);
            const CAnimationEntry* pcombt_anim;
            {
                CCharString name = pmelee_ability->FlourishAnimName.GetString();
                const CTCCreatureModeManager::CModeBase& mode = ptc_cmm->GetCurrentMode();
                pcombt_anim = &PCreature->GetCombatAnimationSet().GetAnim(name,0,mode.GetAnimFilter());
            }
            std::vector<const CAnimationEntry*> combat_anims;
            combat_anims.push_back(pcombt_anim);
            SetCombatAnimation(combat_anims);
            return;
        }
    }

    bool bandit_slayer = false;
    CTCHitLocations* ptc_hit_locations;
    if (IS_THING_ALIVE(PTarget) && PTarget->GetTC(&ptc_hit_locations)) {
        const NHitLocations::CHitLocation* ploc = static_cast<const CTCHitLocations*>(ptc_hit_locations)->GetPDefaultHitLocation();
        if (ploc) {
            CDefPointer<const CArmourDef> parmour_def = ploc->GetArmourDef();
            if (!parmour_def.IsNull() && parmour_def->AugmentationResponse.find(static_cast<EObjectAugmentationType>(0x200)) != parmour_def->AugmentationResponse.end()) {
                const CTCCarrying* ptc_carrying;
                if (PCreature->PeekTC(&ptc_carrying)) {
                    CThing* pweapon = ptc_carrying->GetThingInPrimarySlot();
                    const CTCObjectAugmentations* ptc_aug;
                    if (IS_THING_ALIVE(pweapon) && pweapon->PeekTC(&ptc_aug) && ptc_aug->HasAugmentationOfType(static_cast<EObjectAugmentationType>(0x200)))
                        bandit_slayer = true;
                }
            }
        }
    }
    std::vector<const CAnimationEntry*> valid_regular_anims, valid_ko_anims, valid_ko_flourish_anims;
    for (std::vector<const CAnimationEntry*>::const_iterator it = CombatAnimations.begin();
         it != CombatAnimations.end(); ++it) {
        const CAnimationEntry& cmbt_anim = **it;
        const CAnimComponentCombatMisc* pcombat;
        cmbt_anim.GetComponent(&pcombat);
        const bool anim_flourish = pcombat->MeleeFlourish;
        const bool anim_ko = pcombat->MeleeKnockdown;
        bool anim_allowed = true;
        if (anim_flourish && !bandit_slayer)
            anim_allowed = false;
        if (!IsMeleeFlourish() && anim_flourish)
            anim_allowed = false;
        if (anim_ko && !IsMeleeFlourish() && !IsKnockdownStrike())
            continue;
        if (anim_allowed) {
            if (anim_flourish)
                valid_ko_flourish_anims.push_back(&cmbt_anim);
            else if (anim_ko)
                valid_ko_anims.push_back(&cmbt_anim);
            else
                valid_regular_anims.push_back(&cmbt_anim);
        }
    }
    if (!valid_ko_flourish_anims.empty()) {
        CDefPointer<const CHeroCombatDef> phero_combat_def = PCreature->GetPHeroCombatDef();
        if (!phero_combat_def->MeleeFlourishAllowBreakingOfRotation) {
            std::sort(valid_ko_flourish_anims.begin(),valid_ko_flourish_anims.end(),CTurningAnimCompare(rotation_angle));
            valid_ko_flourish_anims.erase(valid_ko_flourish_anims.begin()+1,valid_ko_flourish_anims.end());
        }
        SetCombatAnimation(valid_ko_flourish_anims);
    } else {
        std::vector<const CAnimationEntry*> combat_anims(!valid_ko_anims.empty() ? valid_ko_anims : valid_regular_anims);
        combat_anims.erase(std::remove_if(combat_anims.begin(), combat_anims.end(),
            std::not1(CTurningAnimCompare(rotation_angle))), combat_anims.end());
        if (!combat_anims.empty()) {
            SetCombatAnimation(combat_anims);
        } else {
            combat_anims = !valid_ko_anims.empty() ? valid_ko_anims : valid_regular_anims;
            SetCombatAnimation(combat_anims);
        }
    }
}
