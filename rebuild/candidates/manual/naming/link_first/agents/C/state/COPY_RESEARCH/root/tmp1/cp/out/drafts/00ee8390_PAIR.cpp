// NScript::CCS_OakValeRevisitedScript::OakVale() -- Oakvale-revisited cut-scene body: spawn the OakValeFire thread, teleport the hero to OV_HERO_START_MARKER, play CS_OAKVALE_REVISITED (hero cast, OakValeFlag flags) inside a paused movie sequence, remove the fires, deactivate CS_OakValeRevisited and remove every live "Fence"
// Revisit: inline-depth -- byte-exact through the FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 opt-in (forceinline resize(n) with a #pragma inline_depth(1) region in fable_containers.h); redo if a pragma-free form turns up (docs/pipeline/INLINE_DEPTH_REVISIT.md)
// Grade: RELOCATION_MATCH (1240 bytes)
// Leaf: ?OakVale@CCS_OakValeRevisitedScript@NScript@@QAEXXZ
// Pick-any: unreferenced shared-header NEQ copies, existing debt shared with the landed cutscene rows: ~CScriptGameResourceObjectMovieBase 0x006E7B80,
//   _Rb_tree::clear 0x00CD3699, CCountedPointer<STB>::ReleaseData 0x007E70E0, __copy<CScriptThing*> 0x008AC2A0, ~CSpawnedFuncBase 0x00CDD4C0;
//   plus an unbound select-any vector<CScriptThing>::resize(n) copy (no landed owner). No leaf-referenced NEQ.
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE8390, 1240 bytes, thiscall, plain ret, no EH frame. Literals "OakValeFire" 0x012F5428,
//   "" 0x0122D70E, "OV_HERO_START_MARKER" 0x012F5410, "Hero" 0x012C4570, "CS_OAKVALE_REVISITED" 0x012F53F8,
//   "CS_OakValeRevisited" 0x012C5928, "Fence" 0x012F53F0.
// Identity: ?OakVale@CCS_OakValeRevisitedScript@NScript@@QAEXXZ is in Ego_r.pdb (0x00F61460) and FableWin.pdb (0x03AD51D0); retail ctor
//   0x00EE8100, RegisterMain 0x00EE8210, Main 0x00EE82D0 (its only caller, tail call), OakValeFire 0x00EE8870 (landed; spawned here
//   through its member pointer), so this body is OakVale; the Lua port OakValeRevisited.lua OakVale() has the same statements.
//   The catalog name DoMission_OakValeRevisited is wrong.
// Layout: shared engine/CCS_OakValeRevisitedScript.h (Ego_r - 0x14): Game +0x40, FirePoint +0x48, Fires +0x54, OakValeFlag +0x60.
// Shape: retail expands vector<CScriptThing>::resize(size_type) (CScriptThing() 0x006E7B40, resize(n, const T&) 0x00D34AC0 called,
//   ~CScriptThing 0x004AA840 called) while the GetThingWithScriptName temporary's ~CScriptThing is expanded. The existing
//   FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 opt-in (FABLE_FORCEINLINE resize(n) with #pragma inline_depth(1) inside, the same
//   "expand the wrapper, call the value overload and the dtor" shape as 0x00625160) gives it; the inline empty ~CScriptThing is
//   FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31, the expanded handle assignment FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN.
#define FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCS_OAKVALEREVISITEDSCRIPT_OAKVALEFLAG_MAP
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST,SCRIPT_AI_PRIORITY_LOW,SCRIPT_AI_PRIORITY_MEDIUM,SCRIPT_AI_PRIORITY_HIGH,SCRIPT_AI_PRIORITY_HIGHEST };
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY   // ??1CSpawnedFuncBase calls 0x00CDD4F0 as its home 0x00CDD4C0
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CCS_OakValeRevisitedScript.h"
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
inline void NScript::CCS_OakValeRevisitedScript::OakVale()
{
    AddSpawnedFunction(new CSpawnedFunc<CCS_OakValeRevisitedScript>("OakValeFire", 0, this, &NScript::CCS_OakValeRevisitedScript::OakValeFire), CCharString(""));
    Game->EntityTeleportToThing(Game->GetHero(), Game->GetThingWithScriptName("OV_HERO_START_MARKER"), false);
    {
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities pause(*Game);
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> cast;
        Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
        cast["Hero"] = seh_hero;
        RunCutsceneMacro("CS_OAKVALE_REVISITED", cast, &OakValeFlag, 0, false, true);
    }
    Fires.resize(FirePoint.size());
    for (unsigned long i = 0; i < Fires.size(); ++i) {
        if (IsActiveThreadTerminating()) return;
        Game->RemoveThing(Fires[i], false, true);
    }
    if (IsActiveThreadTerminating()) return;
    Game->DeactivateQuestLater("CS_OakValeRevisited", 0);
    std::vector<CScriptThing> fences;
    Game->GetAllThingsWithScriptName("Fence", fences);
    for (unsigned long j = 0; j < fences.size(); ++j) {
        if (fences[j].IsAlive())
            Game->RemoveThing(fences[j], false, true);
    }
}

// Fidelity: scaffolding, not retail. OakVale is an inline function of its class (FableWin.pdb: a line of a header); this helper names it, so that the compiler writes it.
namespace {
typedef void (NScript::CCS_OakValeRevisitedScript::*Method)();
Method GetMethod() { return &NScript::CCS_OakValeRevisitedScript::OakVale; }
}
