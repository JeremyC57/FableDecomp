void CCreatureAction_InterruptableMidAttackAutoTurn::Initialise()
{
    FABLE_RETAIL_ASSERT(PCreature->IsPlayerCharacter());
    FABLE_RETAIL_ASSERT(RequiredFacing.GetSquaredMagnitude() < GFSqr(1.0f + DELTA_NOTIONAL_ZERO));

    SetCombatAnimation("STRIKE_MEDIUM_FRONT");
    C3DVector player_facing = PCreature->GetPhysicsTC()->GetFacingVector();
    float dot_result = player_facing.Dot(RequiredFacing);
    if (dot_result < -1.0f)
        dot_result = -1.0f;
    else if (dot_result > 1.0f)
        dot_result = 1.0f;
    float rotation_angle = (GFArcCos(dot_result)) * GFGetSign((RequiredFacing ^ player_facing).Z);
    SetupTurningAnimation(rotation_angle);
    CCombatActionBase::Initialise();

    const CAnimationEntry* combat_anim = GetPAnimationEntry().Get();
    float anim_rotated_angle;
    combat_anim->GetRotationInAnimation(anim_rotated_angle);
    float delta_angle = anim_rotated_angle - rotation_angle;
    C3DVector new_facing = PCreature->GetPhysicsTC()->GetFacingVector();
    new_facing.Rotate(C3DVector(0.0f, 0.0f, 1.0f), -delta_angle);
    PCreature->GetPhysicsTC()->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), new_facing));

    if (!GetPMeleeAbility().IsNull()) {
        CTCCombat* ptc_combat;
        if (PCreature->GetTC(&ptc_combat))
            ptc_combat->SetIsInMiddleOfFlourishAction(true);
    }

    const CAnimComponentCombatMisc* pcombat;
    combat_anim->GetComponent(&pcombat);
    if (pcombat->IsMeleeFlourish()) {
        float fade_out_time = 0.1f;
        float fade_in_time = 0.1f;
        float duration = 0.25f;
        CMainGameComponent::Get()->GetDisplayEngine().StartScreenFadeOut(fade_out_time, fade_in_time,
            CRGBColour(255, 255, 255), duration);

        const CAnimComponentCombatFlourishTargetOffset* poffset;
        combat_anim->GetComponent(&poffset);
        if (poffset->IsTargetOffset() && IS_THING_ALIVE(PTarget)) {
            C2DVector offset_vector = poffset->GetTargetOffsetVector();
            const float RADIAL_DISTANCE_OFF_FROM_CREATURE = offset_vector.X;
            const float ANGLE_OFF_CREATURE_FACING = offset_vector.Y;
            CTCPhysicsBase* ptc_phys = PCreature->GetPhysicsTC();
            C3DVector pos = ptc_phys->GetPosition();
            C3DVector facing = ptc_phys->GetFacingVector();
            C3DVector perpendicular = facing.CrossWithUp();
            FABLE_RETAIL_ASSERT(IS_THING_ALIVE(PTarget));
            CTCPhysicsBase* ptc_target_phys = PTarget->GetPhysicsTC();
            C3DVector line_to_me = (facing * (float)GFCos(ANGLE_OFF_CREATURE_FACING) +
                perpendicular * (float)GFSin(ANGLE_OFF_CREATURE_FACING)) * RADIAL_DISTANCE_OFF_FROM_CREATURE;
            ptc_target_phys->SetPosition(pos + line_to_me);
            ptc_target_phys->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), -line_to_me));
        }

        const CAnimComponentStrikeResponseAnim* presponse_anim;
        combat_anim->GetComponent(&presponse_anim);
        if (presponse_anim->GetResponseAnimName() != "") {
            FABLE_RETAIL_ASSERT((PTarget->GetTypeFlags() & 8) > 0);
            CThingCreatureBase* ptarget_creature = GFDebugPDynamicCast(PTarget.Get(), static_cast<CThingCreatureBase*>(0));
            ptarget_creature->SetCurrentAction(CCombatAction_GenericStrikeResponseKnockdown(
                *ptarget_creature, PCreature.Get(), presponse_anim->GetResponseAnimName()));
        }
    }
}
