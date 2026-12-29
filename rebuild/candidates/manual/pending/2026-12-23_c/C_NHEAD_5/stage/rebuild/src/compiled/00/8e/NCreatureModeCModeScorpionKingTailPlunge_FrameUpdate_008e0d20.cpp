// NCreatureMode::CModeScorpionKingTailPlunge::FrameUpdate() -- base mode frame update; count the recovery timer down; at the
//   spike-decision frame lock the target position (the live target, pulled in to 6 units when closer than 6 in 2D; else 8 units
//   ahead of the creature) and reset the dust counter; at the spike frame Spike() and kill the dust trail; once recovered and the
//   animation has finished (empty queue or flag bit 1) Recover(); between the two frames slide the dust trail emitter one
//   frame-step from the tail towards the target
// Leaf: ?FrameUpdate@CModeScorpionKingTailPlunge@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E0D20, 953 bytes (`ret`).
// Data: the FastInvSqrt mantissa table 0x013CE558, floats 6.0 0x0125A2A0, 3.0 0x0122DED4, 0.5 0x0122F59C, 8.0 0x0125916C, 1.0 0x0122DED8.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODESCORPIONKINGTAILPLUNGE_SPIKE
#define FABLE_RETAIL_CMODESCORPIONKINGTAILPLUNGE_RECOVER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_PAREN_SQUARES_XYZ
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_ORIGINAL_SUM_PASS23
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode { class CModeStrafe; }
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeScorpionKingTailPlunge.h"

void NCreatureMode::CModeScorpionKingTailPlunge::FrameUpdate()
{
    CModeBase::FrameUpdate();
    CTCAnimationComplex* ptc_animation = 0;
    ParentThing.GetTC(TCI_ANIMATION, &ptc_animation);
    CAnimateThing& animation = ptc_animation->GetAnimation();
    if (RecoveryCount)
        --RecoveryCount;
    if (RecoveryCount == SpikeDecisionTime) {
        if (PTarget.Get() && !PTarget.Get()->IsDead()) {
            TargetPos = PTarget.Get()->GetPos();
            C3DVector delta = TargetPos - ParentThing.GetPos();
            if (delta.GetMagnitude2D() < 6.0f) {
                delta.Normalise();
                TargetPos = ParentThing.GetPos() + delta * 6.0f;
            }
        } else {
            TargetPos = ParentThing.GetPos() + ParentThing.GetPhysicsTC()->GetFacingVector() * 8.0f;
        }
        DustEffectCounter = 0;
    } else if (RecoveryCount == SpikeTime) {
        Spike();
        if (PDustTrailEmitter.Get() && !PDustTrailEmitter.Get()->IsDead())
            PDustTrailEmitter.Get()->Kill(true);
    } else if (RecoveryCount <= 0) {
        if (animation.IsMainAnimFinished()) {
            Recover();
            return;
        }
    }
    if (RecoveryCount < SpikeDecisionTime && RecoveryCount > SpikeTime &&
        PDustTrailEmitter.Get() && !PDustTrailEmitter.Get()->IsDead()) {
        C3DVector step = (TargetPos - TailPos) / (float)(SpikeDecisionTime - SpikeTime);
        C3DVector position = PDustTrailEmitter.Get()->GetPos() + step;
        PDustTrailEmitter.Get()->GetPhysicsTC()->SetPosition(position);
    }
}
