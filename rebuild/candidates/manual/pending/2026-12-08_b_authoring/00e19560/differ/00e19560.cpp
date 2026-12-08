// NScript::CQ_WhiteBalverineWWScript::SpawnBalverines() -- the white balverine's three health rounds: make it 250 strong, then each time its health drops another quarter spawn 1, 2, 3 soldier balverines at MK_WBW_FIRSTSPAWN (or MK_WBW_FIRSTSPAWNB when the hero stands within 10 units of the first marker) and set them on the hero; the white balverine howls in a short cut-scene, and on the first round a soldier plays CS_WBW_FIRSTSPAWN / CS_WBW_FIRSTSPAWNB
// Grade: DIFFER(2126v2078) 6 hunks /d2inlT64 -- B12A run 18 R1 form; residue = three zero stores at [esp+9Ch]/[A4h]/[A8h] (0x00E199C8), retail's ~CScriptThing pad (vtable 0x01238C8C at [esp+14h]) and slot-0x5EC block kept out of line with jmp back, epilogue duplicated where retail jumps to the shared tail.
// Inline-budget: per-row /d2inlT64 (smallest T, traced, that calls the cast map ctor+dtor and expands ~CScriptThing at retail's three sites).
// Inferred: SpawnBalverines is the in-class body of engine/CQ_WhiteBalverineWWScript.h (FABLE_RETAIL_CQ_WHITEBALVERINEWWSCRIPT_SPAWNBALVERINES_INLINE;
//   FableWin.pdb register_scripts.obj `marked inline`, EXTRA_RULES 2026-11-27 R1).
// Leaf: ?SpawnBalverines@CQ_WhiteBalverineWWScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E19560, 2078 bytes, thiscall, plain `ret`, frame 0xe4. Ego_r.pdb ?SpawnBalverines@CQ_WhiteBalverineWWScript@NScript@@QAEXXZ.
// Shape: `for (long round = 1; round <= 3; )` with ++round before threshold -= quarter (retail's slot order: bools 0x12/0x13, spawn_marker
//   0x14, threshold 0x20, round 0x24; the do-while / threshold-first forms swap them); use_marker_b declared before first_spawn_done (retail
//   stores 0x13 first); a row-local `inline CScriptThing::~CScriptThing() { }` (the documented CScriptThing.h form) expands the in-for
//   balverine dtor and the two for-loop exits as retail does (without it every site is a call: 1929 bytes, md464).
// Callees (bindings checked: none bound elsewhere): IsActiveThreadTerminating 0x00CB7940, IsDistanceBetweenThingsUnder 0x00CBE2FF,
//   CScriptThing operator= 0x008AB980 / ~ 0x004AA840, CBaseObject 0x0099A380 / ~ 0x0099A430, CBaseClass::~CBaseClass 0x0099A2E0, ScriptedThingBase
//   ctor 0x007E72A0 / dtor 0x007E74D0 / operator= 0x008ABD10 / PlayAnimation 0x007E73D0 / IsPerformingScriptTask 0x007E7450 / IsValid 0x00CD23B9 /
//   Release 0x00CD2770, MovieBase ctor 0x006E7B60 / dtor 0x006E7B80 / PImp dtor 0x006E7AB0, cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 /
//   operator[] 0x00CD3D2E, RunCutsceneMacro 0x00CBFB7D, CCharString 0x0099EBF0 / ~ 0x0099EAE0, __ftol2 0x00BFEA70, operator delete 0x00BFE9BC;
//   NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations 0x01375748 (established spelling; the probe's g_ScriptAnimFlag dropped).
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31
#define FABLE_RETAIL_CQ_WHITEBALVERINEWWSCRIPT_SPAWNBALVERINES_INLINE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CScriptGameResourceObjectMovieBase;
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/C3DVector.h"
#include "engine/fable_script_cutscene.h"
#include "engine/fable_script_distance.h"
#include "stlport/fable_map.h"
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_LOWEST=0, SCRIPT_AI_PRIORITY_LOW=1, SCRIPT_AI_PRIORITY_MEDIUM=2, SCRIPT_AI_PRIORITY_HIGH=3, SCRIPT_AI_PRIORITY_HIGHEST=4 };
#include "engine/fable_script_animation_defaults.h"   // NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations 0x01375748
#include "engine/CQ_WhiteBalverineWWScript.h"

// Fidelity: scaffolding, not retail (coordinator decision pending): take the in-class SpawnBalverines' own address so this one-row TU
// emits it, as retail's inline Main does with &SpawnBalverines for its CSpawnedFunc. Materialises no callee.
namespace {
typedef void (NScript::CQ_WhiteBalverineWWScript::*SpawnMethod)();
SpawnMethod GetSpawnBalverines() { return &NScript::CQ_WhiteBalverineWWScript::SpawnBalverines; }
}
