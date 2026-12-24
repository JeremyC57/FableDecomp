// NScript::CQ_OrchardFarmRaidScript::CCrateTeamManager::CCrateTeamManager() -- a crate-team manager: timer from the thing manager,
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// two null script things, then the six state counters and the member count cleared in the body
// (MaxTeamMembers and EnemyTeam are left uninitialised)
// Leaf: ??0CCrateTeamManager@CQ_OrchardFarmRaidScript@NScript@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDB360, length 94 bytes (+ int3 padding).
// Callees: the thing manager global @ 0x0143E8F8 vtable slot 87 (+0x15c, long: a new timer
// index), CBaseClass::CBaseClass @ 0x0099A2D0 (twice, the base of each CScriptThing member).
// PDB CCrateTeamManager (64 bytes): long StateCounter[6] +0x00, long MemberCount +0x18,
// CTimer TeamReinforcementsTimer +0x1c, long MaxTeamMembers +0x20, CScriptThing CrateDropPos +0x24,
// CScriptThing TeamCrateCarrier +0x30, CCrateTeamManager* EnemyTeam +0x3c.
// Shape: the timer member is constructed first (its value comes from the virtual call), then
// each CScriptThing inline: CBase(), the vtable 0x01238C8C (CScriptThing, rtti-vtables.tsv) and
// the two null counted-pointer words; the seven zero stores that follow the member constructors
// are constructor-body assignments (an init-list zero would be stored before the timer call and
// would claim the zero register first). The `mov [edi],vtable` after a `lea edi` is the member
// address kept in a register.
// Selection (C_CRATETEAM_1): the text is in engine/CQ_OrchardFarmRaidScript.h, inline as in retail (0x00DCC0C0 to 0x00DCC115 in 0x00DCC040 is this constructor, expanded in a loop over
//   the two managers; nothing in Fable.exe calls 0x00CDB360). So this home is pick-any, as the copy in every other unit that has it.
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
