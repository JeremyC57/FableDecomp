// NScript::CV_SwordInTheStoneScript::CV_SwordInTheStoneScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, data/interface pair, own vtable, two empty CScriptThing members (CrowdMemberPullingCurrent/Null) and the CrowdSwordTimer registered with the global script interface
// Leaf: ??0CV_SwordInTheStoneScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ED4AA0, length 101 bytes (padded to 112), `ret 8`.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CBase::CBase @ 0x0099A2D0 (each CScriptThing's base, x2),
// pDSTGame (0x0143E8F8) slot 87 (+0x15c, RegisterTimer) for the CTimer member.
// Vtable 0x012F301C. Layout (retail = PDB - 0x14): SwordRemovalAttemptCount +0x48, the bools +0x4c..+0x53,
// HeroStrength* +0x54..+0x5c, StatsInitialised +0x60, AttackedByHero +0x61, CrowdMemberPullingCurrent +0x64,
// CrowdMemberPullingNull +0x70 (CScriptThing, vtable 0x01238C8C, 12 bytes), CrowdSwordTimer +0x7c.
// Unit: as in the original the constructor has an empty body and the class declares no destructor; the compiler writes ~CV_SwordInTheStoneScript 0x00ED7640 and the
//   scalar deleting destructor 0x00ED7620 beside the class table. Classes and members from the shared headers.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CV_SWORDINTHESTONESCRIPT_ALLOC_DECLS
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
inline CScriptThing::~CScriptThing() { }
#include "engine/CV_SwordInTheStoneScript.h"
NScript::CV_SwordInTheStoneScript::CV_SwordInTheStoneScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
