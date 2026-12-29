// CScriptDefinitionManager::Get() -- the script definition manager (static __fastcall member: `mov eax,[0143E920] ; ret`)
// Leaf: ?Get@CScriptDefinitionManager@@SIAAV1@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD3EF0, length 6 bytes.
// PDB: ?Get@CScriptDefinitionManager@@SIAAV1@XZ (Ego_r.pdb + FableWin.pdb); the datum is the static ?PClass@CScriptDefinitionManager@@ (Ego_d.pdb) @ 0x0143E920.
#define FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS
#include "engine/CCountedPointer.h"
#include "engine/CScriptDefinitionManager.h"

CScriptDefinitionManager& CScriptDefinitionManager::Get() { return *PClass; }
