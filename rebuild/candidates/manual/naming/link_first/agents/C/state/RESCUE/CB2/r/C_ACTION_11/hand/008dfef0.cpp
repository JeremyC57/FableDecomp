
namespace NCreatureMode {

struct CModeBase {                         // CTCCreatureModeManager::CModeBase
    virtual ~CModeBase();
    CThingCreatureBase* m_pThing;          // +0x04
};

struct CModeSummonerDie : CModeBase {
    unsigned char _pad08[0x74 - 0x08];     // CModeStandBase state
    long          m_framesToDie;           // +0x74
    virtual void FrameUpdate();
};

void CModeSummonerDie::FrameUpdate()
{
    if (--m_framesToDie <= 0) {
        CThingCreatureBase* creature = m_pThing;
        if (creature->GetType() == 1)
            creature->SetCurrentAction(CCreatureAction_SummonerDead(*creature));
    }
}

} // namespace NCreatureMode
