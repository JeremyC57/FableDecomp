// CCreatureAction_UnsheatheItemFromInventory::CCreatureAction_UnsheatheItemFromInventory(const CCreatureAction_UnsheatheItemFromInventory&) -- copy constructor: base copy, own vtable, PUnsheatheItem intelligent pointer re-pointed through GetPItem/SetPItem, PFollowUpAction counted pointer copied with an add-ref
// Leaf: ??0CCreatureAction_UnsheatheItemFromInventory@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A0E80, length 97 bytes.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0, CBaseIntelligentPointer::
// CBaseIntelligentPointer() @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem
// @ 0x00A01B90. Vtables: CCreatureAction_UnsheatheItemFromInventory 0x0125CCBC, CIntelligentPointer<CThing> 0x01238C6C.
// Shape: the landed UseLamp copy constructor (0x0084C070) plus the inline CCountedPointer<CCreatureActionBase> copy
// constructor (object word, then the count word loaded, tested and stored, `inc dword ptr [edi]`).
// Layout (Ego_r.pdb, retail offsets 0xc lower): PUnsheatheItem +0xa8, PFollowUpAction +0xb0/+0xb4.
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
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHE_COPYCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"
CCreatureAction_UnsheatheItemFromInventory::CCreatureAction_UnsheatheItemFromInventory(const CCreatureAction_UnsheatheItemFromInventory& other)
    : CCreatureActionBase(other)
    , PUnsheatheItem(other.PUnsheatheItem)
    , PFollowUpAction(other.PFollowUpAction)
{
}
