// NScript::CExpression_DigScript::Init() -- empty: retail is a lone `ret`
// Leaf: ?Init@CExpression_DigScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEA7B0, 1 bytes, thiscall, plain `ret`.
// Identity: CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eeae70 at 00cd9d47 with name "Expression_Dig"; Alloc news + stores script vtable 012f5628; PDB ?Alloc@CExpression_DigScript@NScript@@SIPAVCScriptBase@@; script vtable slot 3 (slot 1 pushes "Main" 0x012C2F94); PDB Init; refs=1; was sub_00eea7b0 (wave3/labels_alloc.tsv); PDB ?Init@CExpression_DigScript@NScript@@UAEXXZ in FableWin.pdb.
// Naming wave 35: was landed as the gap-scan stand-in T::Hook() on a `struct T` pad model (00/ee/gapscan_sub00eea7b0_00eea7b0.cpp, `?Hook@T@@QAEXXZ`); same bytes.
// Model: engine/CScriptBase.h + Game +0x40 (PDB ctor CExpression_DigScript(CGameScriptInterfaceBase&): no master data); Init declared public virtual as the PDB spells it.
// Port (agent DEF63, run dig; PRIORITY beh71 nb1, the BEH70 run scripts form): the row-local NScript::CExpression_DigScript -> the NEW shared
//   engine/CExpression_DigScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and FableWin.pdb; the constructor in the class). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CExpression_DigScript.h"
namespace NScript {
void CExpression_DigScript::Init()
{
}
}
