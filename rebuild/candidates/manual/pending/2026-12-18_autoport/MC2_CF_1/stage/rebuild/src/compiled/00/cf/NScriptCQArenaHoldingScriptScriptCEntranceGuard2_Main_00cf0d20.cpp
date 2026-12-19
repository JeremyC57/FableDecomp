// NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::Main() -- the arena entrance guard: greets the hero, reacts to attacks and cancellations (body: the in-class Main of engine/CQ_ArenaHoldingScriptScript.h under the Codex pass 33 guard, landed with the header patch 76806299f3)
// Leaf: ?Main@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ
// Inline-budget: call the CScriptThing copy from the entity factories and expand
// it at Guard +df. Use the shared scripted constructor and Orchard release.
// Farmer's scoped cold return retains the call to the complete movie cleanup.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT

#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CScriptThing.h"
#undef FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
#include "engine/CEntityScriptBase.h"
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#include "engine/CScriptGameResourceObjectBase.h"
#define FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#undef FABLE_RETAIL_BATTLE_MINION_MEMBERS
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"

#include "engine/fable_script_animation_defaults.h"
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE

#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_FANMARKER
#define FABLE_RETAIL_ARENA_FAN_MAIN_PASS33
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include <stdlib.h>
#define FABLE_RETAIL_ORCHARD_FARMER_MAIN_PASS33
#include "engine/CQ_ArenaHoldingScriptScript.h"
#include "engine/CQ_HobbeToothContestScript.h"
// Fidelity: scaffolding, not retail. The four registered factories are group members.
namespace {
typedef NScript::CQ_ArenaHoldingScriptScript Arena;
typedef NScript::CQ_HobbeToothContestScript Quest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *ArenaFactory)(Arena&, CScriptDataBase*, const CScriptThing&);
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *FarmerFactory)(Quest&, CScriptDataBase*, const CScriptThing&);
typedef CScriptBase* (FABLE_FASTCALL *QuestFactory)(CScriptDataBase*, CGameScriptInterfaceBase&);
ArenaFactory ReferenceEntranceGuard2() { return &Arena::CEntranceGuard2::Alloc; }
ArenaFactory ReferenceFanMarker() { return &Arena::CFanMarker::Alloc; }
QuestFactory QuestFactoryAddress() { return &Quest::Alloc; }
FarmerFactory FarmerFactoryAddress() { return &Quest::COrchardFarmFarmer::Alloc; }
}
