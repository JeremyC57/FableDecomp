
class CTCKrakenTentacle { public:
    void QueueStrikeDamage();                   // 0x007F1170
};

void CCreatureAction_TentacleStrikeInto::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCCreatureModeManager* modeManager;
    if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager))
        modeManager->AddMode(0x53);
    PTCTentacle->QueueStrikeDamage();
    PCreature.Get()->SetCurrentAction(CCreatureAction_TentacleStrikeLoop(*PCreature.Get()));
}
