// NScript::CDanyalTestScriptsData::OnPersist(CPersistContext&) -- empty override: nothing to persist (`ret 4`)
// Leaf: ?OnPersist@CDanyalTestScriptsData@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD4700, 3 bytes. Identity: the retail vtable 0x012C273C of NScript::CDanyalTestScriptsData (stored by the landed ctor 0x00CD46E0)
//   slot 1 is this address; FableWin.pdb (one PDB) ?OnPersist@CDanyalTestScriptsData@NScript@@UAEXAAVCPersistContext@@@Z (public virtual), the slot CScriptDataBase
//   declares pure (engine/CScriptDataBase.h). Agent DEF67 (2026-12-09): was the made-up gap-scan stand-in ?Hook@T@@QAEXH@Z; now on the shared engine/CDanyalTestScriptsData.h.
#include "engine/CDanyalTestScriptsData.h"
void NScript::CDanyalTestScriptsData::OnPersist(CPersistContext&) {}
