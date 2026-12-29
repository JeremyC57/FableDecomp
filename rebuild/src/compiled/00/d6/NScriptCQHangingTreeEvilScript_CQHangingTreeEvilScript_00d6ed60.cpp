// NScript::CQ_HangingTreeEvilScript::~CQ_HangingTreeEvilScript() -- the implicit destructor: the three vectors, CurrentLevel, MissionTimer (deregistered), the four CScriptThing handles and ReasonForFailing in reverse order, then ~CScriptBase
// Leaf: ??1CQ_HangingTreeEvilScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D6ED60, 446 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510. It stores no class table of its own: the destructor is the compiler's.
// Identity: Ego_r.pdb and FableWin.pdb; its caller 0x00D6ED40 is slot 0 of the class table 0x012D1F98, which only the constructor 0x00D68F00 stores.
// Callees: ~CCharString 0x0099EAE0, the elements' deleting destructor (slot 0, flags 0), free 0x00BFEA14, DeregisterTimer (slot 88 of pDSTGame 0x0143E8F8), operator delete 0x00BFE9BC,
//   ~CBaseClass 0x0099A2E0, ~CScriptBase 0x00CBD510.
// Classes: all from the shared headers.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HangingTreeEvilScript.h"
extern CGameScriptInterfaceBase* pDSTGame;                                     // 0x0143E8F8
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }

// Fidelity: scaffolding, not retail: never called. The direct call makes VC7.1 emit the implicit destructor.
namespace {
void DestroyDirectly(NScript::CQ_HangingTreeEvilScript* script)
{
    script->NScript::CQ_HangingTreeEvilScript::~CQ_HangingTreeEvilScript();
}
}
