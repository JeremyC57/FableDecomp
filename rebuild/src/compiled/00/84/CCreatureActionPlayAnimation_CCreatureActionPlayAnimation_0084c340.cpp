// Leaf: ??0CCreatureAction_PlayAnimation@@QAE@ABV0@@Z
// CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(const CCreatureAction_PlayAnimation&) -- copy constructor: base copy, then every play setting copied member by member
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084C340, length 99 bytes (+ int3 padding). Vtable 0x01273A0C.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0 (out-of-line base copy constructor).
// Shape: `ret 4`; the source rides in edi; the vtable store follows the base copy, then the six members in declaration order
// (bytes through al/cl/dl, the loop count as a dword) -- the explicit memberwise copy constructor (used by Clone).

#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
class CCreatureAction_PlayAnimation : public CCreatureActionBase {   // vtable 0x01273A0C; members = engine header names (PDB +0xb4.. sit 0xc high)
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void FinishAction();
    virtual bool IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const;
    virtual CCreatureActionBase *Clone() const;
public:
    bool UseAnimationMovement;              // +0xa8
    bool UsePhysics;                        // +0xa9
    bool StayOnLastFrame;                   // +0xaa
    bool Looping;                           // +0xab
    long NumberOfTimesToLoop;               // +0xac
    bool AnimMayNeedCameraPositionUpdatedInSpeakAndWait;   // +0xb0
    CCreatureAction_PlayAnimation(const CCreatureAction_PlayAnimation& other);
};

CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(const CCreatureAction_PlayAnimation& other)
    : CCreatureActionBase(other)
    , UseAnimationMovement(other.UseAnimationMovement)
    , UsePhysics(other.UsePhysics)
    , StayOnLastFrame(other.StayOnLastFrame)
    , Looping(other.Looping)
    , NumberOfTimesToLoop(other.NumberOfTimesToLoop)
    , AnimMayNeedCameraPositionUpdatedInSpeakAndWait(other.AnimMayNeedCameraPositionUpdatedInSpeakAndWait)
{
}