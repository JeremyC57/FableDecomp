// CCombatSequence_ScorpionLungeAttack::OnCreate() -- LastFrameUsed = the world frame plus a world-seeded random up to ten seconds of frames; then
//   queue a CCreatureAction_BalverineLungeAttack on the sequence's creature and target, then the base OnCreate
// Leaf: ?OnCreate@CCombatSequence_ScorpionLungeAttack@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00907010, 200 bytes (208 with padding), virtual (vftable slot 1; FableWin 0x02B40D90).
// Callees: CWorld::GetWorldSeed 0x0049D810, GFROR13 0x00497890 (the inline GFRandom), CWorld::GetFrame 0x0049D870, operator new 0x00BFEA1A
//   (0x114 bytes), CCreatureAction_BalverineLungeAttack(CThingCreatureBase&, CThingCreatureBase&) 0x008CCC70, CCountedPointer<CCombatActionBase>::Reset
//   0x00905FD0, CCombatSequenceBase::PushAction(CCombatAction&) 0x008B0B10, CCombatSequenceBase::OnCreate() 0x008B0650, the count block's deleter
//   and operator delete 0x00BFE9BC (the CCombatAction's implicit destructor). Statics: CMainGameComponent::PMainGameComponent 0x013B86A0 (World
//   +0x24), CMainGameComponent::ConstantFPS 0x01375550.
// Agent BEH42 (2026-12-07, run uBL): port onto the shared headers -- engine/CCombatSequence_ScorpionLungeAttack.h (_VIRTUAL_MODEL: LastFrameUsed
//   +0x28) over engine/CCombatSequenceBase.h (+ _ACCESSORS), engine/CCombatAction.h (run uBA), engine/CCreatureAction_BalverineLungeAttack.h
//   (_VIRTUAL_MODEL + _CTOR, this run), engine/CMainGameComponent.h (Get / GetConstantFPS / _GETWORLD), engine/CWorld.h, engine/GFRandom.h. Was the
//   row-local CWorld / CMainGameComponent / WorldRandomRange / CCountedPointer / SCountBlock / CSoundPair / sequence models and the made-up
//   ctor form ??0CCombatAction_008ccc70@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z.
// Shape: the fps and the seed are named locals read before the random draw, then the frame read (HEAD's statement order); the K043 OnCreate
//   form after (uBA 0x00906C60).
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
#define FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINELUNGEATTACK_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the pick-any ReleaseData<CCombatActionBase> COMDAT then equals its owner row 0x0085A640
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_SCORPIONLUNGEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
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
#include "engine/CCreatureAction_BalverineLungeAttack.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequence_ScorpionLungeAttack.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"

void CCombatSequence_ScorpionLungeAttack::OnCreate()
{
    long frames_per_second = CMainGameComponent::GetConstantFPS();
    unsigned long* seed = CMainGameComponent::Get()->GetWorld().GetWorldSeed();
    unsigned long offset = GFRandom(frames_per_second * 10, seed);
    LastFrameUsed = CWorld::GetFrame() + offset;
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_BalverineLungeAttack(GetCreature(), GetTarget()));
    PushAction(action);
    CCombatSequenceBase::OnCreate();
}
