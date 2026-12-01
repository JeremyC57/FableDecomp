// CScriptDefinitionManager::Set(CScriptDefinitionManager* manager) -- install the script definition manager: Reset the static counted pointer PClass to it
// Leaf: ?Set@CScriptDefinitionManager@@SIXPAV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD3F40, 12 bytes, __fastcall (manager in ecx): `push ecx; mov ecx, offset PClass 0x0143E920; call Reset 0x00CD43A0; ret`.
// Names (NF371, 2026-11-24; was ?operator_new_variant@@YIPAXI@Z calling a made-up ?Allocate@CFixedAllocator@@QAEPAXI@Z on 0x0143E920, catalog
//   _global::operator_new_variant): FableWin.pdb + Ego_r.pdb ?Set@CScriptDefinitionManager@@SIXPAV1@@Z (Ego_r script_definition_manager.obj Set is
//   12 bytes, as retail), declared by engine/CScriptDefinitionManager.h; the callee 0x00CD43A0 stores DeleteData<CScriptDefinitionManager>
//   0x00CD42E0, so it is FableWin.pdb ?Reset@?$CCountedPointer@VCScriptDefinitionManager@@@@QAEXPAVCScriptDefinitionManager@@@Z; the only caller is
//   CScriptInfoManager::Init 0x00CB5D80 with a fresh CScriptDefinitionManager.
// PClass: Ego_d name set ?PClass@CScriptDefinitionManager@@1V?$CCountedPointer@VCScriptDefinitionManager@@@@A (protected static, one PDB;
//   FableWin.pdb + Ego_r.pdb name its `dynamic initializer / atexit destructor for 'CScriptDefinitionManager::PClass'`, retail atexit
//   destructor 0x0122AEB0), declared by engine/CScriptDefinitionManager.h (FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS). wfb1 (2026-12-01):
//   the static was reached through its address typed as a number (purity grade baked_address); it is now the member, a relocation.
//   Reset is declaration only here (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL): retail calls it out of line.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CCountedPointer.h"

#include "fable_string.h"
#define FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS
#include "engine/CScriptDefinitionManager.h"

void __fastcall CScriptDefinitionManager::Set(CScriptDefinitionManager* manager)
{
    PClass.Reset(manager);
}
