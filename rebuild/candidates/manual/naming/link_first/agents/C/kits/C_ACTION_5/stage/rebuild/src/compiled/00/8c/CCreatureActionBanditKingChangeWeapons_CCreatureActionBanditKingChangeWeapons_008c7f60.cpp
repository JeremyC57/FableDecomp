// CCreatureAction_BanditKingChangeWeapons::CCreatureAction_BanditKingChangeWeapons(CThingCreatureBase& owner) -- the base action for the owner: speed -1, end time 0.75f, the owner's random loaded "BK_NEW_WEAPONS" animation, an empty sound pair, flags 0 / 0
// Leaf: ??0CCreatureAction_BanditKingChangeWeapons@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C7F60, 99 bytes, thiscall, `ret 4`. Vtable 0x0128180C.
// Identity (proven): it stores vtable 0x0128180C whose RTTI is .?AVCCreatureAction_BanditKingChangeWeapons@@; Ego_r.pdb ??0CCreatureAction_BanditKingChangeWeapons@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x008FF4E0); the literal 0x01281924 is "BK_NEW_WEAPONS"; only caller CAIStateGroup_BanditKingThrowWeapons::Update 0x00961640.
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
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_BanditKingChangeWeapons.h"
CCreatureAction_BanditKingChangeWeapons::CCreatureAction_BanditKingChangeWeapons(CThingCreatureBase& creature)
    : CCreatureActionBase(creature, -1.0f, 0.75f, GetRandomAnimFromName(creature, "BK_NEW_WEAPONS"), CSoundPair(), 0, 0)
{
}
