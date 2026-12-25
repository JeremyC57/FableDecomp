// CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase&, const CCharString&, const CCharString&, long, float, bool, long, long) -- the private straight-into-the-loop form: the base action on the loop animation (speeds -1 / 1, empty sound pair), stage 1, the loop count, the finish frame from the float argument, the movement flag, copies of the loop / out-of names, and the base's AnimDelayTime cleared
// Leaf: ??0CCreatureAction_PlayIntoLoopOutOfAnimation@@AAE@AAVCThingCreatureBase@@ABVCCharString@@1JM_NJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008428B0, 172 bytes, thiscall, `ret 20h`, returns this. Vtable 0x01273B2C.
// Identity (proven): Ego_r.pdb donor order of this class's four ctors (0x0051CC50 ..11J_NJJ, 0x0051CCF0 ..11M_NJJ,
//   0x0051CDD0 private ..1JM_NJJ, 0x0051CE90 private .._NJJ) is retail's order (0x00842740 landed, 0x008427E0, 0x008428B0,
//   0x00842960 landed); this body takes two names, a long (NumberOfTimesToLoop +0xAC) and a float (converted with _ftol2
//   into FrameToFinish +0xB4): the private 1JM_NJJ form. The first name feeds both the base animation and LoopAnimName.
// Callees: CCreatureActionBase::GetRandomAnimFromName 0x006924B0 (protected static __fastcall), CCreatureActionBase::
//   CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   CCharString::CCharString(const CCharString&) 0x0099EC30 (x2), _ftol2.
// Layout: Ego_r.pdb member names, 0xC lower in retail (CCreatureActionBase is 0xA8 bytes here); AnimDelayTime is the base
//   member at +0x18 (the landed 0x00842960 clears it the same way, in the body).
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
CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& owner,
        const CCharString& loopAnimName, const CCharString& outOfAnimName, long numberOfTimesToLoop, float frameToFinish,
        bool useAnimationMovement, long c, long d)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, loopAnimName), CSoundPair(), c, d)
    , Stage(STAGE_LOOP)
    , NumberOfTimesToLoop(numberOfTimesToLoop)
    , FrameToFinish((long)frameToFinish)
    , UseAnimationMovement(useAnimationMovement)
    , LoopAnimName(loopAnimName)
    , OutOfAnimName(outOfAnimName)
{
    AnimDelayTime = 0;
}
