// CCreatureAction_PlayAnimationWithLookTurning::CCreatureAction_PlayAnimationWithLookTurning(CThingCreatureBase&, const CCharString&, const CSoundPair&, bool, bool, long, long) -- the play-animation-by-name base with the camera-update flag cleared, then the look-turning vtable
// Leaf: ??0CCreatureAction_PlayAnimationWithLookTurning@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N3JJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00842DB0, 58 bytes, `ret 1Ch`, returns this.
// Identity: ??0CCreatureAction_PlayAnimationWithLookTurning@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N3JJ@Z (Ego_r.pdb); the own vtable stored after the base constructor is 0x012740F4 =
//   CCreatureAction_PlayAnimationWithLookTurning (RTTI). The manifest label "CCreatureAction_PlayAnimation_ConstructorWithString" is descriptive.
// Callee: CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation 0x008424F0 (landed; the animation-name overload).
// Layout: the class adds no data to its 0xB4-byte base (the landed Clone 0x0084C4E0 model).
// Shape: an init-list base call with the arguments passed straight through (re-read from the stack right to left), then
//   the derived vtable store; the PDB reference parameters.
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCreatureAction_PlayAnimation.h"
class CCreatureActionBase;
class CThingCreatureBase;
class CAnimationEntry;
class CCharString;
class CSoundPair;


class CCreatureAction_PlayAnimationWithLookTurning : public CCreatureAction_PlayAnimation {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsPreventingLookTurning() const;
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
   // vtable 0x012740F4, adds no data
public:
    CCreatureAction_PlayAnimationWithLookTurning(CThingCreatureBase& owner, const CCharString& animName, const CSoundPair& sound,
                                                 bool useAnimationMovement, bool usePhysics, long c, long d);
};

CCreatureAction_PlayAnimationWithLookTurning::CCreatureAction_PlayAnimationWithLookTurning(CThingCreatureBase& owner,
        const CCharString& animName, const CSoundPair& sound, bool useAnimationMovement, bool usePhysics, long c, long d)
    : CCreatureAction_PlayAnimation(owner, animName, sound, useAnimationMovement, usePhysics, false, c, d)
{
}