// CCreatureAction_JackDeathInto::CCreatureAction_JackDeathInto(CThingCreatureBase& creature) -- select the combat sound pair and animation.
// Leaf: ??0CCreatureAction_JackDeathInto@@QAE@AAVCThingCreatureBase@@@Z
// Identity: proven; own RTTI 01297DFC and exact PDB ctor; base00858030; protected GetSoundPair008561A0 and SetCombatAnimation008574D0 exact PDB names; own animation literal DEATH_INTO and SWORD_SWING sound name.
// Signature audit: original CCharString(const char*,long) uses PDB ??0CCharString@@QAE@PBDJ@Z; old int/H alias removed, actual test constructor corrected too.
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
#define FABLE_RETAIL_CCREATUREACTION_JACKDEATHINTO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_JACKDEATHINTO_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JackDeathInto.h"
CCreatureAction_JackDeathInto::CCreatureAction_JackDeathInto(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 250, GetSoundPair(creature, "SWORD_SWING"))
{
    {
        CCharString name("DEATH_INTO", -1);
        SetCombatAnimation(name);
    }
}
