// Leaf: ?OnAnimationLoaded@CCreatureAction_GenericAimProjectileWeapon@@UAEXXZ
// CCreatureAction_GenericAimProjectileWeapon::OnAnimationLoaded() -- the one of the base (0x00859EF0), then TotalTime (+0x10) is 7
// Retail: Fable.exe @ 0x008BEDC0, 17 bytes.
// Class (account C, 2026-12-25): the shared headers in place of the method class of its own; the name is the one of Ego_r.pdb and FableWin.pdb, slot 68 of table 0x0127F614.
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
#define FABLE_RETAIL_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_GenericAimProjectileWeapon.h"
void CCreatureAction_GenericAimProjectileWeapon::OnAnimationLoaded()
{
    CCombatActionBase::OnAnimationLoaded();
    TotalTime = 7;
}
