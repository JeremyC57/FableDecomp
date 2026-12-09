// NScript::CExpression_StealScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   CExpression_StealScript(game) (operator new(0x44) 0x00BFEA1A, null-checked, the constructor inlined), returned as its CScriptBase
// Leaf: ?Alloc@CExpression_StealScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEC390, 46 bytes, static __fastcall (data in ecx, unused; the interface in edx): operator new, then
//   CScriptBase::CScriptBase 0x00CB8110, Game (+0x40) = &game, vftable 0x012F5700.
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CExpression_StealScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts). Model until run steal: engine/CExpression_StealScript.h (declares the ctor and Alloc out of line),
//   no opt-in; preamble = the landed includer 0x00EEBDF0's opt-ins.
// Port (agent DEF63, run steal; PRIORITY beh71 nb1, the BEH70 run scripts + scaff form): the class from the shared
//   engine/CExpression_StealScript.h, add-only opt-in FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE (base CLevelScriptNoMasterBase, the first
//   LF_BCLASS in Ego_r.pdb and FableWin.pdb; Game +0x40 is the base's member), with the constructor in the class and
//   FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (R57-2). The row's own out-of-line constructor definition goes: this TU's code (new + the
//   in-class constructor, inlined) makes VC7.1 emit the constructor 0x00EEBDC0 and the scalar deleting destructor 0x00EEC3C0 as pick-any
//   COMDATs beside the vtable (pk: EQ at both addresses), and those two rows are now thin rows of this TU (Option S). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#include "engine/CLevelScriptNoMasterBase.h"
#define FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE
#include "engine/CExpression_StealScript.h"
namespace NScript {
CScriptBase* FABLE_FASTCALL CExpression_StealScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{
    return new CExpression_StealScript(game);
}
}
