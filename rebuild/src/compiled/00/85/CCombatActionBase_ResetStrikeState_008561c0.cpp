// CCombatActionBase::ClearCombatActionVariables() -- clears the strike-event timing, the interrupt/hit flags and the animation stage of a combat action (called at the end of both CCombatActionBase ctors and at the start of CCombatActionBase::Initialise)
// Leaf: ?ClearCombatActionVariables@CCombatActionBase@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008561C0, length 120 bytes (padded to 128), `ret`, no callees.
// Catalog label "CV_ChickenKickingScript::Init" is a wrong propagation: the callers are CCombatActionBase::Initialise
// (0x00857520) and the CCombatActionBase ctors 0x00857E40 / 0x00857F30 (+ 0x00858030); the stores fit the PDB
// CCombatActionBase members 0x14 below their Ego_r.pdb offsets (retail CCreatureActionBase is 0xa8, the retail
// StrikeEvents list is the 4-byte sentinel at +0xbc).
// Naming (account C, 2026-12-26): Ego_r.pdb 0x00836320 and FableWin.pdb 0x02823F10, protected. In FableWin.exe the constructor 0x02823AE0 (retail
// 0x00857F30) calls it last, as retail's does; Ego_r.exe has the same stores 0x14 higher, expanded at the end of its constructor. Was ResetStrikeState, a descriptive name.
// Layout (retail): LastStrikeEventEndTime +0xc0, StrikeEventInterruptTime +0xc4, StrikeEventResetComboTime +0xc8,
// MovementEventInterruptFrame +0xcc (untouched), StrikeSpeedVariationStartTime +0xd0, ...EndTime +0xd4,
// nine flags +0xd8..+0xe0, LastAnimStage +0xe4, HitThing +0xe8, HitCreature +0xe9, FrameUpdatePauseFrames +0xec.
// Shape: the statements follow retail's store order.
// Class (account C, 2026-12-26): the shared headers in place of the local copy.
#define FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_CLEARCOMBATACTIONVARIABLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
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
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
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

void CCombatActionBase::ClearCombatActionVariables()
{
    HasPerformAction = false;
    StrikeEventInterruptTime = 0.0f;
    HasStrikeEventInterrupt = false;
    StrikeEventInterruptActive = false;
    PreferredFinalPosSet = false;
    LastAnimStage = -1;
    HasStrikeEventResetCombo = false;
    StrikeEventResetComboTime = 0.0f;
    HasMovementEventInterrupt = false;
    MovementEventInterruptActive = false;
    LastStrikeEventEndTime = 0;
    SentMissedEvent = false;
    HasResetMeleeCombatAbilityEffects = false;
    StrikeSpeedVariationStartTime = -1.0f;
    StrikeSpeedVariationEndTime = -1.0f;
    HitThing = false;
    HitCreature = false;
    FrameUpdatePauseFrames = 0;
}