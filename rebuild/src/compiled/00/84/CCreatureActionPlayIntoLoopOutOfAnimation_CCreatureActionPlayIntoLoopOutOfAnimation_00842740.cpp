// Leaf: ??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@11J_NJJ@Z
// CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase*, const CCharString&, const CCharString&, const CCharString&, long, bool, long, long) -- base on the "into" animation, then stage 0, the loop count, the movement flag and copies of the loop / out-of animation names
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842740, length 148 bytes (+ int3 padding). Vtable 0x01273B2C.
// Callees: the creature's animation lookup by name @ 0x006924B0 (`__fastcall`), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float,
// float, CAnimationEntry*, const CSoundPair&, long, long) @ 0x00693B30, CCharString::CCharString(const CCharString&) @ 0x0099EC30 (twice).
// Shape: `ret 20h`; the zeroed sound pair shares ebx with the later zero stores; Stage / NumberOfTimesToLoop / FrameToFinish /
// UseAnimationMovement and the two string members are initialiser-list entries (AmountOfTimeToLoop is left alone); the CCharString
// copy constructor stays out of line.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_PLAYINTOLOOPOUTOFANIMATION_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_PlayIntoLoopOutOfAnimation.h"
CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& owner, const CCharString& intoAnimName,
        const CCharString& loopAnimName, const CCharString& outOfAnimName, long numberOfTimesToLoop, bool useAnimationMovement, long c, long d)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, intoAnimName), CSoundPair(), c, d)
    , Stage(STAGE_INTO)
    , NumberOfTimesToLoop(numberOfTimesToLoop)
    , FrameToFinish(0)
    , UseAnimationMovement(useAnimationMovement)
    , LoopAnimName(loopAnimName)
    , OutOfAnimName(outOfAnimName)
{
}
