// NScript::CQ_HangingTreeEvilScript::CQ_HangingTreeEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: script base and interface/data pair, ReasonForFailing, the four CScriptThing handles, the mission timer, CurrentLevel and three empty vectors
// Leaf: ??0CQ_HangingTreeEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D68F00, `ret 8`; stores the vtable 0x012D1F98.
// Identity: Ego_r.pdb and FableWin.pdb. The factory 0x00D6ED10 (`push 0D0h`) is registered at 0x00CD6694 under "S_QHTE" / "Q_HangingTreeEvil".
// Callees: CScriptBase::CScriptBase 0x00CB8110, CCharString() 0x0099E4B0, CBaseClass::CBaseClass 0x0099A2D0, pDSTGame->RegisterTimer (slot 87).
// Classes: all from the shared headers. The bodies of the CTimer and CScriptThing constructors, which retail expands here, follow the includes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CQ_HANGINGTREEEVIL_DTOR_DECL
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HangingTreeEvilScript.h"
extern CGameScriptInterfaceBase* pDSTGame;                                     // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CScriptThing::CScriptThing() { }

NScript::CQ_HangingTreeEvilScript::CQ_HangingTreeEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
