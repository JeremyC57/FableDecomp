// CCreatureAction_VillagerAttackKnockdown::IsBlockable() const -- returns the Blockable flag (+0x114)
// Leaf: ?IsBlockable@CCreatureAction_VillagerAttackKnockdown@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097D0E0, 7 bytes, thiscall. Identity: slot 29 of vftable 0x01298F74; Ego_r + FableWin
//   ?IsBlockable@CCreatureAction_VillagerAttackKnockdown@@UBE_NXZ.
// Port + respell (agent BEH46, 2026-12-07, run uVK): was the stand-in ?IsBlockable@CCreatureAction_VillagerAttackKnockdown_Methods@@QAEEXZ (owner rule
//   2026-11-05; T3 nf319 / nf322 / nF325 port lines); now the virtual member on the shared header (VIRTUAL_MODEL, NATURAL_TAIL as the other two rows).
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

bool CCreatureAction_VillagerAttackKnockdown::IsBlockable() const
{
    return Blockable;
}
