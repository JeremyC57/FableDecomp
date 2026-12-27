// CCreatureAction_ActivateQuest::CCreatureAction_ActivateQuest(const CCreatureAction_ActivateQuest&) -- copy constructor: base CCreatureActionBase(other), own vtable (0x012752C4), ScriptName string copy, LoadResources byte, PObjectToUse copied through GetPItem/SetPItem
// Leaf: ??0CCreatureAction_ActivateQuest@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084C900, length 97 bytes (+ int3 padding).
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0, CCharString::CCharString(const CCharString&)
// @ 0x0099EC30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: `other` rides in edi; the base copy constructor runs out of line, the vtable is stored before the string copy's call,
// the flag byte is copied through cl, then the CIntelligentPointer<CThing> member's inline copy constructor (base ctor, its
// vtable 0x01238C6C, SetPItem(other.GetPItem()) -- the landed 0x0084C070 family). `ret 4`.
// Layout: byte-packed as the PDB header (engine/CCreatureAction_ActivateQuest.h: ScriptName +0xb4, LoadResources +0xb8,
// PObjectToUse +0xb9 -- 12 bytes high, the retail CCreatureActionBase being 0xa8 bytes); the shared header has
// the retail offsets +0xa8 / +0xac / +0xad.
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
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST_CONSTRUCTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ActivateQuest.h"
CCreatureAction_ActivateQuest::CCreatureAction_ActivateQuest(const CCreatureAction_ActivateQuest& other)
    : CCreatureActionBase(other)
    , ScriptName(other.ScriptName)
    , LoadResources(other.LoadResources)
    , PObjectToUse(other.PObjectToUse)
{
}
