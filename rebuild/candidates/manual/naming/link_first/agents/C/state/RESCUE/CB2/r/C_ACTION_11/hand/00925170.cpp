
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                  // +0x18
};

class CAIStateGroup_KrakenTentacleRise : public CAIStateGroupBase {
public:
    CAIStateGroup_KrakenTentacleRise();                                     // 0x008FE6E1
    virtual bool IsRunnable();                                                     // slot 11 0x00924420
protected:
    virtual void Update();                                                         // slot 12 0x00925170
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_KrakenTentacleRise) == 0x14);

void CAIStateGroup_KrakenTentacleRise::Update()
{
    AIAction_PerformActionAndWait(CCreatureAction_TentacleRise(*PBrain->PCreature), false);
    Terminate();
}