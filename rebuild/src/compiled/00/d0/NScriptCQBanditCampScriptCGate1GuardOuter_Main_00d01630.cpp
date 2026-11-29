// NScript::CQ_BanditCampScript::CGate1GuardOuter::Main
// Leaf: ?Main@CGate1GuardOuter@CQ_BanditCampScript@NScript@@EAEXXZ
// Flags: none
// Inferred: FableWin register_scripts.obj marks Main, Alloc and the original quest context inline.
// Pick-any: the existing 46-byte movie deleting destructor is covered by the AUTH30 comparison.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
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
extern CDefPointer<const CScriptDef> pGlobalScriptDef;                  // 0x0143E90C
#include "engine/TRetVoid.h"


#define FABLE_RETAIL_BANDIT_GATE_ONE_FACTORY_PASS31
#define FABLE_RETAIL_BANDIT_GATE_ONE_BODY_PASS31
#include "engine/CQ_BanditCampScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
// Fidelity: scaffolding, not retail. The original entity binding uses this member.
namespace {
typedef NScript::CQ_BanditCampScript GateQuest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *GateAllocator)(
    GateQuest&, CScriptDataBase*, const CScriptThing&);
GateAllocator GetGate1GuardOuterAllocator() { return &GateQuest::CGate1GuardOuter::Alloc; }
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