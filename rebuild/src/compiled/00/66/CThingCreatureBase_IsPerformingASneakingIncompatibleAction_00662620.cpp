// public: bool __thiscall CThingCreatureBase::IsPerformingASneakingIncompatibleAction(void) const
// Leaf: ?IsPerformingASneakingIncompatibleAction@CThingCreatureBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00662620, length 38 bytes (+ int3 padding).
// Callees: the current action's virtual slot 55 (+0xdc), CCreatureActionBase::PreventSneaking() const.
// Classes: engine/CThingCreatureBase.h (PCurrentAction +0x100) and engine/CCreatureActionBase.h (Finished +0x61), as the sibling IsPerformingAnyAction 0x006622A0.
// Shape: three tests in one && chain with one false tail; `return` of the chain as bool gives `mov eax,1` / `xor eax,eax`.
// Name: as in the PDB name sets (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_SNEAKINGINCOMPATIBLE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"

bool CThingCreatureBase::IsPerformingASneakingIncompatibleAction() const
{
    const CCreatureActionBase* action = PeekPCurrentAction();
    return action && !action->IsFinished() && action->PreventSneaking();
}
