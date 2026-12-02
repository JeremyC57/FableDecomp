// Leaf: ?FrameUpdate@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@UAEXXZ
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_STLP_BIDIRECTIONAL_PARTITION_BODY
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
// 008de7a0 NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::FrameUpdate
// Flags: none
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_COMBATRING_ASSIGN_PASS27
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_HERO_APPEARANCE_UPDATE_PASS30
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CTCTrapBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_IceTrollIcicleAssaultLoop.h"
#include "engine/CCreatureAction_IceTrollIcicleAssaultOutOf.h"
#include "engine/CreatureModes_IciclePoints.h"
#include "engine/NExplosiveTrailHelpers.h"
#include "engine/GFRandom.h"
#include "engine/GFLimit.h"
#include "stlport/fable_algorithm.h"
#include "stlport/position_algorithms.h"

#include "engine/CTCPhysicsBase.h"

namespace NCreatureMode {
void CModeIceTrollGroundSmashIcicleAssault::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (!IsTimeToQuit()) {
        if (GetParentThing().GetTypeFlags() & 8) {
            CThingCreatureBase& creature = *GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
            creature.SetCurrentAction(CCreatureAction_IceTrollIcicleAssaultLoop(creature));
        }
    }
    long lead_in_frames = (long)(CMainGameComponent::GetConstantFPS() * PDef->SecondsLeadIntoIcicles);
    if (Timer < lead_in_frames) {
        ++Timer;
        return;
    }
    if (Timer > CMainGameComponent::GetConstantFPS() * PDef->SecondsForIcicleAssault) {
        if (Icicles.empty()) {
            if (GetParentThing().GetTypeFlags() & 8) {
                CThingCreatureBase& creature = *GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
                creature.SetCurrentAction(CCreatureAction_IceTrollIcicleAssaultOutOf(creature));
            }
            return;
        }
    } else if (!ViablePoints.empty()) {
        long mod_timer = Timer - lead_in_frames;
        GFLimitLower(mod_timer, 0);
        long create_period = (long)(CMainGameComponent::GetConstantFPS() * PDef->SecondsBetweenIcicles);
        if (mod_timer % create_period == 0) {
            float seconds_warning = PDef->SecondsBetweenWarningFXAndTrigger;
            std::vector<C3DVector>::iterator it_end = std::partition(ViablePoints.begin(), ViablePoints.end(),
                CIsUsableIciclePoint(Icicles, PDef->DistanceExclusionAroundIcicles));
            if (it_end != ViablePoints.begin()) {
                C3DVector create_pos;
                if (!IS_THING_ALIVE(PTarget)) {
                    long max_index = std::distance(ViablePoints.begin(), it_end);
                    create_pos = ViablePoints[GFRandom(max_index, GetWorld().GetWorldSeed())];
                } else {
                    float prediction_seconds = seconds_warning;
                    long predict_frames = (long)(CMainGameComponent::GetConstantFPS() * prediction_seconds);
                    C3DVector best_pos;
                    if (std::for_each(ViablePoints.begin(), it_end,
                            CGetBestIciclePointForTarget(*PTarget, (float)predict_frames)).GetBestPosition(best_pos))
                        create_pos = best_pos;
                }
                CThing* pfx = CTCDParticleEmitter::Create(PDef->IcicleAssaultWarningFXIndex, create_pos, false);
                if (IS_THING_ALIVE(pfx)) {
                    CIcicleData dat;
                    dat.PEffect = pfx;
                    dat.EffectTimer = (long)(CMainGameComponent::GetConstantFPS() * seconds_warning);
                    dat.Position = create_pos;
                    Icicles.push_back(dat);
                }
            }
        }
    }
    for (std::vector<CIcicleData>::iterator it = Icicles.begin(); it != Icicles.end();) {
        CIcicleData& dat = *it;
        long effect_timer = dat.EffectTimer--;
        if (effect_timer > 0) {
            ++it;
        } else if (effect_timer == 0) {
            CThing* ptrap = CThingObject::Create(PDef->IcicleAssaultTrapIndex, dat.Position, GetParentThing().GetPlayerNumber(), 0, 0, "");
            if (IS_THING_ALIVE(ptrap)) {
                NExplosiveTrailHelpers::RandomiseThingOrientationAroundDirection(*ptrap, C3DVector(1.0f, 0.0f, 0.0f));
                CTCTrapBase* ptc_trap;
                if (ptrap->GetTC(&ptc_trap)) {
                    ptc_trap->SetThingAsImmune(GetParentThing());
                    ptc_trap->ManualTrigger();
                }
                dat.PTrap = ptrap;
                dat.TrapTimer = (long)(CMainGameComponent::GetConstantFPS() * PDef->SecondsForTrapToRemain);
            }
            if (IS_THING_ALIVE(dat.PEffect))
                dat.PEffect->Kill(true);
            ++it;
        } else {
            CTCTrapBase* ptc_trap;
            dat.PTrap->GetTC(&ptc_trap);
            if (dat.TrapTimer > 0) {
                if (ptc_trap->IsOpen())
                    --dat.TrapTimer;
                ++it;
            } else if (dat.TrapTimer == 0) {
                ptc_trap->SetTrapType(TRAP_TYPE_TRIGGER_AND_DIE);
                ptc_trap->ManualReset();
                it = Icicles.erase(it);
            }
        }
    }
    ++Timer;
}
}

namespace {
CGetBestIciclePointForTarget::CGetBestIciclePointForTarget(const CThing& target, float prediction_frames)
    : BestPosScore(-1.0f)
{
    const C3DVector& tpos = target.GetPos();
    C3DVector vel = tpos - target.GetPhysicsTC()->GetLastPosition();
    vel.Z = 0.0f;
    TargetPos = tpos + vel * prediction_frames;
}

bool CGetBestIciclePointForTarget::GetBestPosition(C3DVector& pos) const
{
    if (BestPosScore > 0.0f) {
        pos = BestPos;
        return true;
    }
    return false;
}

bool CIsUsableIciclePoint::operator()(const C3DVector& point) const
{
    for (std::vector<NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData>::const_iterator it = Icicles.begin();
            it != Icicles.end(); ++it) {
        C3DVector offset = it->Position - point;
        if (offset.Y * offset.Y + offset.X * offset.X < IciclesLimit * IciclesLimit)
            return false;
    }
    return true;
}

void CGetBestIciclePointForTarget::operator()(const C3DVector& point) {
    float dx=point.X-TargetPos.X, dy=point.Y-TargetPos.Y;
    float score=1.0f/(dy*dy+dx*dx+1.0f);
    if (score>BestPosScore) { BestPosScore=score; BestPos=point; }
}
}
