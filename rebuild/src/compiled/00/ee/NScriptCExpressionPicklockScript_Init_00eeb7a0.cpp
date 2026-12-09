// NScript::CExpression_PicklockScript::Init() -- empty: retail is a lone `ret`
// Leaf: ?Init@CExpression_PicklockScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEB7A0, 1 bytes, thiscall, plain `ret`.
// Identity: CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eebd70 at 00cd9e79 with name "Expression_Picklock"; Alloc news + stores script vtable 012f56d0; PDB ?Alloc@CExpression_PicklockScript@NScript@@SIPAVCScriptBase@@; script vtable slot 3 (slot 1 pushes "Main" 0x012C2F94); PDB Init; refs=1; was sub_00eeb7a0 (wave3/labels_alloc.tsv); PDB ?Init@CExpression_PicklockScript@NScript@@UAEXXZ in FableWin.pdb.
// Naming wave 35: was landed as the gap-scan stand-in T::Hook() on a `struct T` pad model (00/ee/gapscan_sub00eeb7a0_00eeb7a0.cpp, `?Hook@T@@QAEXXZ`); same bytes.
// Model: engine/CScriptBase.h + Game +0x40 (PDB ctor CExpression_PicklockScript(CGameScriptInterfaceBase&): no master data); Init declared public virtual as the PDB spells it.
// Port (agent DEF63, run picklock; PRIORITY beh71 nb1, the BEH70 run scripts form): the row-local NScript::CExpression_PicklockScript -> the NEW shared
//   engine/CExpression_PicklockScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb; the constructor in the class). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CExpression_PicklockScript.h"
namespace NScript {
void CExpression_PicklockScript::Init()
{
}
}
