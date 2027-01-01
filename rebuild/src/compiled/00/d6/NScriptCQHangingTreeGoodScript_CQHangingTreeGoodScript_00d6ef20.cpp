// NScript::CQ_HangingTreeGoodScript::CQ_HangingTreeGoodScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: script base, data/interface pair, vtable 0x012D260C, four empty CScriptThing handles, two empty strings and five empty vectors
// Leaf: ??0CQ_HangingTreeGoodScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D6EF20, length 246 bytes, `ret 8`.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CBaseClass::CBaseClass @ 0x0099A2D0 (the CScriptThing root, x4; CScriptThing
// vtable 0x01238C8C), CCharString::CCharString() @ 0x0099E4B0 (x2).
// Layout: Ego_r.pdb CQ_HangingTreeGoodScript - 0x14 (retail STLport vectors are 12 bytes): bools +0x48..+0x59,
// HTG_State +0x5c, CurrentWayPoint +0x60, CurrentGuards +0x64, Leader +0x68, Prisoner +0x74, PartySpawnPoint +0x80,
// ActiveWayPoint +0x8c, CurrentLevel +0x98, ReasonForFailing +0x9c, CurrentEnemyVector +0xa0, CurrentGuardVector
// +0xac, RegionsWhereSpawned +0xb8, AreasSpawnedIn +0xc4, GuardsHealthVector +0xd0 (0xdc bytes).
// Unit: as in the original the constructor has an empty body and the class declares no destructor; the compiler writes ~CQ_HangingTreeGoodScript 0x00D782E0 and the
//   scalar deleting destructor 0x00D782C0 beside the class table. Classes and members from the shared headers.
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_IMPLICIT_DTOR
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
inline CScriptThing::~CScriptThing() { }
#include "engine/CQ_HangingTreeGoodScript.h"
NScript::CQ_HangingTreeGoodScript::CQ_HangingTreeGoodScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
