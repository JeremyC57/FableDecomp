// CAIStateGroup_IceTrollPoundGroundAttack::Update() -- with a live target: mark the target's stealth component in danger, rise up if knocked down, then with the target still alive play LOOK_BACKWARD when it is more than 60 degrees off the creature's XY facing (LOOK_FORWARD otherwise) and, still runnable, perform the pound attack; terminate at the end or on any failure
// Leaf: ?Update@CAIStateGroup_IceTrollPoundGroundAttack@@MAEXXZ
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009624D0, length 738 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020, CTCStealth::SetAsInDanger
// @ 0x00747B80, CTCCreatureModeManager::HasMode @ 0x0073A8A0, CCreatureAction_RiseUp ctor @ 0x008BD880, ~CCombatActionBase
// @ 0x0062E900, AIAction_CombatPerformActionAndWait @ 0x0097DA40, CThing::GetPos @ 0x004C73D0, C3DVector::Normalise
// @ 0x00A14440, the physics body's GetFacing (virtual slot 70 on CThing+0x60), CCharString ctor @ 0x0099EBF0 / dtor
// @ 0x0099EAE0, CCreatureAction_PlayCombatAnimation ctor @ 0x008B7FF0, AIAction_PerformActionAndWait @ 0x0097DB70,
// IsStillRunnable @ 0x00961C50, action ctor @ 0x0094E5F0 (manifest CCreatureAction_TrollGroundPound), Terminate @ 0x008FCF40.
// Shape: the target position is a frame copy (user copy ctor; its dead Z copy drops out); the direction takes the full
// 3D difference and then zeroes Z, which fixes the x87 operand order of the Z product in the dot; the facing is the
// physics body's GetFacing with Z cleared; both are normalised only above the 1e-4 epsilon squared.
// Layout: Ego_r.pdb CAIStateGroup_IceTrollPoundGroundAttack PTarget +0x14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_ISSTILLRUNNABLE_DECL
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYCOMBATANIMATION
#define FABLE_RETAIL_CCREATUREACTION_TROLLGROUNDPOUND_CTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CTCSTEALTH
#include <math.h>
#pragma intrinsic(cos)
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCStealth.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAIStateGroup_IceTrollPoundGroundAttack.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_RiseUp.h"
#include "engine/CCreatureAction_PlayCombatAnimation.h"
#include "engine/CCreatureAction_TrollGroundPound.h"
#include "engine/ThingAlive.h"

extern const float DELTA_NOTIONAL_ZERO;     // 0x0129BA3C (1e-4f)
void CAIStateGroup_IceTrollPoundGroundAttack::Update()
{
    if (IS_THING_ALIVE(PTarget)) {
        CTCStealth* stealth;
        if (PTarget->GetTC(TCI_STEALTH, &stealth))
            stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_COMBAT);
        CTCCreatureModeManager* modes;
        if (GetCreature().GetTC(TCI_ENTITY_MODE_MANAGER, &modes) && modes->IsModeActive(NCreatureMode::MODE_UNDERGROUND)) {
            long result = AIAction_CombatPerformActionAndWait(CCreatureAction_RiseUp(GetCreature()), true);
            if (result == 1) {
                Terminate();
                return;
            }
        }
        if (IS_THING_ALIVE(PTarget)) {
            C3DVector targetPos = PTarget->GetPos();
            const C3DVector& myPos = GetCreature().GetPos();
            C3DVector toTarget(targetPos.X - myPos.X, targetPos.Y - myPos.Y, targetPos.Z - myPos.Z);
            toTarget.Z = 0.0f;
            if (toTarget.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
                toTarget.AccurateNormalise();
            C3DVector facing = GetCreature().GetPhysicsTC()->GetFacingVector();
            facing.Z = 0.0f;
            if (facing.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
                facing.AccurateNormalise();
            if (facing.Dot(toTarget) < cos(1.0471976115464443)) {
                long result = AIAction_PerformActionAndWait(
                    CCreatureAction_PlayCombatAnimation(GetCreature(), "LOOK_BACKWARD", true), false);
                if (result == 1) {
                    Terminate();
                    return;
                }
            } else {
                long result = AIAction_PerformActionAndWait(
                    CCreatureAction_PlayCombatAnimation(GetCreature(), "LOOK_FORWARD", true), false);
                if (result == 1) {
                    Terminate();
                    return;
                }
            }
            if (IsStillRunnable()) {
                CThing* target = PTarget.Get();
                long result = AIAction_CombatPerformActionAndWait(CCreatureAction_TrollGroundPound(GetCreature(), *(CThingCreatureBase*)target), true);
                if (result == 1) {
                    Terminate();
                    return;
                }
            }
        }
    }
    Terminate();
}
