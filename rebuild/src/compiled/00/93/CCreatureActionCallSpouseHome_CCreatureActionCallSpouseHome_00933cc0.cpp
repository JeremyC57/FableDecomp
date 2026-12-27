// CCreatureAction_CallSpouseHome::CCreatureAction_CallSpouseHome(CThingCreatureBase& owner) -- the base action for the owner: speed -1, end time 1.0f, the owner's random loaded "STANDARD_CAST" animation, an empty sound pair, flags 0 / 0
// Leaf: ??0CCreatureAction_CallSpouseHome@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00933CC0, 99 bytes, thiscall, `ret 4`. Vtable 0x0129203C.
// Identity (proven): it stores vtable 0x0129203C whose RTTI is .?AVCCreatureAction_CallSpouseHome@@; Ego_r.pdb ??0CCreatureAction_CallSpouseHome@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x009574B0); the literal 0x0125915C is "STANDARD_CAST"; only caller CAIStateGroup_MinionMotherProtectFamily::Update 0x00933BB0 (landed).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCreatureActionBase::GetRandomAnimFromName(const
//   CThingCreatureBase&, const CCharString&) 0x006924B0 (`__fastcall`), CCreatureActionBase::CCreatureActionBase(
//   CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   CCharString::~CCharString() 0x0099EAE0.
// Shape (family K028, representative 0x007EBA20): the landed G044 constructor 0x00842AF0 with a nonzero end time; with no
//   shared zero for the float VC7.1 builds the CSoundPair() temporary before its address is pushed.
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
#define FABLE_RETAIL_CCREATUREACTION_CALLSPOUSEHOME_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CALLSPOUSEHOME_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_CallSpouseHome.h"
CCreatureAction_CallSpouseHome::CCreatureAction_CallSpouseHome(CThingCreatureBase& creature)
    : CCreatureActionBase(creature, -1.0f, 1.0f, GetRandomAnimFromName(creature, "STANDARD_CAST"), CSoundPair(), 0, 0)
{
}
