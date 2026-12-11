#ifndef FABLE_ENGINE_CAI_STATE_GROUP_KID_PLAY_HOPSCOTCH_H
#define FABLE_ENGINE_CAI_STATE_GROUP_KID_PLAY_HOPSCOTCH_H
#include "engine/CAIStateGroupBase.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
// Ego_r 0x68-byte layout and FableWin original protected/public procedure names.
class CAIStateGroup_KidPlayHopscotch : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* __fastcall Alloc();
    static CCharString __fastcall GetName();
    virtual void Cleanup();
protected:
    virtual void InitStateGroup(const CWorld&,CThingAICreature&);
    virtual bool IsRunnable();
    virtual void OnActivate();
    virtual void Update();
private:
    bool TookActionPoint;
    CIntelligentPointer<CThing> PHopscotchBoard;
    long HopscotchStartIndex;
    C3DVector StartPos, FacePos, HopscotchForwardVec, HopscotchRightVec;
    long CreationFrame, FramesPerMin;
    bool Fatigued;
    long ActivationCount;
    float ActivationFrequency;
};
FABLE_STATIC_ASSERT_AT(29, sizeof(CAIStateGroup_KidPlayHopscotch)==0x68);
#endif
