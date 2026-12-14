// NScript::CV_ChapelOfEvilScript::CCOE_AcolyteEvil::Init() -- (really an Acolyte entity script's Init) register the parent script's WatchForAcolyteHit and WatchForAcolyteDeath callbacks, start the script timer from the quest globals, then set the thing's flags and hand it over by value
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 29 (family sfbr): the thread class derives from the retail CSpawnedFuncBase (engine/CSpawnedFuncBase.h; Ego_r.pdb / FableWin.pdb
//   ??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z 0x00CDD450, implicit ??1CSpawnedFuncBase@@UAE@XZ 0x00CDD4C0). Was the invented
//   CScriptProcessBaseRuntime / CSpawnedFuncBaseRuntime pair (virtual ~CSpawnedFuncBaseRuntime, RuntimeHookCDD410 / CDD420).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E6AAC0, length 586 bytes (vtable 0x012E8470; the manifest
//         "CCOE_AcolyteEvil::Init" label is propagated -- the callback strings are "WatchForAcolyteHit" 0x012E84F0 and
//         "WatchForAcolyteDeath" 0x012E84BC, spawned-func vtable 0x012E84D4, callbacks 0x00E6AF20 / 0x00E6AD20).
// Callees: operator new @ 0x00BFEA1A (0x48), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
//          operator+ @ 0x0099F570, CSpawnedFuncBase ctor @ 0x00CDD450, CScriptThing copy @ 0x004ABE90 / dtor
//          @ 0x004AA840, the parent quest's Add @ 0x00CB7E50; the timer service (global 0x0143E8F8) slot 89 (+0x164)
//          SetTimer(index, time) with the time read from the quest globals 0x0143E90C (+0x50c); the game interface
//          slots 360 (+0x5a0, SetThingFlags(thing, 0, 0, 0)) and 844 (+0xd30, the CScriptThing by value) as in the
//          landed CBriarRose::Init 0x00D9E9E0.
// Layout: the landed CCOE_AcolyteEvil::Init 0x00F09640 model (GSI +4, Thing +8, ParentClass +0x14) plus a CTimer at
//         +0x1c.
// Shape: the two nested new-expressions are the landed 0x00F09640 body; the by-value CScriptThing in the last call is
//         built by an inline ctor of a CBaseClass-derived view (base vtable 0x01231710 then 0x01238C8C).
// Naming wave 35: identity reg 00e6943c "COE_AcolyteEvil" in 00e693f0; Alloc 00e6a500; vtable 012e8468 slot 2; PDB ?Init@CCOE_AcolyteEvil@CV_ChapelOfEvilScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); replaces CAT_BanditContact::Init: current name also held by 00f09640; CAT_BanditContact::Init is at 00f09640 (its own vtable slot) (wave3/labels_alloc.tsv); PDB ?Init@CCOE_AcolyteEvil@CV_ChapelOfEvilScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CAT_BanditContact@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own); class CAT_BanditContact renamed CCOE_AcolyteEvil); same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same retail CScriptThing view, using the native out-of-line copy constructor
//   for CSpawnedFunc1::Par1; the caller's by-value argument uses the inline copy above.
//   CSpawnedFuncBase: the retail model of engine/CSpawnedFuncBase.h (FABLE_RETAIL_SUSPENDABLE_PROCESS: : CSuspendableProcessMicrothread
//   : CASuspendableProcess : CBaseClassNonCopyable : CBaseClass, 0x34, vtable 0x012C2F9C; ctor 0x00CDD450, implicit dtor 0x00CDD4C0).
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: AcolyteTimerTime (read through a local inline GetAcolyteTimerTime(), now the member itself) -> ChapelAcolytePrayerTimer (+0x50c).
//   CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
//   Retail expands CTimer::operator=(long) inline (Ego_r ??4CTimer@@QAEAAV0@J@Z): slot 89 SetTimer through 0x0143E8F8 (agentNF60: the argument,
//   the def member read through ecx, is evaluated before the body loads pDSTGame, as retail 0x00E6ACA6; was a direct SetTimer call over a
//   local GetAcolyteTimerTime() accessor).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e6aac0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Init@CCOE_AcolyteEvil@CV_ChapelOfEvilScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#define FABLE_RETAIL_CV_CHAPELOFEVILSCRIPT_ACOLYTEEVIL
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
#include "engine/CV_ChapelOfEvilScript.h"
#include "engine/fable_script_def_global.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CV_ChapelOfEvilScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CV_ChapelOfEvilScript* pclass,
    void (NScript::CV_ChapelOfEvilScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CV_ChapelOfEvilScript::CCOE_AcolyteEvil::Init()
{
    ParentClass->AddSpawnedFunction(
        new CSpawnedFunc1<CV_ChapelOfEvilScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAcolyteHit"),
            0, ParentClass, &CV_ChapelOfEvilScript::WatchForAcolyteHit, Me), CCharString(""));
    ParentClass->AddSpawnedFunction(
        new CSpawnedFunc1<CV_ChapelOfEvilScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAcolyteDeath"),
            0, ParentClass, &CV_ChapelOfEvilScript::WatchForAcolyteDeath, Me), CCharString(""));
    AcolytePrayerTimer = pGlobalScriptDef->ChapelAcolytePrayerTimer;
    Game.SetThingHasInformation(Me, false, false, false);
    Game.SetIsPushableByHero(Me, false);
}
