// CAIStateGroup_SummonerCharge::Update() -- with a live target: mark its stealth as in danger, start the charge-into action, schedule the next charge frame from the def's delay, then idle while the charge action runs until the target is in reach (or the action ends), then stop any running action and play the charge-strike (live target) or charge-out-of action; always terminates
// Leaf: ?Update@CAIStateGroup_SummonerCharge@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096FF10, 628 bytes, virtual, plain `ret`, esp frame 0x124.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, IS_THING_ALIVE @ 0x004CC340 (__fastcall), CVectorMap::LowerBound
//          @ 0x0040F020 (inlined GetInterface 0x36 = CTCStealth), CTCStealth::SetAsInDanger @ 0x00747B80, CCombatActionBase
//          ctor @ 0x00857F30 / dtor @ 0x0062E900 (CCreatureAction_SummonerCharge, vtable 0x012971EC), CThingCreatureBase::
//          SetCurrentAction @ 0x006644F0 / IsPerformingAnyAction @ 0x006622A0 / FinishCurrentAction @ 0x00662650,
//          CAIStateGroupBase::GetWorld @ 0x008FCFC0 / Terminate @ 0x008FCF40 / AIAction_DoNothing @ 0x0097E200 /
//          AIAction_CombatPerformActionAndWait @ 0x0097DA40, CWorld::GetFrame @ 0x0049D870, CCreatureActionBase::GetActionID
//          @ 0x00692620, CThing::GetPos @ 0x004C73D0, CCreatureAction_SummonerChargeSuccess ctors @ 0x00970420 /
//          0x00970370, CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Identity (callees): FableWin.pdb's debug body calls both constructors of the file-local CCreatureAction_SummonerChargeSuccess (0x00970420, 0x00970370; retail table
//   0x0129733C) and expands that of CCreatureAction_SummonerCharge (table 0x012971EC); the row had them as ..._SummonerChargeOutOf and ..._SummonerChargeInto.
// Model: shared headers only (the row had local copies of the state group, the creature, the actions, the brain and the world). PTarget and PDef are opaque
//   bytes in engine/CAIStateGroup_SummonerCharge.h, hence the two casts.
// Shape: the creature is read as `PBrain->GetCreature()` (one inline call) at the loop head and in the reached block (parse-time field
//        chains take distinct scratch registers: PBrain ecx, creature eax, PBody edx), but through the group's inline GetCreature()
//        accessor at the SetCurrentAction call (the inline-expanded chain leaves eax for the action temp's lea).
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERCHARGE_VIRTUAL_MODEL
#define FABLE_RETAIL_SUMMONERCHARGE_ACTIONS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETCURRENTACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CSoundPair.h"
#include "engine/C2DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CAIStateGroup_SummonerCharge.h"
#include "engine/campfire_types.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCStealth.h"
#include "engine/CSummonerDef.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
namespace {
FABLE_FORCEINLINE CCreatureAction_SummonerCharge::CCreatureAction_SummonerCharge(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}
}   // namespace
inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (p.Get() != 0) {
        if (!p.Get()->IsDead())
            return true;
    }
    return false;
}
void CAIStateGroup_SummonerCharge::Update()
{
    CIntelligentPointer<CThing>& target_thing = (CIntelligentPointer<CThing>&)PTarget;
    if (!IsTargetAlive(target_thing)) {
        Terminate();
        return;
    }
    CTCStealth* stealth;
    if (target_thing->GetTC(TCI_STEALTH, &stealth))
        stealth->SetAsInDanger(GetCreature(), NStealth::DANGER_STATUS_COMBAT);
    if (!GetCreature().SetCurrentAction(CCreatureAction_SummonerCharge(GetCreature(), *target_thing))) {
        Terminate();
        return;
    }
    CWorld* world = &GetWorld();
    long frames_per_second = CMainGameComponent::GetConstantFPS();
    const CSummonerDef* def = (const CSummonerDef*)PDef_Object;
    NextFrameToCharge = (long)((float)world->GetFrame() + (float)frames_per_second * def->ChargeSecondsToWaitBeforeReuse);
    bool reached = false;
    bool done = false;
    long action_id = PBrain->GetCreature().PeekPCurrentAction()->GetActionID();
    do {
        float reach = PBrain->GetCreature().GetPhysicsTC()->Radius + ((const CSummonerDef*)PDef_Object)->ChargeRangeAttackInterrupt;
        const CCreatureActionBase* action = PBrain->GetCreature().PeekPCurrentAction();
        if (IsTargetAlive(target_thing)) {
            if (action == 0 || action->IsFinished()) {
                reached = true;
                done = true;
            } else if (action->GetActionID() != action_id) {
                done = true;
            } else {
                CThingCreatureBase& creature = GetCreature();
                CThing* target = target_thing.Get();
                const C3DVector& from = creature.GetPos();
                const C3DVector& to = target->GetPos();
                float distance_squared = C2DVector(to.X - from.X, to.Y - from.Y).GetSquaredMagnitude();
                if (distance_squared < reach * reach) {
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
        if (PBrain->GetCreature().IsPerformingAnyAction())
            PBrain->GetCreature().FinishCurrentAction();
        if (IS_THING_ALIVE(target_thing))
            AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerChargeSuccess(GetCreature(), *target_thing), true);
        else
            AIAction_CombatPerformActionAndWait(CCreatureAction_SummonerChargeSuccess(GetCreature()), true);
    }
    Terminate();
}
