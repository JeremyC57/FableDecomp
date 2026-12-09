// NScript::CExpression_StealScript::Init() -- empty: retail is a lone `ret`
// Leaf: ?Init@CExpression_StealScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEBDE0, 1 bytes, thiscall, plain `ret`.
// Identity: CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eec390 at 00cd9f12 with name "Expression_Steal"; Alloc news + stores script vtable 012f5700; PDB ?Alloc@CExpression_StealScript@NScript@@SIPAVCScriptBase@@; script vtable slot 3 (slot 1 pushes "Main" 0x012C2F94); PDB Init; refs=1; was sub_00eebde0 (wave3/labels_alloc.tsv); PDB ?Init@CExpression_StealScript@NScript@@UAEXXZ in FableWin.pdb.
// Naming wave 35: was landed as the gap-scan stand-in T::Hook() on a `struct T` pad model (00/ee/gapscan_sub00eebde0_00eebde0.cpp, `?Hook@T@@QAEXXZ`); same bytes.
// Model: engine/CScriptBase.h + Game +0x40 (PDB ctor CExpression_StealScript(CGameScriptInterfaceBase&): no master data); Init declared public virtual as the PDB spells it.
// Port (agent DEF63, run steal; PRIORITY beh71 nb1, the BEH70 run scripts form): the row-local NScript::CExpression_StealScript -> the shared
//   engine/CExpression_StealScript.h, add-only opt-in FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE (base CLevelScriptNoMasterBase, the first
//   LF_BCLASS in Ego_r.pdb and FableWin.pdb; the constructor in the class). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE
#include "engine/CExpression_StealScript.h"
namespace NScript {
void CExpression_StealScript::Init()
{
}
}
