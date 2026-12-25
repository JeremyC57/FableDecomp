
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                  // +0x18
};

class CAIStateGroup_KrakenTentacleAttack : public CAIStateGroupBase {
public:
    CAIStateGroup_KrakenTentacleAttack();                                   // 0x008FE706
protected:
    virtual bool IsRunnable();                                                     // slot 11 0x009244D0
    virtual void Update();                                                         // slot 12 0x009251E0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_KrakenTentacleAttack) == 0x14);

void CAIStateGroup_KrakenTentacleAttack::Update()
{
    AIAction_PerformActionAndWait(CCreatureAction_TentacleStrikeInto(*PBrain->PCreature), false);
    Terminate();
}