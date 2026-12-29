// NScript::CQ_HeroSoulsBriarScript::CQ_HeroSoulsBriarScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script constructor: script base and interface/data pair, the empty Briar Rose handle, the empty cut-scene argument map and the two imposter timers
// Leaf: ??0CQ_HeroSoulsBriarScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D80C30, length 135 bytes (padded to 144), `ret 8`; stores the vtable 0x012D41BC.
// Identity: Ego_r.pdb and FableWin.pdb.
// Callees: CScriptBase::CScriptBase 0x00CB8110, CBaseObject::CBaseObject 0x0099A380 (the handle's base), malloc 0x00BFEA0E (the map's 0x18-byte header),
//   pDSTGame->RegisterTimer (slot 87, twice).
// Classes: all from the shared headers. The body of the CTimer constructor, which retail expands here, follows the includes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_HEROSOULSBRIARSCRIPT_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HeroSoulsBriarScript.h"
extern CGameScriptInterfaceBase* pDSTGame;                                     // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }

NScript::CQ_HeroSoulsBriarScript::CQ_HeroSoulsBriarScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
