// NScript::CV_TempleOfLightScript::CTOL_AcolyteGood::Init() -- register the parent script's WatchForAcolyteHit and WatchForAcolyteDeath callbacks, start the script timer from the quest globals, set the thing's flags, hand it over by value and clear the parent's flag at +0x5b
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Revisit: two-view-CScriptThing -- byte-exact, but models CScriptThing as two classes (inline and out-of-line copy/dtor) where retail had one; merge once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 29 (family sfbr): the thread class derives from the retail CSpawnedFuncBase (engine/CSpawnedFuncBase.h; Ego_r.pdb / FableWin.pdb
//   ??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z 0x00CDD450, implicit ??1CSpawnedFuncBase@@UAE@XZ 0x00CDD4C0). Was the invented
//   CScriptProcessBaseRuntime / CSpawnedFuncBaseRuntime pair (virtual ~CSpawnedFuncBaseRuntime, RuntimeHookCDD410 / CDD420).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EDC720, 601 bytes (+ int3 padding), plain `ret`. A twin of the landed
//   CAT_BanditContact::Init 0x00E6AAC0 (same strings 0x012E84F0 / 0x012E84BC; spawned-func vtable 0x012F3ECC, callbacks
//   0x00EDCB80 / 0x00EDC980), with the timer time at quest globals +0x7fc and a trailing `ParentClass->+0x5b = false`.
// Callees: as 0x00E6AAC0 (operator new 0x00BFEA1A, CCharString 0x0099EBF0 / ~ 0x0099EAE0, operator+ 0x0099F570,
//   CSpawnedFuncBase ctor 0x00CDD450, CScriptThing copy 0x004ABE90 / dtor 0x004AA840, the parent's Add 0x00CB7E50, the
//   timer service slot 89, game interface slots 360 / 844).
// Naming wave 35: identity reg 00edb1dc "TOL_AcolyteGood" in 00edb190; Alloc 00edc1d0; vtable 012f3e94 slot 2; PDB ?Init@CTOL_AcolyteGood@CV_TempleOfLightScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTOL_AcolyteGood::Init (wave3/labels_alloc.tsv); PDB ?Init@CTOL_AcolyteGood@CV_TempleOfLightScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init@CTOL_AcolyteGood@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own)); same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same retail CScriptThing view, using the native out-of-line copy constructor
//   for CSpawnedFunc1::Par1; the caller's by-value argument uses the inline copy above.
//   CSpawnedFuncBase: the retail model of engine/CSpawnedFuncBase.h (FABLE_RETAIL_SUSPENDABLE_PROCESS: : CSuspendableProcessMicrothread
//   : CASuspendableProcess : CBaseClassNonCopyable : CBaseClass, 0x34, vtable 0x012C2F9C; ctor 0x00CDD450, implicit dtor 0x00CDD4C0).
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: AcolyteTimerTime (read through a local inline GetAcolyteTimerTime(), now the member itself) -> TempleAcolytePrayerTimer (+0x7fc).
//   CTimer: the retail model from engine/CTimer.h (Ego_r.pdb CTimer {long TimerIndex}, 0x4; the setter is the retail
//   operator=(long), Ego_r 0x00CCE720). Bodies the row expands inline follow the include.
//   Retail expands CTimer::operator=(long) inline (Ego_r ??4CTimer@@QAEAAV0@J@Z): slot 89 SetTimer through 0x0143E8F8 (agentNF60: the argument,
//   the def member read through ecx, is evaluated before the body loads pDSTGame, as retail 0x00E6ACA6; was a direct SetTimer call over a
//   local GetAcolyteTimerTime() accessor).
//   Naming (NF570, 2026-12-01): the owner script is engine/CV_TempleOfLightScript.h (was a local one-member model), and the two
//   spawned callbacks take their PDB spellings from it: ?WatchForAcolyteHit@CV_TempleOfLightScript@NScript@@QAEXVCScriptThing@@@Z
//   0x00EDCB80 (was ?WatchForAcolyteHit_00edcb80@CScriptBase@@QAEXUCScriptThingRuntime@@@Z) and
//   ?WatchForAcolyteDeath@CV_TempleOfLightScript@NScript@@QAEXVCScriptThing@@@Z 0x00EDC980 (was
//   ?WatchForAcolyteDeath_00edc980@CScriptBase@@QAEXUCScriptThingRuntime@@@Z). Only their addresses are taken (a
//   single-inheritance member pointer, one word); the spawned-func model follows the header so its pointer type names the owner.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00edc720 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Init@CTOL_AcolyteGood@CV_TempleOfLightScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#define FABLE_RETAIL_CV_TEMPLEOFLIGHTSCRIPT_ACOLYTEGOOD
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
#include "engine/CV_TempleOfLightScript.h"
#include "engine/fable_script_def_global.h"
#include "engine/CSpawnedFunc1.h"
// Inline-budget: the stored copy is out of line while the by-value argument expands.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CV_TempleOfLightScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CV_TempleOfLightScript* pclass,
    void (NScript::CV_TempleOfLightScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing::~CScriptThing() {}

void NScript::CV_TempleOfLightScript::CTOL_AcolyteGood::Init()
{
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CV_TempleOfLightScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAcolyteHit"),
            0, &ParentClass, &CV_TempleOfLightScript::WatchForAcolyteHit, Me), CCharString(""));
    ParentClass.AddSpawnedFunction(
        new CSpawnedFunc1<CV_TempleOfLightScript, CScriptThing>(
            CCharString("ParentClass.") + CCharString("WatchForAcolyteDeath"),
            0, &ParentClass, &CV_TempleOfLightScript::WatchForAcolyteDeath, Me), CCharString(""));
    AcolytePrayerTimer = pGlobalScriptDef->TempleAcolytePrayerTimer;
    Game.SetThingHasInformation(Me, false, false, false);
    Game.SetIsPushableByHero(Me, false);
    ParentClass.AttackedByHero = false;
}
