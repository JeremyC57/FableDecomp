// CThingCreatureBase::PerformBlockedReaction(CThingCreatureBase* blocker, bool blocked) -- tell the current action (if still running) that its blow was blocked
// Leaf: ?PerformBlockedReaction@CThingCreatureBase@@QAEXPAV1@_N@Z
// (Ego_r.pdb / FableWin.pdb, public: the engine/CThingCreatureBase.h FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT declaration. NF551 moved the
// body off the row-local CThingCreatureBase / CCreatureActionBase models onto the headers: PCurrentAction is the header's
// CCountedPointer<CCreatureActionBase> (+0x100), the action's IsFinished / OnBlowBlocked(bool) are engine/CCreatureActionBase.h's
// (FABLE_RETAIL_CCREATUREACTIONBASE vftable: slot 51, `call [eax+0CCh]`; _INTERRUPTION: Finished +0x61).)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00661EF0, 33 bytes (+ int3 padding).
// Callees: CCreatureActionBase::OnBlowBlocked, vtable slot 51 (`call [eax+0CCh]`; slot read from the
//          CCreatureActionBase vtable 0x01259D24 -> 0x006927F0).
// Shape: the action pointer is a named local: it is loaded into the dead this-register (ecx) and reused as this
//   of the virtual call (reading the member twice loads eax and copies it to ecx). Only the second argument is forwarded
//   (`ret 8`, `mov edx,[esp+8]`); the first is unused.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"

void CThingCreatureBase::PerformBlockedReaction(CThingCreatureBase* blocker, bool blocked)
{
    CCreatureActionBase* action = PCurrentAction.Get();
    if (action && !action->IsFinished())
        action->OnBlowBlocked(blocked);
}
