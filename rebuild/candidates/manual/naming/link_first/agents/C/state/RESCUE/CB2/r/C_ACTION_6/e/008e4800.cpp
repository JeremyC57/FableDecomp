// CCreatureAction_ForcePushOutOf::CCreatureAction_ForcePushOutOf(CThingCreatureBase& thing) -- Initialise the combat action and its flag.
// Leaf: ??0CCreatureAction_ForcePushOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Identity: own full RTTI 01286874 and original PDB constructor; base00858030 takes CThingCreatureBase&,long,const CSoundPair&.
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
#define FABLE_RETAIL_CCREATUREACTION_FORCEPUSHOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_FORCEPUSHOUTOF_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ForcePushOutOf.h"
CCreatureAction_ForcePushOutOf::CCreatureAction_ForcePushOutOf(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 150, CSoundPair())
    , OnlyHitEnemies(false)
{
}
