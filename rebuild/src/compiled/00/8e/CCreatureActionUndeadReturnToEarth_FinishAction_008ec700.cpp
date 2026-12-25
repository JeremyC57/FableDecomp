// CCreatureAction_UndeadReturnToEarth::FinishAction() -- base FinishAction; once the action has run its full time, hand the creature a temporary CCreatureAction_UndeadIdleUnderground as its current action
// Leaf: ?FinishAction@CCreatureAction_UndeadReturnToEarth@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EC700, length 103 bytes.
// Callees: CCombatActionBase::FinishAction @ 0x00859A20 (direct base call), CBaseIntelligentPointer::GetPItem @ 0x00A01B50
// (PCreature at +8, twice), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) @ 0x006644F0, the action destructor @ 0x0062E900
// (manifest "~CTCLightningOrb" is a propagated label).
// Shape: FramesRunning (+0x1c) compared against TotalTime (+0x10) (Ego_r.pdb CCreatureActionBase names). The 0x11c-byte
// frame is the 8-byte zeroed CSoundPair (register-zeroed: its inline constructor) under the 0x114-byte temporary
// CCreatureAction_UndeadIdleUnderground whose constructor is inlined (base ctor with action code 50, then its vtable
// 0x0126908C from rtti-vtables.tsv). The temporary is built before the object expression (VC evaluates the argument
// first), so GetPItem is called twice. Retail CCombatActionBase is 0x114 bytes (the PDB build is larger).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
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
#define FABLE_RETAIL_CCREATUREACTION_UNDEADRETURNTOEARTH_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_RTTI_DECLS2
#define FABLE_RETAIL_VT_CCREATUREACTION_UNDEADIDLEUNDERGROUND
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_UndeadIdleUnderground.h"
#include "engine/CCreatureAction_UndeadReturnToEarth.h"
void CCreatureAction_UndeadReturnToEarth::FinishAction()
{
    CCombatActionBase::FinishAction();
    if (FramesRunning >= TotalTime)
        PCreature->SetCurrentAction(CCreatureAction_UndeadIdleUnderground(*PCreature.Get()));
}
