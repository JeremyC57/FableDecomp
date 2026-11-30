// Leaf: ?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ
// CCreatureActionBase::UpdateActionRunningTime()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00692480, oracle length 19 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi] ; call [eax+0F8h] ; fadd [esi+40h] ; fstp [esi+40h] ; pop esi ; ret
// engine/CCreatureActionBase.h (PDB): +0x40 float RunningTimeSeconds. Virtual slot 62 (+0xF8)
// returns this frame's time step (float, st0) which is accumulated into RunningTimeSeconds.
// The slot is reached through a vtable-shaped view of `this` so the call site is a plain
// `call [eax+0F8h]`; the real slot name is not in the PDB export.
// Switch route (NF514, R513-3 step 0): the self was ?UpdateActionRunningTime@CCreatureActionBase_Methods@@QAEXXZ on a made-up
//   derived view; it is now the PDB member (Ego_r.pdb + FableWin.pdb ?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ, public
//   virtual; RTTI slot 53 of 102 CCreatureActionBase vftables, one slot index) on engine/CCreatureActionBase.h's retail branch with
//   FULL_MEMBERS for RunningTimeSeconds (+0x40; the preamble of the landed sibling 0x00692670). Slot 62 is the header's own
//   GetFrameUpdateTime (RHP16-1: the landed self 0x00692BC0), replacing the made-up CCreatureActionBaseVirtuals view. The one direct
//   caller, CCombatActionBase::UpdateActionRunningTime 0x008579D0, moves with it (its base call bound the non-virtual QAE spelling).
//   Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"

void CCreatureActionBase::UpdateActionRunningTime()
{
    RunningTimeSeconds += GetFrameUpdateTime();
}
