// NScript::CQ_HeroSoulsBriarScript::~CQ_HeroSoulsBriarScript() -- the implicit destructor: the two timers (deregistered), the map csargs and the handle seh_BriarRose in reverse order, then ~CScriptBase
// Leaf: ??1CQ_HeroSoulsBriarScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D83350, 165 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510. It stores no class table of its own: the destructor is the compiler's.
// Identity: Ego_r.pdb and FableWin.pdb; its caller 0x00D83330 is slot 0 of the class table 0x012D41BC, which only the constructor 0x00D80C30 stores.
// Callees: DeregisterTimer (slot 88 of pDSTGame 0x0143E8F8), _Rb_tree::_M_erase 0x009AA830, free 0x00BFEA14, operator delete 0x00BFE9BC, ~CBaseObject 0x0099A430, ~CScriptBase 0x00CBD510.
// Classes: all from the shared headers.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HeroSoulsBriarScript.h"
extern CGameScriptInterfaceBase* pDSTGame;                                     // 0x0143E8F8
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }

// Fidelity: scaffolding, not retail: never called. The direct call makes VC7.1 emit the implicit destructor.
namespace {
void DestroyDirectly(NScript::CQ_HeroSoulsBriarScript* script)
{
    script->NScript::CQ_HeroSoulsBriarScript::~CQ_HeroSoulsBriarScript();
}
}
