// NCreatureMode::CModeChargeForcePush::FrameUpdate() -- base update; while the creature still carries type flag 8, set it performing the force-push "out of" action (hitting only enemies when the mode says so)
// Leaf: ?FrameUpdate@CModeChargeForcePush@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DFF50, 121 bytes (+ int3 padding), `ret`; vtable 0x01268328 slot 3.
// Callees: CModeBase::FrameUpdate @ 0x0073AC50 (qualified), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long,
//   const CSoundPair&) @ 0x00858030 (action code 0x96), CThingCreatureBase::SetCurrentAction @ 0x006644F0,
//   ~CCombatActionBase @ 0x0062E900. Action vtable 0x01286874 = CCreatureAction_ForcePushOutOf (rtti-vtables.tsv).
// Name: FableWin.pdb `?FrameUpdate@CModeChargeForcePush@NCreatureMode@@UAEXXZ`; the action's PDB members are
//   `??0CCreatureAction_ForcePushOutOf@@QAE@AAVCThingCreatureBase@@@Z` and `SetOnlyHitEnemies()`.
// Layout: Ego_r.pdb CModeChargeForcePush: CModeStandBase 0x68, Filter +0x68, OnlyHitEnemies +0x74. Retail action sizeof
//   0x118 (CCombatActionBase 0x114 + OnlyHitEnemies +0x114; landed Clone 0x008E5030). Creature type flags +0x6c.
// Shape: a named action local built by the inline ctor (zeroed CSoundPair temporary in the first frame words, then the
//   base call, the vtable and the false OnlyHitEnemies store), `if (OnlyHitEnemies) action.SetOnlyHitEnemies();`
//   (the 0 then 1 byte stores), SetCurrentAction, then the generated dtor (just ~CCombatActionBase).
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
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CCREATUREACTION_FORCEPUSHOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_FORCEPUSHOUTOF_INLINE_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ForcePushOutOf.h"
#include "engine/NCreatureMode_CModeChargeForcePush.h"
void NCreatureMode::CModeChargeForcePush::FrameUpdate()
{
    CModeBase::FrameUpdate();
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
    if (creature.GetTypeFlags() & 8) {
        CCreatureAction_ForcePushOutOf action(creature);
        if (OnlyHitEnemies)
            action.SetOnlyHitEnemies();
        creature.SetCurrentAction(action);
    }
}
