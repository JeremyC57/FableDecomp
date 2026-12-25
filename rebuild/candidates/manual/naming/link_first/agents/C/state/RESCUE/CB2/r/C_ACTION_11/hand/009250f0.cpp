
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                  // +0x18
};

class CAIStateGroup_KrakenTentacleIdle : public CAIStateGroupBase {
public:
    CAIStateGroup_KrakenTentacleIdle();                                     // 0x008FE6BC
protected:
    virtual void Update();                                                         // slot 12 0x009250F0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_KrakenTentacleIdle) == 0x14);

void CAIStateGroup_KrakenTentacleIdle::Update()
{
    while (!IsStopping()) {
        if (AIAction_PerformAction(CCreatureAction_TentacleIdle(*PBrain->PCreature)) != 2)
            break;
    }
    Terminate();
}