// NScript::CV_IntroductionToTrophiesScript::CBriarRose::Init() -- the trophies-introduction Briar Rose: spawn the parent script's WatchForAttack thread on her, give her a quest-information marker, sheathe her weapons, make her the loud Briar Rose opinion source, unkillable, not pushable by the hero, and put the quest-vignette orb on the minimap
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 29 (family sfbr): the thread class derives from the retail CSpawnedFuncBase (engine/CSpawnedFuncBase.h; Ego_r.pdb / FableWin.pdb
//   ??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z 0x00CDD450, implicit ??1CSpawnedFuncBase@@UAE@XZ 0x00CDD4C0). Was the invented
//   CScriptProcessBaseRuntime / CSpawnedFuncBaseRuntime pair (virtual ~CSpawnedFuncBaseRuntime, RuntimeHookCDD410 / CDD420).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E9DAC0, 441 bytes (448 with padding), plain `ret`.
// Identity: Ego_r.pdb CBriarRose (32 bytes) whose ParentClass is CV_IntroductionToTrophiesScript; the spawned callback
//   0x00E9DC80 is catalogued CV_IntroductionToTrophiesScript::WatchForAttack.
// Callees: operator new 0x00BFEA1A (0x48 bytes), CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   operator+ 0x0099F570 (__fastcall), CSpawnedFuncBase ctor 0x00CDD450, CScriptThing copy ctor 0x004ABE90 / dtor
//   0x004AA840, CScriptBase::AddSpawnedFunction 0x00CB7E50; CGameScriptInterface slots (cgsi_slots_aligned.tsv):
//   MiniMapAddMarker 350 (+0x578), SetThingHasInformation 360 (+0x5a0), EntitySheatheWeapons 506 (+0x7e8),
//   EntitySetAsKillable 517 (+0x814), EntitySetAsOpinionSource 622 (+0x9b8), SetIsPushableByHero 844 (+0xd30, CScriptThing
//   by value: inline CBaseClass vtable 0x01231710 then CScriptThing 0x01238C8C, as the landed CMurderTwistSheriff::Init).
// Strings: "ParentClass." 0x012C9934, "WatchForAttack" 0x012E33F8, "" 0x0122D70E, "OPINION_SOURCE_BRIAR_ROSE_LOUD"
//   0x012ED698, "HUD_ORB_QUEST_VIGNETTE" 0x01258A64. CSpawnedFunc1 vtable 0x012ED6B8.
// Shape: the spawn block is the landed CQ_HobbeToothWhisper::Init (0x00D9D4F0) model; each string argument is a named
//   local in its own block (the interface is read after the string is built).
// Naming wave 35: identity reg 00e9c4fc "BriarRose" in 00e9c4b0; Alloc 00e9d9d0; vtable 012ed67c slot 2; PDB ?Init@CBriarRose@CV_IntroductionToTrophiesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified NScript::CBriarRose::Init (wave3/labels_alloc.tsv); PDB ?Init@CBriarRose@CV_IntroductionToTrophiesScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CBriarRose@NScript@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (base CEntityScriptBase made polymorphic); NScript-level CBriarRose nested into CV_IntroductionToTrophiesScript); same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same retail CScriptThing view, using the native out-of-line copy constructor
//   for CSpawnedFunc1::Par1; the caller's by-value argument uses the inline copy above.
//   CSpawnedFuncBase: the retail model of engine/CSpawnedFuncBase.h (FABLE_RETAIL_SUSPENDABLE_PROCESS: : CSuspendableProcessMicrothread
//   : CASuspendableProcess : CBaseClassNonCopyable : CBaseClass, 0x34, vtable 0x012C2F9C; ctor 0x00CDD450, implicit dtor 0x00CDD4C0).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e9dac0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Init@CBriarRose@CV_IntroductionToTrophiesScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CV_IntroductionToTrophiesScript.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CV_IntroductionToTrophiesScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CV_IntroductionToTrophiesScript* pclass,
    void (NScript::CV_IntroductionToTrophiesScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CV_IntroductionToTrophiesScript::CBriarRose::Init()
{
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CV_IntroductionToTrophiesScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAttack"),
            0, &ParentClass, &CV_IntroductionToTrophiesScript::WatchForAttack, Me), CCharString(""));
    Game.SetThingHasInformation(Me, false, true, false);
    Game.EntitySheatheWeapons(Me, false);
    Game.EntitySetAsOpinionSource(Me, "OPINION_SOURCE_BRIAR_ROSE_LOUD");
    Game.EntitySetAsKillable(Me, false, true);
    Game.SetIsPushableByHero(Me, false);
    Game.MiniMapAddMarker(Me, "HUD_ORB_QUEST_VIGNETTE");
}
