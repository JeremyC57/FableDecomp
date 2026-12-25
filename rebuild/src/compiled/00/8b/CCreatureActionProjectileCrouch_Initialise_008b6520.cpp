// Leaf: ?Initialise@CCreatureAction_ProjectileCrouch@@UAEXXZ
// CCreatureAction_ProjectileCrouch::Initialise() -- the one of the base, a tail jump to 0x00857520
// Retail: Fable.exe @ 0x008B6520, 5 bytes.
// Class (account C, 2026-12-25): the shared headers in place of the free function; the name is the one of Ego_r.pdb and FableWin.pdb, slot 12 of table 0x0127AC94.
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
#define FABLE_RETAIL_CCREATUREACTION_PROJECTILECROUCH_CLASS
#define FABLE_RETAIL_CCREATUREACTION_PROJECTILECROUCH_VIRTUALS
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ProjectileCrouch.h"
void CCreatureAction_ProjectileCrouch::Initialise()
{
    CCombatActionBase::Initialise();
}
