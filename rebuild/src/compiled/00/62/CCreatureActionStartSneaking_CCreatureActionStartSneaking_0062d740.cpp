// CCreatureAction_StartSneaking::CCreatureAction_StartSneaking(CThingCreatureBase& owner) -- the base action for the owner: zero timings, the owner's random loaded "ST_SNEAK" animation, an empty sound pair, flags 0 / 1
// Leaf: ??0CCreatureAction_StartSneaking@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062D740, 101 bytes, thiscall, `ret 4`. Vtable 0x01258DFC.
// Identity (proven): it stores vtable 0x01258DFC whose RTTI is .?AVCCreatureAction_StartSneaking@@; Ego_r.pdb ??0CCreatureAction_StartSneaking@@QAE@AAVCThingCreatureBase@@@Z;
//   the literal 0x01258F14 is "ST_SNEAK"; its caller is CWorld::EASkipCutScene 0x00629F50. The manifest's "CCreatureAction_AlertToPlayer" is propagated.
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCreatureActionBase::GetRandomAnimFromName(const
//   CThingCreatureBase&, const CCharString&) 0x006924B0 (`__fastcall`), CCreatureActionBase::CCreatureActionBase(
//   CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   CCharString::~CCharString() 0x0099EAE0.
// Shape (family M171, representative 0x0062D740): the landed constructors 0x008C7F60 / 0x00842AF0 (family K028) with both
//   timings zero -- the CSoundPair() zeros are then stored after its address is pushed.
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
#define FABLE_RETAIL_CCREATUREACTION_STARTSNEAKING_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STARTSNEAKING_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_StartSneaking.h"
CCreatureAction_StartSneaking::CCreatureAction_StartSneaking(CThingCreatureBase& creature)
    : CCreatureActionBase(creature, 0.0f, 0.0f, GetRandomAnimFromName(creature, "ST_SNEAK"), CSoundPair(), 0, 1)
{
}
