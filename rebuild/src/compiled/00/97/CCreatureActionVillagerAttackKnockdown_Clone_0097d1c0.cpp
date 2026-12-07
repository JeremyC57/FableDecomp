// CCreatureAction_VillagerAttackKnockdown::Clone() const -- new CCreatureAction_VillagerAttackKnockdown(*this): the implicit copy constructor inlined
//   (CCombatActionBase's copy 0x0062F3B0, then the Blockable byte at +0x114, then the vtable)
// Leaf: ?Clone@CCreatureAction_VillagerAttackKnockdown@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097D1C0, 59 bytes, thiscall. Identity: slot 11 of vftable 0x01298F74 (RTTI .?AVCCreatureAction_VillagerAttackKnockdown@@);
//   Ego_r + FableWin ?Clone@CCreatureAction_VillagerAttackKnockdown@@UBEPAVCCreatureActionBase@@XZ.
// Port + respell (agent BEH46, 2026-12-07, run uVK; landing beh45 ruling 2): was the made-up ?Clone@CCreatureAction_VillagerAttackKnockdown@@QAEPAUCBase_0062f3b0@@XZ
//   over a row-local class; now the virtual member on the shared header (VIRTUAL_MODEL) with the new FABLE_RETAIL_CCREATUREACTION_VILLAGERATTACKKNOCKDOWN_NATURAL_TAIL
//   opt-in (pack 4, no _pad_0x115 member: the implicit copy copies Blockable only, as retail). Callees operator new 0x00BFEA1A (0x118),
//   ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0 (bound).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERATTACKKNOCKDOWN_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_VILLAGERATTACKKNOCKDOWN_NATURAL_TAIL   // landing beh45 ruling 2: the tail bytes are padding, not a member
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_VillagerAttackKnockdown.h"

CCreatureActionBase* CCreatureAction_VillagerAttackKnockdown::Clone() const
{
    return new CCreatureAction_VillagerAttackKnockdown(*this);
}
