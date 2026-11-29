// CV_ParanoidWhispersScript::CheckForNecklaceAndQuit() -- each frame, once the hero holds Lady Grey's stolen necklace (and the timer has run out), point the Mayor's Invitation quest card at Bowerstone and deactivate the active quest
// Leaf: ?CheckForNecklaceAndQuit@CV_ParanoidWhispersScript@NScript@@QAEXXZ
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EBF1E0, 432 bytes, plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating
//   0x00CB7940; the global script interface 0x0143E8F8 slots RegisterTimer (87), DeregisterTimer (88), SetTimer (89),
//   GetTimer (90) behind the inline CTimer; through the script's interface (+0x40) NewScriptFrame (slot 7), GetHero
//   (slot 70), IsObjectInThingsPossession (slot 184), DeactivateQuestLater (slot 281), SetQuestCardObjective (slot 296),
//   GetActiveQuestName (slot 655).
// Strings: "OBJECT_LADY_GREY_STOLEN_NECKLACE" 0x012F0A78, "" 0x0122D70E, "BowerstonePosh" 0x012C6C6C,
//   "TEXT_QUEST_MAYORS_INVITATION_OBJECTIVE_06" 0x012F0FE4, "V_MayorsInvitation" 0x012C5008.
// Shape: the timer index lives in edi; the found test is one named bool whose possession-name temporary is built under
//   a construction flag (zeroed at entry); the timer's inline destructor is expanded at both exits.
// Layout: CScriptBase 0x40 bytes, interface pointer +0x40.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// Header port (HP1, 2026-11-29; R3 debt, T3 c31 0x00EBF1E0): the body is the shared in-class CheckForNecklaceAndQuit of
//   engine/CV_ParanoidWhispersScript.h (opt-in FABLE_RETAIL_PARANOID_CHECK_NECKLACE_PASS31, the text this row had on the header class; the
//   CTimer bodies are engine/CTimer.h's FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER inlines), so this object emits it as a pick-any
//   COMDAT like the Codex pass 31 includers (0x00D01630 and four more bandit-camp rows, EQ to this address), not a strong copy (the local
//   CQuestScriptBase / CCharString / CTimer bodies are gone). The opt-in set is the one those includers compile it under.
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
#define FABLE_RETAIL_PARANOID_CHECK_NECKLACE_PASS31
#include "engine/CV_ParanoidWhispersScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf88): takes the address of the header's inline member so this object emits it as a pick-any
//   COMDAT. Internal to this TU (hashed name), never called.
typedef void (NScript::CV_ParanoidWhispersScript::* TWhisperThread)();
TWhisperThread ReferenceStolenJewelWatch() { return &NScript::CV_ParanoidWhispersScript::CheckForNecklaceAndQuit; }
}
