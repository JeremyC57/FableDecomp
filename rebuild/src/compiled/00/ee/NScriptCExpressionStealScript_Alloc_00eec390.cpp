// NScript::CExpression_StealScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   CExpression_StealScript(game) (operator new(0x44) 0x00BFEA1A, null-checked, the constructor inlined), returned as its CScriptBase
// Leaf: ?Alloc@CExpression_StealScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC390, 46 bytes, static __fastcall (data in ecx, unused; the interface in edx): operator new, then
//   CScriptBase::CScriptBase 0x00CB8110, Game (+0x40) = &game, vftable 0x012F5700.
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CExpression_StealScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts). Model: engine/CExpression_StealScript.h (declares the ctor and Alloc out of line),
//   no opt-in; preamble = the landed includer 0x00EEBDF0's opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#include <stdlib.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CExpression_StealScript.h"
// The owner in this TU (Option S, R48-1): the constructor 0x00EEBDC0 out of line as in its compiland (the landed row and the ??_G row
// 0x00EEC3C0 define it the same way); VC7.1 /O2 (/Ob2) inlines it into Alloc as retail does.
NScript::CExpression_StealScript::CExpression_StealScript(CGameScriptInterfaceBase& game) : Game(&game)
{
}
CScriptBase* FABLE_FASTCALL NScript::CExpression_StealScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{
    return new CExpression_StealScript(game);
}