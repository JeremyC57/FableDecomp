// NScript::CExpression_PickpocketScript::Init() -- empty: retail is a lone `ret`
// Leaf: ?Init@CExpression_PickpocketScript@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEAEE0, 1 bytes, thiscall, plain `ret`.
// Identity: CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eeb730 at 00cd9de0 with name "Expression_Pickpocket"; Alloc news + stores script vtable 012f56a0; PDB ?Alloc@CExpression_PickpocketScript@NScript@@SIPAVCScriptBase@@; script vtable slot 3 (slot 1 pushes "Main" 0x012C2F94); PDB Init; refs=1; was sub_00eeaee0 (wave3/labels_alloc.tsv); PDB ?Init@CExpression_PickpocketScript@NScript@@UAEXXZ in FableWin.pdb.
// Naming wave 35: was landed as the gap-scan stand-in T::Hook() on a `struct T` pad model (00/ee/gapscan_sub00eeaee0_00eeaee0.cpp, `?Hook@T@@QAEXXZ`); same bytes.
// Model: engine/CScriptBase.h + Game +0x40 (PDB ctor CExpression_PickpocketScript(CGameScriptInterfaceBase&): no master data); Init declared public virtual as the PDB spells it.
// Port (agent BEH70, run scripts; PRIORITY beh69 headers): the row-local NScript::CExpression_PickpocketScript -> the shared
//   engine/CExpression_PickpocketScript.h, add-only opt-in FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE (base CLevelScriptNoMasterBase in
//   Ego_r.pdb and FableWin.pdb, the constructor in the class). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE
#include "engine/CExpression_PickpocketScript.h"
namespace NScript {
void CExpression_PickpocketScript::Init()
{
}
}
