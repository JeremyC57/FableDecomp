// Leaf: ??0CCreatureAction_UnsheatheItemFromInventoryWithHasteAction@@QAE@PAXAAVCThingCreatureBase@@ABVCCharString@@AAVCThing@@JJPAVCCreatureActionBase@@@Z
// CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::CCreatureAction_UnsheatheItemFromInventoryWithHasteAction(CCreatureActionBase*, CThingCreatureBase*, const CCharString&, CThing*, long, long, CCreatureActionBase*) -- forwards the last six arguments to the CCreatureAction_UnsheatheItemFromInventory constructor, stores the haste action at +0xb8, own vtable (0x0125CDDC)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0069F1F0, length 62 bytes.
// Callees: CCreatureAction_UnsheatheItemFromInventory::CCreatureAction_UnsheatheItemFromInventory(CThingCreatureBase*, const CCharString&, CThing*, long, long, CCreatureActionBase*) @ 0x0069F0F0 (manifest prototype).
// Shape: the six forwarded arguments are pushed right to left straight from their slots (loads interleaved with the pushes); the
// first argument is read after the base call and stored before the vtable (an init-list member whose plain store sinks the vtable
// store below it, as 0x008CCB80). Retail CCreatureAction_UnsheatheItemFromInventory is 0xb8 bytes. `ret 1Ch`: seven arguments.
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
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEHASTE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEHASTE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEHASTE_PERFORMACTION
#define FABLE_RETAIL_VT_CCREATUREACTION_UNSHEATHEITEMFROMINVENTORYWITHHASTEACTION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventoryWithHasteAction.h"
CCreatureAction_UnsheatheItemFromInventoryWithHasteAction::CCreatureAction_UnsheatheItemFromInventoryWithHasteAction(void* haste_key, CThingCreatureBase& creature, const CCharString& animation, CThing& item, long a, long b, CCreatureActionBase* follow_up)
    : CCreatureAction_UnsheatheItemFromInventory(creature, animation, item, a, b, follow_up)
    , HasteKey(haste_key)
{
}
