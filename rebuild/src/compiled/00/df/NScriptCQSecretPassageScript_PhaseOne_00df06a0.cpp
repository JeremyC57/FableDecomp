// CQ_SecretPassageScript::PhaseOne() -- run the mother's torture sequence, then wait (one script frame at a time) until the mother has been found
// Leaf: ?PhaseOne@CQ_SecretPassageScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DF06A0, length 162 bytes; called from DoMission (0x00DEFF60).
// Callees: CBaseObject() 0x0099A380 / ~CBaseObject 0x0099A430 and the out-of-line ~CScriptGameResourceObjectScriptedThingBase
// 0x007E74D0 (the handle local), operator delete 0x00BFE9BC, MotherTortureThread 0x00DF0750 (manifest label),
// CScriptBase::IsActiveThreadTerminating 0x00CB7940, NewScriptFrame (slot 7) through the interface (+0x40).
// Layout: MotherFound +0x4b (Ego_r.pdb +0x5f - 0x14).
// Shape: an unused scripted-thing handle local (inline ctor: CBaseObject call, vtable 0x0127094C, zeroed counted pointer
// from ebx); the early return in the wait loop gets the inlined destructor, the common exit calls it out of line; the
// final thread test's result is dropped (its `return` merges with the fall-through).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00DF06A0): the body is the shared in-class PhaseOne of engine/NScript_CQ_SecretPassageScript.h
//   (opt-in FABLE_RETAIL_SECRET_PASSAGE_PHASE_ONE_PASS31, the text this row had on the header class: `Game.` is CLevelScriptBase's
//   interface reference at +0x40), so this object emits it as a pick-any COMDAT like the Codex pass 31 includers (0x00D01630 and four more
//   bandit-camp rows, EQ to this address), not a strong copy (the local CQuestScriptBase / class models are gone). The opt-in set is the
//   one those includers compile it under.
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
#define FABLE_RETAIL_SECRET_PASSAGE_PHASE_ONE_PASS31
#include "engine/NScript_CQ_SecretPassageScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf88): takes the address of the header's inline member so this object emits it as a pick-any
//   COMDAT. Internal to this TU (hashed name), never called.
typedef void (NScript::CQ_SecretPassageScript::* TPassageThread)();
TPassageThread ReferenceMotherWait() { return &NScript::CQ_SecretPassageScript::PhaseOne; }
}
