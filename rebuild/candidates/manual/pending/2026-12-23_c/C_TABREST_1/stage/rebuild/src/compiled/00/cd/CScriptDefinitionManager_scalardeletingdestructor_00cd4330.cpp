// CScriptDefinitionManager::`scalar deleting destructor'(unsigned int) -- the destructor expanded (class table, ResetGlobalScriptDef(), the base destructor), then operator delete when bit 0 of the flags is set
// Leaf: ??_GCScriptDefinitionManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD4330, 43 bytes (+ int3 padding), thiscall, `ret 4`; reached only through vtable
//   0x012C2648 slot 0.
// Identity (proven): CScriptDefinitionManager; evidence: vtable 0x012C2648 slot 0 (no RTTI locator: the dword before the vtable is data), stored by the landed CScriptDefinitionManager::CScriptDefinitionManager 0x00CD3F00; the base destructor 0x009B02E0 is the landed ~CDefinitionManager and the clean-up is the landed ResetGlobalScriptDef 0x00CBEEB0 (the script def); FableWin.pdb names ??1CScriptDefinitionManager@@UAE@XZ and ??_GCScriptDefinitionManager@@UAEPAXI@Z.
// Label: the manifest's "`vector_deleting_destructor'" is propagated across family H025 (seven bodies with the same shape: vtable store, one call,
//   the base destructor, the flag test; retail has no identical-code folding, so each address is one class).
// Callees: ResetGlobalScriptDef() (a __fastcall global) 0x00CBEEB0, CDefinitionManager::~CDefinitionManager 0x009B02E0, operator delete 0x00BFE9BC.
// Shape: VC7.1 writes this function with the class table, in the file of the constructor, and expands the destructor 0x00CD3EC0 of the same file.
// Thin row of the constructor 0x00CD3F00 (one class, one file).
#include "../src/compiled/00/cd/CScriptDefinitionManager_CScriptDefinitionManager_00cd3f00.cpp"
