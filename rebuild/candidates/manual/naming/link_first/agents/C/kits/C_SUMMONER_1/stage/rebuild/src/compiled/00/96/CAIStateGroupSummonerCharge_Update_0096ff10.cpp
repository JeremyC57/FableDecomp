// CAIStateGroup_SummonerCharge::Update() -- with a live target: mark its stealth as in danger, start the charge action, schedule the next charge frame from the def's delay, then idle while the charge action runs until the target is in reach (or the action ends), then stop any running action and play the charge-success action, with the target when it lives; always terminates
// Leaf: ?Update@CAIStateGroup_SummonerCharge@@UAEXXZ
// Actions: the classes of the file's anonymous namespace (?A0x0ef6cb01 in Ego_r, FableWin and Ego_d.pdb); their functions are the unit included below.
// Link-first (strong-copy rows, 2026-12-22): IS_THING_ALIVE is the shared engine/ThingAlive.h template under its PDB name (FableWin.pdb), kept out
//   of line (_NOINLINE), where the row had a non-template declaration on a local pointer struct.
//   CThing, its component lookup and CTCPhysicsBase come from the shared headers.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096FF10, 628 bytes, virtual, plain `ret`, esp frame 0x124.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, IS_THING_ALIVE @ 0x004CC340 (__fastcall), CVectorMap::LowerBound
//          @ 0x0040F020 (inlined GetTC, key 0x36 = CTCStealth), CTCStealth::SetAsInDanger @ 0x00747B80, CCombatActionBase
//          ctor @ 0x00857F30 / dtor @ 0x0062E900 (CCreatureAction_SummonerCharge, vtable 0x012971EC), CThingCreatureBase::
//          SetCurrentAction @ 0x006644F0 / IsPerformingAnyAction @ 0x006622A0 / FinishCurrentAction @ 0x00662650,
//          CAIStateGroupBase::GetWorld @ 0x008FCFC0 / Terminate @ 0x008FCF40 / AIAction_DoNothing @ 0x0097E200 /
//          AIAction_CombatPerformActionAndWait @ 0x0097DA40, CWorld::GetFrame @ 0x0049D870, CCreatureActionBase::GetActionID
//          @ 0x00692620, CThing::GetPos @ 0x004C73D0, CCreatureAction_SummonerChargeSuccess ctors @ 0x00970420 /
//          0x00970370, CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Layout: CAIStateGroupBase PBrain +0x04; CAIStateGroup_SummonerCharge PTarget +0x14, PDef +0x1c, NextFrameToCharge +0x20;
//          CAIBrain PCreature +0x18; CThing PBody +0x60 (Radius +0x34), interface bitset +0x20, map +0x44, flags +0x91;
//          CThingCreatureBase PCurrentAction +0x100 (Finished +0x61); CSummonerDef ChargeRangeAttackInterrupt +0x44, ChargeSecondsToWaitBeforeReuse +0x48.
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKPCURRENTACTION_GET
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#include "engine/fable_ai_action_enums.h"
#include "../src/compiled/00/97/CCreatureActionSummonerLightningIdle_CCreatureActionSummonerLightningIdle_00970240.cpp"
#include "engine/CTCPhysicsBase.h"
#include "engine/C2DVector.h"
#include "engine/CTCStealth.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"

static inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CAIStateGroup_SummonerCharge::Update()
{
    if (!IsTargetAlive(PTarget)) {
        Terminate();
        return;
    }
    CTCStealth* stealth;
    if (PTarget->GetTC(&stealth))
        stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_COMBAT);
    if (!GetCreature().SetCurrentAction(CCreatureAction_SummonerCharge(GetCreature(), *PTarget))) {
        Terminate();
        return;
    }
    CWorld* world = &GetWorld();
    long fps = CMainGameComponent::GetConstantFPS();
    const CSummonerDef* def = PDef.Get();
    NextFrameToCharge = (long)((float)world->GetFrame() + (float)fps * def->ChargeSecondsToWaitBeforeReuse);
    bool reached = false;
    bool done = false;
    long actionID = GetCreature().PeekPCurrentAction()->GetActionID();
    do {
        float reach = GetCreature().GetPhysicsTC()->Radius + PDef->ChargeRangeAttackInterrupt;
        const CCreatureActionBase* action = GetCreature().PeekPCurrentAction();
        if (IsTargetAlive(PTarget)) {
            if (action == 0 || action->IsFinished()) {
                reached = true;
                done = true;
            } else if (action->GetActionID() != actionID) {
                done = true;
            } else {
                CThingAICreature& creature = GetCreature();
                const CThing* target = PTarget.Get();
                const C3DVector& from = creature.GetPos();
                const C3DVector& to = target->GetPos();
                float distanceSquared = C2DVector(to.X - from.X, to.Y - from.Y).GetSquaredMagnitude();
                if (distanceSquared < reach * reach) {
                    reached = true;
                    done = true;
                }
            }
        } else {
            done = true;
        }
        if (AIAction_DoNothing() == AI_ACTION_TERMINATE_PROCESS) {
            Terminate();
            return;
        }
    } while (!done);
    if (reached) {
        if (GetCreature().IsPerformingAnyAction())
            GetCreature().FinishCurrentAction();
        if (IS_THING_ALIVE(PTarget))
            AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerChargeSuccess(GetCreature(), *PTarget), true);
        else
            AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerChargeSuccess(GetCreature()), true);
    }
    Terminate();
}
