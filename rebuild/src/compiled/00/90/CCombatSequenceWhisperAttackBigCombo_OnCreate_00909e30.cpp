// Leaf: ?OnCreate@CCombatSequenceWhisperAttackBigCombo@@UAEXXZ

// Class (account C, 2026-12-25): the shared headers in place of the local copies, as in 0x00909CB0; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_INLINE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERATTACKBIGCOMBO_VIRTUAL_MODEL
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_VT_CCREATUREACTION_INTERRUPTABLEMIDATTACK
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
#include "engine/CCreatureAction_InterruptableMidAttack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceWhisperAttackBigCombo.h"

void CCombatSequenceWhisperAttackBigCombo::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
