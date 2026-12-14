// NScript::CQ_BowerstoneTownLifeIntroScript::CBowerstoneIntroGuard::Main() -- Bowerstone town-life intro guard: hold an alive filter over Me and take Me under scripted control (priority 4); unless the parent script already played the guard speech, take the hero too, cast both ("HERO", "Guard") in the "CS_BOWERSTONE_INTRO_TOWN" cut-scene inside a paused movie sequence with a fixed camera, add the law-and-order and pubs log-book tutorial entries and mark DoneGuardSpeech; finally release the guard from scripted control
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D246C0, 896 bytes; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy ctor 0x004ABE90 / dtor 0x004AA840 (CIsThingAlive filter vtable 0x012C32F0, inline dtor),
//   CEntityScriptBase::SetPredicate 0x00F35B10 / IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380 /
//   operator= 0x0099A3B0 / dtor 0x0099A430, scripted-thing handle (vtable 0x0127094C) IsValid 0x00CD23B9 / Release 0x00CD2770 /
//   out-of-line dtor 0x007E74D0, the handle's CCountedPointer operator= 0x008AB1E0, cast map (map<CCharString, handle>)
//   ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E, movie handle (vtable 0x01260EF4) PImp dtor 0x006E7AB0,
//   CCharString(const char*, long) 0x0099EBF0 / dtor 0x0099EAE0, RunCutsceneMacro 0x00CBFB7D (__fastcall),
//   AddLogbookTutorialEntry 0x00CBE9EE (__fastcall), operator delete 0x00BFE9BC; CGameScriptInterface slots 7 NewScriptFrame,
//   8 StartScriptingEntity, 70 GetHero, 370 StartMovieSequence, 371 FixMovieSequenceCamera, 379 PauseAllNonScriptedEntities.
//   Literals "HERO" 0x01255174, "Guard" 0x01266D4C, "" 0x0122D70E, "CS_BOWERSTONE_INTRO_TOWN" 0x012CB674,
//   "TEXT_QST_LOG_TOWNS_LAWANDORDER" 0x012CB654, "TEXT_QST_LOG_TOWNS_PUBS" 0x012CB63C.
// Layout: Ego_r.pdb CBowerstoneIntroGuard (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18;
//   CQ_BowerstoneTownLifeIntroScript::DoneGuardSpeech PDB +0x5d = retail +0x49 (script base 0x14 smaller, as the landed CQ_* rows).
// Shape: the inline-once destructor band (CBalvMarker::Main idiom): the guard handle's destructor is expanded only at the first
//   loop's return, out of line elsewhere, so all three handles and the cast map are destructor-less views destroyed by hand at every
//   exit; the movie handle's ctor must be __forceinline (VC7.1 otherwise calls it out of line); the handle's operator= is an
//   explicit __forceinline base-then-member copy (the implicit one is emitted out of line).
// Naming wave 35: identity reg 00d23e0d "BowerstoneIntroGuard" in 00d23dc0; Alloc 00d24210; vtable 012cb5c4 slot 1; PDB ?Main@CBowerstoneIntroGuard@CQ_BowerstoneTownLifeIntroScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBowerstoneIntroGuard::Main (wave3/labels_alloc.tsv); PDB ?Main@CBowerstoneIntroGuard@CQ_BowerstoneTownLifeIntroScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBowerstoneIntroGuard@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_BowerstoneTownLifeIntroScript moved into NScript); same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   PDB ?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@...@PAV?$map@VCCharString@@_N...@PAV?$map@VCCharString@@V1@...@_N4@Z
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00CBFB7D ?RunCutsceneMacro@@YIXABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@PAV?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@3@PAV?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@3@_N4@Z (was ?RunCutsceneMacro@@YIXABVCCharString@@AAUCCutsceneCastMap@@PAUCCutsceneFlagMap@@PAUCCutsceneArgMap@@_N4@Z)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00d246c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Main@CBowerstoneIntroGuard@CQ_BowerstoneTownLifeIntroScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3 /Og- /d2vol9
// Inline-budget: retain the expanded actor cleanup on the initial cancellation.
// The movie holds a counted pointer whose cleanup is called at +0x333.
// Inline-budget: depth 4 in the shared movie release lets the movie slot
// expand all 87 bytes. At 3 the slot is 46 bytes. The original compiler
// setting behind /Og- /d2vol9 is unknown.
#define FABLE_RETAIL_SCOPED_MOVIE_PASS33
#include "fable_assert.h"
#if defined(_MSC_VER) && !defined(_DEBUG)
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCRIPTED_HANDLE_ASSIGN_OWNER_PASS32
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#include "fable_compiler.h"
#include "engine/TRetVoid.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/fable_script_cutscene.h"
#include "engine/EScriptAIPriority.h"
void FABLE_FASTCALL AddLogbookTutorialEntry(const CCharString&);
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_BOWERSTONE_GUARD_MAIN_PASS33
#include "engine/CQ_BowerstoneTownLifeIntroScript.h"

// Fidelity: scaffolding, not retail. Retain the registered entity factory.
namespace {
typedef NScript::CQ_BowerstoneTownLifeIntroScript Quest;
typedef CCountedPointer<CEntityScriptBase> (FABLE_FASTCALL *Factory)(Quest&, CScriptDataBase*, const CScriptThing&);
Factory ReferenceBowerstoneIntroGuard() { return &Quest::CBowerstoneIntroGuard::Alloc; }
}
