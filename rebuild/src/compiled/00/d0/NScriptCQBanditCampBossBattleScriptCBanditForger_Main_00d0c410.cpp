// 00d0c410 NScript::CQ_BanditCampBossBattleScript::CBanditForger::Main
// Leaf: ?Main@CBanditForger@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ
// Flags: none
// Inferred: FableWin records all three quest functions inline in register_scripts.obj.
// The original PhaseOne materializes the scripted handle. The necklace quest materializes CTimer.
// Main expands GetTime at 00D0C6EE. See the timer header for the per-member inline decision.
#define FABLE_RETAIL_BANDIT_FORGER_TIMER_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRGBCOLOUR

#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0) { } else for
#endif
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#include "engine/CIsThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CTimer.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "engine/EScriptAIPriority.h"
#include "engine/EHeroAbility.h"
#include "engine/fable_script_distance.h"
#include "engine/CSpawnedFunc2.h"
#include "engine/TRetVoid.h"


#define FABLE_RETAIL_BANDIT_FORGER_ONPERSIST_PRIVATE
#define FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_FORGER
#define FABLE_RETAIL_BANDIT_FORGER_INLINE_PASS31
#include "engine/fable_script_def_global.h"
namespace NGlobalConsole { extern bool GDefaultToUsingPhysicsInCutsceneAnimations; }



#include "engine/CQ_BanditCampBossBattleScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
// Fidelity: scaffolding, not retail. The original entity binding uses this member.
namespace {
typedef NScript::CQ_BanditCampBossBattleScript GateQuest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *GateAllocator)(
    GateQuest&, CScriptDataBase*, const CScriptThing&);
GateAllocator GetForgerAllocator() { return &GateQuest::CBanditForger::Alloc; }
}

#define FABLE_RETAIL_SECRET_PASSAGE_PHASE_ONE_PASS31
#include "engine/NScript_CQ_SecretPassageScript.h"
// Debt (compile-order scaffolding, advisor 2026-12-08, owner delegated; Fidelity: scaffolding, not retail): the PhaseOne helper keeps the original inline owner as a selectable COMDAT so the callee takes c2's heuristic path (0x00DDD430 traces). Object mode strips it and regrades.
namespace {
typedef NScript::CQ_SecretPassageScript Passage;
typedef void (Passage::*PhaseMethod)();
PhaseMethod GetPhaseOne() { return &Passage::PhaseOne; }
}

#define FABLE_RETAIL_PARANOID_CHECK_NECKLACE_PASS31
#include "engine/CV_ParanoidWhispersScript.h"
// Debt (compile-order scaffolding, advisor 2026-12-08, owner delegated; Fidelity: scaffolding, not retail): the necklace helper (the original quest spawns this member at 00EBEF80) emulates retail's compile order. Object mode strips it and regrades.
namespace {
typedef NScript::CV_ParanoidWhispersScript WhisperQuest;
typedef void (WhisperQuest::*NecklaceMethod)();
NecklaceMethod GetNecklaceCheck() { return &WhisperQuest::CheckForNecklaceAndQuit; }
}