// CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition(const C3DVector& hidden_cover_pos, const CIntelligentPointer<const CThing>& p_cover_thing)
//   -- bisect the arc around the target from the hidden cover position for the edge of the cover's physics mesh (each probe a
//   GetPointIntersectionFromTo from the target's focal point, one AIAction_DoNothing per step), then move there with TimingCritical set:
//   jump out (CCreatureAction_JumpOutFromCover) when the creature has jump-out anims and the 2D distance lies in the jump-out window,
//   else strafe there firing projectiles; false when the target or the cover dies or no clear spot is found
// Leaf: ?MoveFromCoverToFiringPosition@CAIStateGroup_CreatureTakeCover@@AAE_NABVC3DVector@@ABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
// Flags:
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097A1B0, 1143 bytes (+ int3 padding), thiscall `ret 8`, 0x20C-byte frame.
// Name: Ego_r.pdb / FableWin.pdb ?MoveFromCoverToFiringPosition@CAIStateGroup_CreatureTakeCover@@AAE_NABVC3DVector@@ABV?$CIntelligentPointer@$$CBVCThing@@@@@Z
//   (private; engine/CAIStateGroup_CreatureTakeCover.h).
// Callees: CTCGraphicAppearance::GetFocalPos 0x004C1060, CThing::GetPos 0x004C73D0, CTCPhysicsBase::GetPhysicsMeshObject 0x006B0850,
//   CPhysicsMeshObject::GetPointIntersectionFromTo 0x00A12450 and ~CPhysicsMeshObject 0x00A127D0, CAIStateGroupBase::AIAction_DoNothing
//   0x0097E200 / AIAction_PerformActionAndWait 0x0097DB70 / AIAction_ProjectileAttackAndStrafeToPos 0x0097F3A0, the
//   CCreatureAction_JumpOutFromCover ctor 0x0097B3F0 (the header's inline body, pick-any; its owner row emits the same COMDAT, unit
//   COVER) and ~CCombatActionBase 0x0062E900, CBaseIntelligentPointer 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90.
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_FIREBALL_MAGNITUDE_HELPER_PASS30
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_ADVANCE
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TYPED_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TAKECOVER
#define FABLE_RETAIL_CAISTATEGROUP_CREATURETAKECOVER_ISRUNNABLELEAF
#define FABLE_RETAIL_CAISTATEGROUP_CREATURETAKECOVER_UPDATE
#define FABLE_RETAIL_MOVE_FROM_COVER_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PROJECTILESTRAFE
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/NCreatureMode.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"
#include "engine/CAIStateGroup_CreatureTakeCover.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JumpOutFromCover.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"

// The jump-out window (descriptive names, one source: see DESCRIPTIVE.tsv). Retail keeps the two TU constants in .rdata with MAX first:
// MAX_JUMP_OUT_DISTANCE 1.2f at 0x01298860 (fcomp at 0x0097A4F0), MIN_JUMP_OUT_DISTANCE 0.8f at 0x01298864 (fcom at 0x0097A4E3). VC7.1
// lays file-scope constants out in declaration order, so MAX is declared first.
const float MAX_JUMP_OUT_DISTANCE = 1.2f;
const float MIN_JUMP_OUT_DISTANCE = 0.8f;

bool CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition(
    const C3DVector& hidden_cover_pos, const CIntelligentPointer<const CThing>& p_cover_thing)
{
    if (!IS_THING_ALIVE(PTargetThing))
        return false;

    C3DVector targ_pos = PTargetThing->GetTCGraphicAppearance()->GetFocalPos(1.0f);
    C3DVector line_from_target_to_first_pos = hidden_cover_pos - targ_pos;
    line_from_target_to_first_pos.Z = 0.0f;
    float rad = line_from_target_to_first_pos.GetAccurateMagnitude();
    line_from_target_to_first_pos /= rad;
    C3DVector perp = line_from_target_to_first_pos.CrossWithUp();
    C3DVector pref_dir = GetCreature().GetPos() - hidden_cover_pos;
    if (pref_dir.Dot(perp) < 0)
        perp *= -1.0f;

    float theta_1 = 0;
    float theta_2 = 0.25f;
    C3DVector shoot_from_pos = hidden_cover_pos;
    bool found_edge = false;
    bool found_clear_spot = false;
    C3DVector last_clear_shoot_pos = hidden_cover_pos;
    do {
        if (!found_edge) {
            C3DVector shootPos;
            float test_theta = (theta_1 + theta_2) * 0.5f;
            C3DVector test_pos = C3DVector(targ_pos.X,targ_pos.Y,0) +
                (line_from_target_to_first_pos * (float)GFCos(test_theta) + perp * (float)GFSin(test_theta)) * rad;
            if (!IS_THING_ALIVE(p_cover_thing))
                return false;
            CMeshIntersectionData dat;
            if (p_cover_thing->GetPhysicsTC()->GetPhysicsMeshObject().GetPointIntersectionFromTo(targ_pos,test_pos,dat)) {
                theta_1 = test_theta;
            } else {
                shoot_from_pos = test_pos;
                last_clear_shoot_pos = test_pos;
                theta_2 = test_theta;
                found_clear_spot = true;
            }
            if (theta_2 - theta_1 < 0.025f) {
                if (found_clear_spot) {
                    found_edge = true;
                    shoot_from_pos = last_clear_shoot_pos;
                } else {
                    return false;
                }
            }
        }
        AIAction_DoNothing();
    } while (!found_edge);
    TimingCritical = true;
    EAIActionReturn ret;
    bool nav;
    do {
        float dis_to_dest = (shoot_from_pos - GetCreature().GetPos()).GetMagnitude2D();
        if (HasJumpOutAnims && dis_to_dest > MIN_JUMP_OUT_DISTANCE && dis_to_dest < MAX_JUMP_OUT_DISTANCE) {
            C3DVector jump_direction = shoot_from_pos - GetCreature().GetPos();
            ret = AIAction_PerformActionAndWait(CCreatureAction_JumpOutFromCover(GetCreature(),*PTargetThing,jump_direction),false);
        } else {
            ret = AIAction_ProjectileAttackAndStrafeToPos(ACTION_REPEAT_CALLBACK, shoot_from_pos, PTargetThing, nav, AI_MOVEMENT_RUNNING, true);
        }
        if (!IS_THING_ALIVE(PTargetThing) || !IS_THING_ALIVE(p_cover_thing)) {
            TimingCritical = false;
            return false;
        }
    } while (ret == AI_ACTION_IN_PROGRESS);
    TimingCritical = false;
    if (ret == AI_ACTION_FINISHED)
        return true;
    return false;
}
