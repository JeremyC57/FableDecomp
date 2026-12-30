// CTCAnimatingObject::FrameUpdate() -- starts the next queued animation when the current one has ended and moves the object's animation on by one frame
// Leaf: ?FrameUpdate@CTCAnimatingObject@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F8E20; class table 0x012417E4 slot 9.
// Callees: the LowerBound of the interface map 0x0040F020 (GetTC is expanded), CTCAnimationComplex::GetAnimation 0x0070B460, PlayAnimation 0x007F8DC0,
//   CTCBase::PeekWorld 0x00686A80, CThing::IsAffectedByBulletTime 0x004C9920, CBulletTimeManager::GetBulletTimeSlowdownMultiplier 0x004C5FA0,
//   CAnimateThing::Update 0x0070E8B0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_BULLETTIME_CONST
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_CBULLETTIMEMANAGER_SLOWDOWNMULTIPLIER
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#define FABLE_RETAIL_VT_CTCANIMATINGOBJECT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/CAnimInit.h"
namespace NCreatureMode { class CModeStrafe; }
#include "engine/CAnimateThing.h"
#include "engine/CAnimateThingUpdate.h"
#include "engine/CMainGameComponent.h"
#include "engine/CBulletTimeManager.h"
#include "engine/CWorld.h"
#include "engine/CTCAnimatingObject.h"

void CTCAnimatingObject::FrameUpdate()
{
    CTCAnimationComplex* tc_animation;
    ParentThing->GetTC(TCI_ANIMATION, &tc_animation);
    CAnimateThing& animation = tc_animation->GetAnimation();
    if (Animating && animation.IsMainAnimFinished())
        Animating = false;
    if (!Animating && !QueuedAnims.empty()) {
        PlayAnimation(QueuedAnims.front(), -1);
        QueuedAnims.pop_front();
    }
    float time = 1.0f / CMainGameComponent::GetConstantFPS();
    if (PeekWorld().GetBulletTimeManager().IsBulletTimeActive() && ParentThing->IsAffectedByBulletTime())
        time /= PeekWorld().GetBulletTimeManager().GetBulletTimeSlowdownMultiplier();
    animation.Update(CAnimateThingUpdate(time, 0.0f));
}
