// CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& owner, const CCharString& animName, float transitionInTime, const CSoundPair& sounds, bool useAnimationMovement, bool usePhysics, bool animMayNeedCameraPositionUpdatedInSpeakAndWait, long interruptionGroupID, long interruptionPriority) -- the base action (speeds -1 / 1) on a copy of the owner's random loaded animation of that name whose transition-in time is the given seconds * 15, then the play settings: no last-frame hold, no loop, loop count 0
// Leaf: ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@MABVCSoundPair@@_N33JJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00843A80, 182 bytes, thiscall, `ret 24h`, returns this. Vtable 0x01273A0C.
// Identity (proven): it stores vtable 0x01273A0C (RTTI .?AVCCreatureAction_PlayAnimation@@); of the five Ego_r.pdb
//   CCreatureAction_PlayAnimation ctors only ??0..@AAVCThingCreatureBase@@ABVCCharString@@MABVCSoundPair@@_N33JJ@Z (donor
//   0x0051E1D0) takes nine arguments (`ret 24h`) with a float third (fld/fmul/_ftol2 here); its landed callers 0x0056A980 and
//   0x009574D0 bind the same (name, float, sounds, 3 x bool, 2 x long) overload.
// Callees: CCreatureActionBase::GetRandomAnimFromName 0x006924B0 (protected static __fastcall),
//   CAnimationEntry::CAnimationEntry(const CAnimationEntry&, long) 0x005DEC70 (PDB), CCreatureActionBase::
//   CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   _ftol2; the CAnimationEntry temporary's inline destructor releases its CIVCountedPointer<CAnimComponentMap> Components
//   (CIVCountedPointeeBase slot 1 = Delete). Float pool 0x0124E640 = 15.0f.
// Layout: Ego_r.pdb CAnimationEntry (0x10: BankIndex, AnimName, GroupName, Components) and CCreatureAction_PlayAnimation
//   (UseAnimationMovement +0xA8 .. AnimMayNeedCameraPositionUpdatedInSpeakAndWait +0xB0, engine/CCreatureAction_PlayAnimation.h);
//   modelled locally because the engine headers are flat (no vptr hierarchy, no member functions).
// Shape: the landed CCreatureAction_SheatheItemToInventory ctor 0x0069EF80 (CAnimationEntry temporary built in the frame,
//   released after the base ctor, null store elided).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CANIMATIONENTRY_TRANSITION_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSoundPair.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayAnimation.h"

CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase& owner, const CCharString& animName,
        float transitionInTime, const CSoundPair& sounds, bool useAnimationMovement, bool usePhysics,
        bool animMayNeedCameraPositionUpdatedInSpeakAndWait, long interruptionGroupID, long interruptionPriority)
    : CCreatureActionBase(owner, -1.0f, 1.0f,
          CAnimationEntry(GetRandomAnimFromName(owner, animName), (long)(transitionInTime * 15.0f)), sounds,
          interruptionGroupID, interruptionPriority)
    , UseAnimationMovement(useAnimationMovement)
    , UsePhysics(usePhysics)
    , StayOnLastFrame(false)
    , Looping(false)
    , NumberOfTimesToLoop(0)
    , AnimMayNeedCameraPositionUpdatedInSpeakAndWait(animMayNeedCameraPositionUpdatedInSpeakAndWait)
{
}
