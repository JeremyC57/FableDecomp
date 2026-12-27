// Leaf: ??0CCreatureAction_AlertAllNearbyToThing@@QAE@AAVCThingAICreature@@JABVCThing@@@Z
// CCreatureAction_AlertAllNearbyToThing::CCreatureAction_AlertAllNearbyToThing(CThingCreatureBase*, long, long) -- base CCreatureActionBase(owner, 0.0, 0.0, the owner's random loaded "ALARM" animation, zeroed CSoundPair, 0, 1), own vtable (0x012736A4), the two words at +0xa8/+0xac from the arguments
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842370, length 121 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, the random-loaded-animation lookup @ 0x006924B0
// (`__fastcall`: ecx owner, edx name; a thunk onto CThingCreatureBase::GetRandomLoadedAnimFromName(name, true) @ 0x00662FA0),
// CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float, CAnimationEntry*, const CSoundPair&, long, long)
// @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the animation name is an implicit conversion temporary built first and re-addressed with `lea`; base arguments
// right to left (`push 1 ; push 0`, the zeroed sound pair, the lookup, 0.0f, 0.0f, the owner); the temporary dies after
// the base constructor; the two argument words are loaded before `pop edi`, stored after the vtable. `ret 0Ch`.
// Layout: retail CCreatureActionBase is 0xa8 bytes.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CTHINGAICREATURE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_AlertAllNearbyToThing.h"
CCreatureAction_AlertAllNearbyToThing::CCreatureAction_AlertAllNearbyToThing(CThingAICreature& owner, long radius, const CThing& thing)
    : CCreatureActionBase(owner, 0.0f, 0.0f, GetRandomAnimFromName(owner, "ALARM"), CSoundPair(), 0, 1)
    , Radius(radius)
    , Thing(&thing)
{
}
