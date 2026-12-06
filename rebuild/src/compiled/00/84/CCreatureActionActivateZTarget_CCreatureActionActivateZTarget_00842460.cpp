// CCreatureAction_ActivateZTarget::CCreatureAction_ActivateZTarget(CThingCreatureBase&) -- base CCreatureActionBase(creature, zeroed CSoundPair, 100, 250), then the own vftable 0x012738EC
// Leaf: ??0CCreatureAction_ActivateZTarget@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00842460, 64 bytes (incl. int3 padding), thiscall, `ret 4`, returns this.
// Identity: Ego_r.pdb + FableWin.pdb ??0CCreatureAction_ActivateZTarget@@QAE@AAVCThingCreatureBase@@@Z (public, creature by reference); it stores
//   vftable 0x012738EC (RTTI .?AVCCreatureAction_ActivateZTarget@@). Was ??0CCreatureAction_ActivateZTarget@@QAE@PAVCThingCreatureBase@@@Z (pointer
//   form, local model; respelt, agent DEF7 runs/actz, NAME_FIXES_QUEUE PRIORITY def9).
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, const CSoundPair&, long, long) @ 0x00693C70 (FableWin.pdb, SOUNDCTOR opt-in).
// Shape: the sound pair is built zeroed on the stack by its inline constructor (register-zeroed stores before the base call); the class adds no
//   data of its own, so only the vftable store follows. Model: the shared engine/CCreatureAction_ActivateZTarget.h virtual model (Clone TU, NF327)
//   with the add-only ctor opt-in FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_CTOR (precedent form: landed 0x008546C0 CCreatureAction_SpiritAttack).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEZTARGET_CTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ActivateZTarget.h"

CCreatureAction_ActivateZTarget::CCreatureAction_ActivateZTarget(CThingCreatureBase& creature)
    : CCreatureActionBase(creature, CSoundPair(), 100, 250)
{
}
