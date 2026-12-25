// Leaf: ?OnAnimationLoaded@CCreatureAction_NymphGetHit@@UAEXXZ
// CCreatureAction_NymphGetHit::OnAnimationLoaded() -- the one of the base (0x00859EF0), then ActionTime (+0x14) is half of TotalTime (+0x10)
// Retail: Fable.exe @ 0x008C9DD0, 21 bytes.
// Class (account C, 2026-12-25): the shared headers in place of the method class of its own; the name is the one of Ego_r.pdb and FableWin.pdb, slot 68 of table 0x01263F84.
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
#define FABLE_RETAIL_CCREATUREACTION_NYMPHGETHIT_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_NYMPHGETHIT
#define FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_NymphGetHit.h"
void CCreatureAction_NymphGetHit::OnAnimationLoaded()
{
    CCombatActionBase::OnAnimationLoaded();
    ActionTime = TotalTime / 2;
}
