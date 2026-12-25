// CCreatureAction_RemoveFoodFromTable::CCreatureAction_RemoveFoodFromTable(CThingCreatureBase&, CThing&) -- base CCreatureAction_PickUpThingAtTable(owner, thing, "TAKE_FOOD_FROM_TABLE", 0), own vtable (0x0129007C)
// Leaf: ??0CCreatureAction_RemoveFoodFromTable@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00922EE0, length 64 bytes.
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
#include "engine/CCreatureAction_RemoveFoodFromTable.h"

static inline CCharString AnimationName() { return CCharString("TAKE_FOOD_FROM_TABLE", -1); }

CCreatureAction_RemoveFoodFromTable::CCreatureAction_RemoveFoodFromTable(CThingCreatureBase& owner, CThing& thing)
    : CCreatureAction_PickUpThingAtTable(owner, thing, AnimationName(), NCreatureMode::MODE_NULL)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_RemoveFoodFromTable& action) { action.CCreatureAction_RemoveFoodFromTable::~CCreatureAction_RemoveFoodFromTable(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
