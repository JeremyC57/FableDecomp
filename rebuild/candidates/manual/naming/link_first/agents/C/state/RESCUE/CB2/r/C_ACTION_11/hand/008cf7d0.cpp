
static FABLE_FORCEINLINE CTCKrakenTentacle* GetTentacle(const CIntelligentPointer<CThingCreatureBase>& creature)
{
    CTCKrakenTentacle* tentacle;
    creature.Get()->GetTC(TCI_KRAKEN_TENTACLE, &tentacle);
    return tentacle;
}

void CCreatureAction_TentacleStrikeLoop::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCKrakenTentacle* tentacle = GetTentacle(PCreature);
    if (!Interrupt && CWorld::GetFrame() - StartTick <= (long)(tentacle->GetTentacleDef().TentacleSmackDownTime * CMainGameComponent::GetConstantFPS()))
        PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleStrikeLoop(*PCreature.Get(), StartTick));
    else
        PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleStrikeOutOf(*PCreature.Get()));
}
