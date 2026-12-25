
static FABLE_FORCEINLINE CTCTargeted* GetTargeted(const CIntelligentPointer<CThingCreatureBase>& creature)
{
    CTCTargeted* component;
    creature.Get()->GetTC(TCI_TARGETED, &component);
    return component;
}

void CCreatureAction_TentacleRise::FinishAction()
{
    CTCCreatureModeManager* modeManager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager))
        modeManager->RemoveMode(0x54);
    GetTargeted(PCreature)->SetTargetable(true);
    CCombatActionBase::FinishAction();
    PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleIdle(*PCreature.Get()));
}
