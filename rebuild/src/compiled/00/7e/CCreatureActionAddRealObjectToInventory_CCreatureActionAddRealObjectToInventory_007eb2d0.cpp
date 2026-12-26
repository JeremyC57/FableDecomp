// Leaf: ??0CCreatureAction_AddRealObjectToInventory@@QAE@AAVCThingCreatureBase@@AAVCThingObject@@@Z
// CCreatureAction_AddRealObjectToInventory::CCreatureAction_AddRealObjectToInventory(CThingCreatureBase&, CThingObject&) -- base CCreatureActionBase(owner, 0.0, 0.0, the owner's random loaded animation of the empty name, zeroed CSoundPair, 0, 0), own vtable (0x01270D5C), PObject set to the thing
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EB2D0, length 132 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, the random-loaded-animation lookup @ 0x006924B0
// (`__fastcall`: ecx owner, edx name; a thunk onto CThingCreatureBase::GetRandomLoadedAnimFromName(name, true) @ 0x00662FA0),
// CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float, CAnimationEntry*, const CSoundPair&, long, long)
// @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: the (empty, 0x0122D70E) animation name is an implicit conversion temporary built first and re-addressed with `lea`;
// the base arguments go right to left (0, 0, the zeroed sound pair, the lookup, 0.0f, 0.0f as `push 0`, the owner); the
// temporary dies after the base constructor, then the vtable and the CIntelligentPointer<CThingObject> member at +0xa8
// (base ctor, its vtable 0x0125A858, SetPItem(thing) from the argument slot). `ret 8`: two arguments.
// Layout: retail CCreatureActionBase is 0xa8 bytes; the class is in its shared header.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_AddRealObjectToInventory.h"
CCreatureAction_AddRealObjectToInventory::CCreatureAction_AddRealObjectToInventory(CThingCreatureBase& owner, CThingObject& receivedObject)
    : CCreatureActionBase(owner, 0.0f, 0.0f, GetRandomAnimFromName(owner, ""), CSoundPair(), 0, 0)
    , PReceivedObject(&receivedObject)
{
}
