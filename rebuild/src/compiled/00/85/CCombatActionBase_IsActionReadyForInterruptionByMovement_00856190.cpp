// 0x00856190 CCombatActionBase::IsActionReadyForInterruptionByMovement -- public virtual of CCombatActionBase (vftable 0x01259BD4 slot 28; NAME_FIXES_QUEUE PRIORITY def11)
// Leaf: ?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z
// Retail: Fable.exe @ 0x00856190: xor al,al ; ret 4. Identity: Ego_r.pdb + FableWin.pdb ?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z; the slot reader of landing def8_hrdummy
//   places it in the CCombatActionBase vftable 0x01259BD4 (vtcheck 81 slots, 0 mismatch).
// Port (R522-7): the HEAD row was a free-function stand-in; this row defines the member through the shared engine/CCombatActionBase.h with its
//   EXISTING opt-ins (the landed 0x0062E9B0 owner's define set, whose emitted ??_7 vtchecks 81 slots / 0 mismatch); no header edited.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"

bool CCombatActionBase::IsActionReadyForInterruptionByMovement(const C3DVector& position) const
{
    return false;
}
