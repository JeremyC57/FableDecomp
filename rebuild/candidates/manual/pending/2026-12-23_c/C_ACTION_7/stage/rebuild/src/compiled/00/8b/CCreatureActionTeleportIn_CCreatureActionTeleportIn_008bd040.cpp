// CCreatureAction_TeleportIn::CCreatureAction_TeleportIn(CThingCreatureBase& creature, bool createEffects) -- CCombatActionBase(creature, 250, zeroed CSoundPair), CreateEffects, then the combat animation "ST_TELEPORT_IN"
// Leaf: ??0CCreatureAction_TeleportIn@@QAE@AAVCThingCreatureBase@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008bd040, 100 bytes, thiscall, `ret 8`.
// Identity (proven): it stores vtable 0x0127E4AC (RTTI .?AVCCreatureAction_TeleportIn@@) after the CCombatActionBase constructor 0x00858030; Ego_r.pdb ??0CCreatureAction_TeleportIn@@QAE@AAVCThingCreatureBase@@_N@Z; Ego_r.pdb member CreateEffects (the last field; retail +0x114); animation literal 0x0127E5F0 "ST_TELEPORT_IN".
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, CCharString::CCharString(
//   const char*, long) 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0, ~CCharString 0x0099EAE0.
// Shape (family L091): the family L076 constructor with the one-creature base constructor and the member initialiser stored after
//   the vtable (retail +0x114, the class's only own member).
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
#define FABLE_RETAIL_CCREATUREACTION_TELEPORTIN_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TELEPORTIN_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TeleportIn.h"
CCreatureAction_TeleportIn::CCreatureAction_TeleportIn(CThingCreatureBase& creature, bool create_effects)
    : CCombatActionBase(creature, 250, CSoundPair())
    , CreateEffects(create_effects)
{
    {
        CCharString name("ST_TELEPORT_IN", -1);
        SetCombatAnimation(name);
    }
}
