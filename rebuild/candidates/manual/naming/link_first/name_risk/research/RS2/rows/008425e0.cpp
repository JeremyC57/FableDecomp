// CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase*, CAnimationEntry*, bool, bool, long, const CSoundPair&, bool, bool, bool, long, long) -- base CCreatureActionBase(owner, -1.0, 1.0, animation, sound, c, d), then every play setting from the arguments
// Leaf: ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@_N2JABVCSoundPair@@222JJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008425E0, length 117 bytes. Vtable 0x01273A0C.
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float, CAnimationEntry*, const CSoundPair&, long, long) @ 0x00693B30.
// Shape: the full overload (`ret 2Ch`): stay-on-last-frame, looping and the loop count come third to fifth, the sound sixth, the
// movement/physics/camera flags seventh to ninth; initialiser-list members in declaration order.
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;
class CThing;
class CAnimationEntry;
class CCharString;
class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (register-zeroed stack stores)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

class CCreatureAction_PlayAnimation : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void FinishAction();
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const;
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x01273A0C; members = engine header names (PDB +0xb4.. sit 0xc high)
    bool UseAnimationMovement;              // +0xa8
    bool UsePhysics;                        // +0xa9
    bool StayOnLastFrame;                   // +0xaa
    bool Looping;                           // +0xab
    long NumberOfTimesToLoop;               // +0xac
    bool AnimMayNeedCameraPositionUpdatedInSpeakAndWait;   // +0xb0
    CCreatureAction_PlayAnimation(CThingCreatureBase& owner, const CAnimationEntry& animation, bool stayOnLastFrame, bool looping, long numberOfTimesToLoop,
                                  const CSoundPair& sound, bool useAnimationMovement, bool usePhysics, bool cameraUpdate, long c, long d);
};

CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& owner, const CAnimationEntry& animation, bool stayOnLastFrame, bool looping, long numberOfTimesToLoop,
                                                             const CSoundPair& sound, bool useAnimationMovement, bool usePhysics, bool cameraUpdate, long c, long d)
    : CCreatureActionBase(owner, -1.0f, 1.0f, animation, sound, c, d)
    , UseAnimationMovement(useAnimationMovement)
    , UsePhysics(usePhysics)
    , StayOnLastFrame(stayOnLastFrame)
    , Looping(looping)
    , NumberOfTimesToLoop(numberOfTimesToLoop)
    , AnimMayNeedCameraPositionUpdatedInSpeakAndWait(cameraUpdate)
{
}