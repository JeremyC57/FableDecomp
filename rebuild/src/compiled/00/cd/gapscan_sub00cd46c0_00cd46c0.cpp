// NScript::Cjoss_test_scriptsData::OnPersist(CPersistContext&) -- empty override: nothing to persist (`ret 4`)
// Leaf: ?OnPersist@Cjoss_test_scriptsData@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD46C0, 3 bytes. Identity: the retail vtable 0x012C2730 of NScript::Cjoss_test_scriptsData (stored by the landed ctor 0x00CD46A0)
//   slot 1 is this address; FableWin.pdb (one PDB) ?OnPersist@Cjoss_test_scriptsData@NScript@@UAEXAAVCPersistContext@@@Z (public virtual), the slot CScriptDataBase
//   declares pure (engine/CScriptDataBase.h). Agent DEF67 (2026-12-09): was the made-up gap-scan stand-in ?Hook@T@@QAEXH@Z; now on the shared engine/Cjoss_test_scriptsData.h.
#include "engine/Cjoss_test_scriptsData.h"
void NScript::Cjoss_test_scriptsData::OnPersist(CPersistContext&) {}
