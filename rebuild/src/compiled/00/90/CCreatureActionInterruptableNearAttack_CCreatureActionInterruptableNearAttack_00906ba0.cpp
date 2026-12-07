// CCreatureAction_InterruptableNearAttack::CCreatureAction_InterruptableNearAttack(CThingCreatureBase& creature, CThing& target) -- the out-of-line COMDAT copy of
//   the inline constructor: CCombatActionBase(creature, target, 150, CSoundPair()), then the vtable
// Leaf: ??0CCreatureAction_InterruptableNearAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00906BA0, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x01262D94.
// Identity (proven): it stores vtable 0x01262D94 whose RTTI is .?AVCCreatureAction_InterruptableNearAttack@@; FableWin.pdb only (one PDB, used as proven; 0x02B3F570)
//   ??0CCreatureAction_InterruptableNearAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z; no direct callers (the OnCreate callers expand it inline).
// Callee: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30 (bound).
// Port (agent BEH48, 2026-12-07, run uNA2; landing beh46 ruling 2): onto the hand-written engine/CCreatureAction_InterruptableNearAttack.h (_VIRTUAL_MODEL + the new
//   declaration-only _CTOR, the BEH45 LeapBack 0x00906A80 form). Was: row-local CThingCreatureBase / CSoundPair / CCombatActionBase / class models. Self unchanged.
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
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_CTOR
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
#include "engine/CCreatureAction_InterruptableNearAttack.h"

CCreatureAction_InterruptableNearAttack::CCreatureAction_InterruptableNearAttack(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}
