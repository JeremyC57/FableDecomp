// CCreatureAction_PickUpTankard::CCreatureAction_PickUpTankard(CThingCreatureBase&, CThing&) -- base CCreatureAction_PickUpThingAtTable(owner, thing, "DRINK_AT_TABLE_INTO", 39), own vtable (0x01292D6C)
// Leaf: ??0CCreatureAction_PickUpTankard@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Naming (NF541, 2026-11-30): FableWin.pdb (one PDB set: used as proven, owner 2026-11-30; not in Ego_r), the spelling engine/CCreatureAction_Tankard.h declares (NF533-1); owner and thing
//   are references (were pointers, forwarded only; R489-3). Was ??0CCreatureAction_PickUpTankard@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00947B70, length 64 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(CThingCreatureBase&, CThing&, const CCharString&, NCreatureMode::EMode) @ 0x008440C0, CCharString::~CCharString @ 0x0099EAE0.
// Shape: `ret 8`; the animation name comes from an inline helper returning it by value, so it is built in the one-word frame before any argument is pushed and its address re-derived for the call (a bare temporary argument pushes the trailing constant first and reuses the constructor's eax). Class name from rtti-vtables.tsv (the chunk label is propagated).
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_DRINK_FIXTURE_PASS27
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_Tankard.h"

static inline CCharString AnimationName() { return CCharString("DRINK_AT_TABLE_INTO", -1); }

CCreatureAction_PickUpTankard::CCreatureAction_PickUpTankard(CThingCreatureBase& owner, CThing& thing)
    : CCreatureAction_PickUpThingAtTable(owner, thing, AnimationName(), NCreatureMode::MODE_DRINKING_FROM_TANKARD)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_PickUpTankard& action) { action.CCreatureAction_PickUpTankard::~CCreatureAction_PickUpTankard(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
