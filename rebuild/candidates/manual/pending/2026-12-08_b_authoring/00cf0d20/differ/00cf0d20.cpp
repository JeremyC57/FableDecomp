// 00cf0d20 NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::Main
// Grade: DIFFER(2821v2755) -- 10 hunks (B12A run 15, c2): in-class route matches the whole body; residue = exit-pad tail duplication: retail shares one tail (call ~CBaseObject 0x0099A430; ~seh_me 0x007E74D0; epilogue) at 0x00CF17CA for every movie-scope return pad (2 rets in all), ours duplicates that tail into 4 pads (5 rets, +66 bytes)
// Leaf: ?Main@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@EAEXXZ
// Flags: none
// Inferred: FableWin records all three quest functions inline in register_scripts.obj.
// The original PhaseOne materializes the scripted handle. The necklace quest materializes CTimer.
// Main is the in-class body of engine/CQ_ArenaHoldingScriptScript.h (FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE, EXTRA_RULES 2026-11-27 R1/R2: ctor + Alloc in the same opt-in, a helper takes Alloc's address).
// Inferred: the PhaseOne / necklace scaffolding as in the landed register_scripts rows 0x00D0C410 / 0x00D09010 / 0x00D07E50.
#define FABLE_RETAIL_BANDIT_FORGER_TIMER_PASS31
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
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


#include "engine/fable_script_animation_defaults.h"
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE



#include "engine/CQ_ArenaHoldingScriptScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
// Fidelity: scaffolding, not retail. The original entity binding uses this member.
namespace {
typedef NScript::CQ_ArenaHoldingScriptScript GateQuest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *GateAllocator)(
    GateQuest&, CScriptDataBase*, const CScriptThing&);
GateAllocator GetGuardAllocator() { return &GateQuest::CEntranceGuard2::Alloc; }
}

#define FABLE_RETAIL_SECRET_PASSAGE_PHASE_ONE_PASS31
#include "engine/NScript_CQ_SecretPassageScript.h"
// Fidelity: scaffolding, not retail. Keep the original inline owner as a selectable COMDAT.
namespace {
typedef NScript::CQ_SecretPassageScript Passage;
typedef void (Passage::*PhaseMethod)();
PhaseMethod GetPhaseOne() { return &Passage::PhaseOne; }
}

#define FABLE_RETAIL_PARANOID_CHECK_NECKLACE_PASS31
#include "engine/CV_ParanoidWhispersScript.h"
// Fidelity: scaffolding, not retail. The original quest spawns this member at 00EBEF80.
namespace {
typedef NScript::CV_ParanoidWhispersScript WhisperQuest;
typedef void (WhisperQuest::*NecklaceMethod)();
NecklaceMethod GetNecklaceCheck() { return &WhisperQuest::CheckForNecklaceAndQuit; }
}