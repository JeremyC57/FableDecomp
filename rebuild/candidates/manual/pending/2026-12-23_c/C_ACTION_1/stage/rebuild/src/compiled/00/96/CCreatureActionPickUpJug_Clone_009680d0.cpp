// CCreatureAction_PickUpJug::Clone() -- new CCreatureAction_PickUpJug(*this): the implicit copy constructor inlined over the out-of-line CCreatureAction_PickUpThingAtTable copy constructor, then this class's vtable (0x012963A4)
// Leaf: ?Clone@CCreatureAction_PickUpJug@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009680D0, length 47 bytes.
// Callees: operator new @ 0x00BFEA1A (0xb4 bytes, null-checked), CCreatureAction_PickUpThingAtTable::CCreatureAction_PickUpThingAtTable(const CCreatureAction_PickUpThingAtTable&) @ 0x0084C9A0.
// Shape: PickUpJug adds no data to PickUpThingAtTable (sizeof 0xb4), so its copy constructor is the base copy plus the vtable replacement.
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
#include "engine/CCreatureAction_PickUpJug.h"
CCreatureActionBase* CCreatureAction_PickUpJug::Clone() const
{
    return new CCreatureAction_PickUpJug(*this);
}

namespace {
void ReferenceDestructor(CCreatureAction_PickUpJug& action) { action.CCreatureAction_PickUpJug::~CCreatureAction_PickUpJug(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
