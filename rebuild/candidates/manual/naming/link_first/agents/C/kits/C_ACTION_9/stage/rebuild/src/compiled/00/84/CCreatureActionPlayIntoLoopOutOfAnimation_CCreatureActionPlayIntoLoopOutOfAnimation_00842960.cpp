// Leaf: ??0CCreatureAction_PlayIntoLoopOutOfAnimation@@AAE@AAVCThingCreatureBase@@ABVCCharString@@_NJJ@Z
// CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase*, const CCharString&, bool, long, long) -- base on the named animation, stage 2 (straight to the out-of stage), the movement flag, empty loop / out-of names, no anim delay
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842960, length 137 bytes. Vtable 0x01273B2C.
// Callees: the creature's animation lookup by name @ 0x006924B0 (`__fastcall`), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float,
// float, CAnimationEntry*, const CSoundPair&, long, long) @ 0x00693B30, CCharString::CCharString() @ 0x0099E4B0 (twice).
// Shape: `ret 14h`; the zeroed sound pair is written with immediates (no spare zero register); Stage and UseAnimationMovement are
// initialiser-list entries, the two strings default-constructed members, and the base's AnimDelayTime (+0x18) is cleared in the body
// (its store follows the member constructors).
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
CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& owner, const CCharString& animName,
        bool useAnimationMovement, long c, long d)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, animName), CSoundPair(), c, d)
    , Stage(STAGE_OUT_OF)
    , UseAnimationMovement(useAnimationMovement)
{
    AnimDelayTime = 0;
}
