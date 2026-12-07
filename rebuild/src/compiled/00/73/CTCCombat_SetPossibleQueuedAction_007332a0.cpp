// CTCCombat::SetPossibleQueuedAction(const CCreatureActionBase& action) -- when the parent creature already has queued actions, the action is queued behind them and true is returned; otherwise false
// Leaf: ?SetPossibleQueuedAction@CTCCombat@@QAE_NABVCCreatureActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007332A0, length 40 bytes (+ int3 padding). Ego_r.pdb 0x0074B430 + FableWin.pdb 0x025023F0
//   ?SetPossibleQueuedAction@CTCCombat@@QAE_NABVCCreatureActionBase@@@Z (Ego_r order IsMeleeBlockCounterValid 0x0074B420 / this =
//   retail 0x00733290 / 0x007332A0).
// Port + respell (agent BEH35, 2026-12-07): was the stand-in ?SetPossibleQueuedAction@CTCCombat_Methods@@QAE_NPAUCCreatureAction@@@Z on a
//   row-local derived struct and CThingCreatureBase model; now the shared engine/CTCCombat.h retail class (add-only
//   _SETPOSSIBLEQUEUEDACTION) and engine/CThingCreatureBase.h (HasQueuedActions 0x00661F20 Ego_r + FableWin, add-only _HASQUEUEDACTIONS;
//   AddQueuedAction 0x00664490 under the existing _ACTIONQUERY).
// Layout = engine/CTCCombat.h: ParentCreature +0x24.
// Shape: the parent creature is re-read from `this` for each call (esi = this), `mov al,1` / `xor al,al` byte returns.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_HASQUEUEDACTIONS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_SETPOSSIBLEQUEUEDACTION
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

bool CTCCombat::SetPossibleQueuedAction(const CCreatureActionBase& action)
{
    if (ParentCreature->HasQueuedActions()) {
        ParentCreature->AddQueuedAction(action);
        return true;
    }
    return false;
}
