// NScript::CExpression_FollowScript::Main() -- the Expression_Follow script: guard the thread on the hero being conscious, take the hero under scripted control, open a movie sequence, fade the screen out, spawn the FollowThread thread, reset the camera and fade back in
// Leaf: ?Main@CExpression_FollowScript@NScript@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEA020, 543 bytes, thiscall, plain `ret`.
// Identity (proven): slot 2 (Main) of the RTTI-less level-script vtable 0x012F55B8 [dtor 0x00EEA410, RegisterMain 0x00EE9F80 (landed
//   NScript::CExpression_FollowScript::RegisterMain, whose "Main" thread is the slot-2 vcall), Main 0x00EEA020, Init 0x00EE9F70,
//   OnPersist 0x00CBD4E0 (CScriptBase's)], referenced only from that slot (0x012F55C0); Ego_r.pdb
//   ?Main@CExpression_FollowScript@NScript@@UAEXXZ. The spawned thread 0x00EEA240 is ?FollowThread@CExpression_FollowScript@NScript@@QAEXXZ
//   (Ego_r name set; its "FollowThread" literal 0x012F55E8 sits at the spawn site). Catalog label sub_00eea020.
// Callees: CScriptBase::SetPredicate 0x00CB7920 / IsActiveThreadTerminating 0x00CB7940 / AddSpawnedFunction 0x00CB7E50, CScriptThing
//   copy 0x004ABE90 / dtor 0x004AA840 (the CIsThingConscious temporary), CBaseObject ctor / dtor 0x0099A380 / 0x0099A430,
//   ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0 (out of line here), CCountedPointer<CScriptGameResourceObjectMovieBase>
//   dtor 0x006E7AB0, CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, operator new 0x00BFEA1A (0x3C), CSpawnedFuncBase
//   ctor 0x00CDD450; vtables CIsThingConscious 0x012C2FE8, CSpawnedFunc<CExpression_FollowScript> 0x012F55CC; CGameScriptInterfaceBase
//   slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 370 StartMovieSequence, 373 FadeScreenOut, 374 FadeScreenIn,
//   376 Pause, 416 CameraDefault.
// Literals: "" 0x0122D70E (movie sequence and region name), "FollowThread" 0x012F55E8; floats 0.5f, 0.5f, 1.0f, 1.0f (immediates).
// Layout: engine/CExpression_FollowScript.h (base CLevelScriptNoMasterBase, Game +0x40; Ego_r.pdb gives the class no members of its own).
// Re-port (agent DEF65, run mainsa; PRIORITY beh71): the row-local class on CLevelScriptBase<CQ_SunnyvaleMasterData> replaced by the shared
//   engine/CExpression_FollowScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb); the local CCharString,
//   CRGBColour, CScriptGameResourceObject* models replaced by fable_string.h, engine/CRGBColour.h, engine/CScriptGameResourceObjectScriptedThingBase.h
//   (its destructor 0x007E74D0 is called here, and expanded in the deleting destructor 0x007E7520) and
//   engine/CScriptGameResourceObjectMovieBase.h (the PImp release 0x006E7AB0 declared only: FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50). Same bytes.
// Source-level spawn helper of the landed quest rows (TalentlessBard Main 0x00ED7830, EscortTrader DoMission 0x00E1F0C0), here a file-local
//   forced-inline function (the shared class has no such member); no symbol: retail allocates the thread first and builds the region-name
//   temporary after it, while both temporaries live to the end of the statement.
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY   // ??1CSpawnedFuncBase calls 0x00CDD4F0 as its home 0x00CDD4C0
#include "fable_compiler.h"
#include "fable_string.h"
void* __cdecl operator new(unsigned int bytes);         // 0x00BFEA1A (MSVCR71)
void operator delete(void* block);                      // 0x00BFE9BC
#include "engine/CCountedPointer.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CPredicateBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"                         // vtable per instantiation; ctor inline, slot 4 SuspendableProcess
#include "engine/CIsThingConscious.h"                 // vtable 0x012C2FE8: operator() / Clone / ~ (slots 0-2)
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CExpression_FollowScript.h"
namespace NScript {
inline CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }   // inline here (retail expands it)
inline CIsThingConscious::~CIsThingConscious() { }      // inline here; out of line 0x00EF7AB0
static FABLE_FORCEINLINE void SpawnFunction(CScriptBase* script, CSpawnedFuncBase* func, const char* regionName = "") { script->AddSpawnedFunction(func, CCharString(regionName)); }

void CExpression_FollowScript::Main()
{
    SetPredicate(CIsThingConscious(Game->GetHero()));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase hero;
    while (!Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectMovieBase movie;
    Game->StartMovieSequence("", movie);
    Game->FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0, 255));
    Game->Pause(1.0f);
    SpawnFunction(this, new CSpawnedFunc<CExpression_FollowScript>("FollowThread", 0, this, &CExpression_FollowScript::FollowThread));
    Game->CameraDefault();
    Game->Pause(1.0f);
    Game->FadeScreenIn();
}
}   // namespace NScript