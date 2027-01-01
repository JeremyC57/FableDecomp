// NScript::CQ_ArenaScript::CQ_ArenaScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: script base, interface/owner pair, vtable 0x012C7798, twenty empty crowd-loop tags, an empty Rounds vector, two empty CScriptThing members and a registered crowd timer
// Leaf: ??0CQ_ArenaScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CFA660, length 149 bytes, `ret 8`.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CCharString::CCharString() @ 0x0099E4B0 (20 times, inline counted
// loop), CBaseClass::CBaseClass @ 0x0099A2D0 (the CScriptThing root, twice; CScriptThing vtable 0x01238C8C), and
// CGameScriptInterface::RegisterTimer (slot 87, +0x15c) through the interface global @ 0x0143E8F8.
// Layout: Ego_r.pdb CQ_ArenaScript - 0x14, and a further -4 after the Rounds vector (retail STLport vectors are 12
// bytes): CrowdLoopTags (CCharString[4][5]) +0x48, Rounds +0x98, CellsVillage +0xc0, GlobalCrowdTimer +0x100,
// Whisper +0x108.
// Unit: as in the original the constructor has an empty body and the class declares no destructor; the compiler writes ~CQ_ArenaScript 0x00CFAC40 and the
//   scalar deleting destructor 0x00CFAC20 beside the class table. Classes and members from the shared headers.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_ARENASCRIPT_ALLOC_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;          // 0x0143E8F8
#include "engine/CTimer.h"
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
inline CScriptThing::~CScriptThing() { }
#include "engine/CArenaRoundDef.h"
#include "engine/CQ_ArenaScript.h"
NScript::CQ_ArenaScript::CQ_ArenaScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
