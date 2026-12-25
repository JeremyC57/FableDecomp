// CCreatureAction_BanditKingStuck::FinishAction() -- base FinishAction; with a live target either loop the stuck action again (TimesToLoop - 1, once the run has lasted its full time) or start the unstuck action against the target, else the target-less unstuck action; then kill the live stuck effect and obstruction and clear both pointers
// Leaf: ?FinishAction@CCreatureAction_BanditKingStuck@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C8F70, 569 bytes (576 with padding), virtual FinishAction (slot 4).
// Callees: CCombatActionBase::FinishAction 0x00859A20, CBaseIntelligentPointer::GetPItem 0x00A01B50 / ctor 0x00A01B10 /
//   SetPItem 0x00A01B90 / dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C),
//   CCreatureAction_BanditKingStuck(owner, target, count, obstruction, stuckEffect) 0x008C94D0,
//   CCreatureAction_BanditKingUnstuck(owner, target) 0x008C95B0 (manifest "CCreatureAction_LeapLong" is propagated), the
//   inlined CCreatureAction_BanditKingUnstuck(owner) over CCombatActionBase(owner, code, sound) 0x00858030 (vtable
//   0x01281D9C, NoTarget +0x115 = true), CThingCreatureBase::SetCurrentAction 0x006644F0, ~CCombatActionBase 0x0062E900
//   (manifest "~CTCLightningOrb" is propagated), CThing::Kill 0x004C9B80.
// Layout (retail, local model): CCreatureActionBase is 0xa8 bytes (PDB 0xb4) and CCombatActionBase 0x114 (PDB 0x12c):
//   PCreature +0x08, TotalTime +0x10, FramesRunning +0x1c, PTarget +0xa8 (PDB +0xb4); TimesToLoop +0x114, PStuckEffect
//   +0x118, PObstruction +0x120 (PDB +0x12c/+0x130/+0x138, engine/CCreatureAction_BanditKingStuck.h).
// Shape: the loop test is written inverted (`TimesToLoop <= 0 || FramesRunning < TotalTime` -> the unstuck-against-target
//   arm first) so the early `return` after a successful restart keeps its own inline epilogue (the positive form sends it
//   to the shared epilogue with a `jmp` to the clean-up); the restart's obstruction / target / creature arguments are
//   named locals read in that order, and the SetCurrentAction object comes from an inline GetCreature() accessor, which
//   VC7.1 evaluates before the remaining argument (PStuckEffect); the target-less unstuck action is the inlined
//   one-argument constructor; each pointer clear is the landed "assign through a stack CIntelligentPointer" shape.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_POINTER_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_CREATURE_CTOR_INLINE
#define FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGUNSTUCK
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BanditKingStuck.h"
#include "engine/CCreatureAction_BanditKingUnstuck.h"
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!p->IsDead())
            return true;
    }
    return false;
}

void CCreatureAction_BanditKingStuck::FinishAction()
{
    CCombatActionBase::FinishAction();
    if (IS_THING_ALIVE(PTarget)) {
        if (TimesToLoop <= 0 || FramesRunning < TotalTime) {
            CThingCreatureBase* creature = PCreature.Get();
            PCreature->SetCurrentAction(CCreatureAction_BanditKingUnstuck(*creature, *PTarget.Get()));
        } else {
            CThing* obstruction = PObstruction.Get();
            CThing* target = PTarget.Get();
            CThingCreatureBase* creature = PCreature.Get();
            if (PCreature->SetCurrentAction(CCreatureAction_BanditKingStuck(*creature, *target, TimesToLoop - 1, obstruction, PStuckEffect.Get())))
                return;
        }
    } else {
        PCreature->SetCurrentAction(CCreatureAction_BanditKingUnstuck(*PCreature.Get()));
    }
    if (IS_THING_ALIVE(PStuckEffect))
        PStuckEffect->Kill(true);
    if (IS_THING_ALIVE(PObstruction))
        PObstruction->Kill(true);
    PStuckEffect = 0;
    PObstruction = 0;
}
