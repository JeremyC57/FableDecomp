// NScript::CQ_OrchardFarmRaidScript::CCrateTeamManager::~CCrateTeamManager() -- destroy the two CScriptThing members (release their counted PImp, CBaseClass::~CBaseClass) and give the reinforcements timer back to the thing manager
// Leaf: ??1CCrateTeamManager@CQ_OrchardFarmRaidScript@NScript@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDB3C0, 141 bytes.
// Callees: CBaseClass::~CBaseClass 0x0099A2E0 (twice), operator delete 0x00BFE9BC, the thing manager global
//          @ 0x0143E8F8 vtable slot 88 (+0x160, release a timer index).
//
// Shape: the landed constructor (0x00CDB360) model: PDB CCrateTeamManager (64 bytes) with
// TeamReinforcementsTimer (CTimer) +0x1c, CrateDropPos +0x24 and TeamCrateCarrier +0x30 (CScriptThing,
// vtable 0x01238C8C). The class itself is not polymorphic (no vtable store); its compiler-made destructor runs
// the member destructors in reverse order: each CScriptThing's inline destructor stores its vtable,
// releases PImp (the `--count; if (count == 0)` re-read form, then both words nulled) and calls the
// out-of-line CBase destructor; the CTimer destructor hands its index back through slot 88. One zero
// register (ebx) serves both releases.
// Selection (C_CRATETEAM_1): the compiler makes this destructor in Ego_r and FableWin, so the class has no destructor line here and the compiler makes it, pick-any, as in every other unit.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CRATETEAMMANAGER_INLINE
#include "engine/CQ_OrchardFarmRaidScript.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
// The members are constructed and destroyed in place, as in retail.
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
// Fidelity: scaffolding, not retail. The first helper has the compiler make the destructor with its members expanded; the calls of the second, which may not be expanded, make this
//   unit emit the constructor and the destructor (one of them is the graded leaf). Never called.
namespace {
void ExpandCrateTeamManager()
{
    NScript::CQ_OrchardFarmRaidScript::CCrateTeamManager manager;
}
#pragma inline_depth(0)
void MakeCrateTeamManager()
{
    NScript::CQ_OrchardFarmRaidScript::CCrateTeamManager manager;
}
#pragma inline_depth()
}
