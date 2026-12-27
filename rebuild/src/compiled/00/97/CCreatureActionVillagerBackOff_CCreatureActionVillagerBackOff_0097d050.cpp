// CCreatureAction_VillagerBackOff::CCreatureAction_VillagerBackOff(CThingCreatureBase& creature,CThingCreatureBase& enemy) -- initialise the fifty-frame combat action with its selected sound pair.
// Leaf: ??0CCreatureAction_VillagerBackOff@@QAE@AAVCThingCreatureBase@@0@Z
// Identity: proven; own RTTI 01299204 and PDB exact ctor; actual CCombatActionBase00857F30 and protected static fastcall GetSoundPair008561A0 exact PDB spelling; null CCharString constructor0099EBF0/destructor0099EAE0.
// Signature audit: original CCharString(const char*,long) uses PDB ??0CCharString@@QAE@PBDJ@Z; old int/H alias removed, actual test constructor corrected too.
// Layout: generated headers flatten CBaseClass/CBaseObject/action hierarchy and omit constructor/protected helper APIs. Local original chain preserves action168/combat276. CThing tags only supply reference conversion; no object fields/sizeof used. Actual CCharString4/CSoundPair8; shared headers absent.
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
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERBACKOFF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERBACKOFF_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_VillagerBackOff.h"
CCreatureAction_VillagerBackOff::CCreatureAction_VillagerBackOff(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 50, GetSoundPair(creature, static_cast<const char*>(0)))
{
}
