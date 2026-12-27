// NScript::CV_BodyGuardScript::CBodyGuard::CBodyGuard(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me) -- a henchman's entity script: entity-script base over the quest's interface and Me, the parent, the anger and attacked-by-summoners timers, and the master data last
// Leaf: ??0CBodyGuard@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E5DDE0, 90 bytes, thiscall, `ret 0Ch`, returns this.
// Identity (proven): stores the CBodyGuard entity vtable 0x012E701C (site 0x00E5DE01), whose slot 5 is the landed
//   CBodyGuard::OnPredicateFail 0x00E5FB80 (hand508); only caller the "BodyGuard" binding's Alloc 0x00E5DD60
//   (call 0x00E5DD81). FableWin.pdb ??0CBodyGuard@CV_BodyGuardScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z.
//   Label correction: the manifest row "CDarkwoodTrader::CDarkwoodTrader" is propagated.
// Callees: CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90, pDSTGame (0x0143E8F8)->RegisterTimer
//   (slot 87, +0x15C) for each CTimer.
// Layout: Ego_r.pdb CBodyGuard (60 bytes, entity scripts keep their PDB offsets): CEntityScriptBase {vptr 0x012C3224,
//   Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18, HenchManType +0x1c, BrainState +0x20, CurrentHealthState +0x24,
//   PreviousHealthState +0x28, FreakedOut +0x2c (all uninitialised), AngerTimer +0x30, AttackedBySummonersTimer +0x34,
//   MyHealthBarID +0x38.
// Shape: the landed CFisticuffsMember constructor 0x00E83920 model (Game a plain base initialiser stored before the base
//   vtable, the derived vtable before ParentClass, the timers, PMasterData a body assignment stored last).
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_BODYGUARDSCRIPT_CBODYGUARD_MAIN
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CV_BodyGuardScript.h"
extern CGameScriptInterfaceBase* pDSTGame;               // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }

NScript::CV_BodyGuardScript::CBodyGuard::CBodyGuard(CV_BodyGuardScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
