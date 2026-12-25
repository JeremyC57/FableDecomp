// CCreatureAction_StartEatingAtTable::Clone() const -- `return new CCreatureAction_StartEatingAtTable(*this);`: the implicit copy constructor inlined as the base copy constructor plus the vptr store
// Leaf: ?Clone@CCreatureAction_StartEatingAtTable@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096D4D0, 47 bytes: operator new(0xB4) 0x00BFEA1A, null test, the base copy constructor
//   CCreatureAction_PickUpThingAtTable(const CCreatureAction_PickUpThingAtTable&) @ 0x0084C9A0 on `*this`, then this class's vftable store
//   (0x01296C9C, retail RTTI); 0 when the allocation fails. A public const virtual __thiscall returning CCreatureActionBase*.
// Identity (naming kit n02, 2026-12-15): self ?Clone@CCreatureAction_StartEatingAtTable@@UBEPAVCCreatureActionBase@@XZ (Ego_r.pdb). Callee: retail 0x0084C9A0
//   stores vftable 0x012753E4 first, which retail RTTI gives to CCreatureAction_PickUpThingAtTable (CCreatureAction_PickUpJug is 0x012963A4),
//   and the landed row at 0x0084C9A0 defines ??0CCreatureAction_PickUpThingAtTable@@QAE@ABV0@@Z (FableWin.pdb).
// Port (naming kit n02): was a generated stand-in (a local base named CCreatureAction_PickUpJug, a fake v00 slot and a non-virtual
//   ?Clone@CCreatureAction_StartEatingAtTable@@QAEPAVCCreatureAction_PickUpJug@@XZ); now the model of the landed sibling 0x0084C970
//   CCreatureAction_PickUpThingAtTable::Clone: the real base over its RTTI direct base CCreatureActionBase (engine/CCreatureActionBase.h).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_PICKUPTHINGATTABLE_COPY_CTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_StartEatingAtTable.h"
CCreatureActionBase* CCreatureAction_StartEatingAtTable::Clone() const
{
    return new CCreatureAction_StartEatingAtTable(*this);
}

namespace {
void ReferenceDestructor(CCreatureAction_StartEatingAtTable& action) { action.CCreatureAction_StartEatingAtTable::~CCreatureAction_StartEatingAtTable(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
