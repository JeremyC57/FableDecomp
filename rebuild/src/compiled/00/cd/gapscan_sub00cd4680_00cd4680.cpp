// NScript::CEmptyData::OnPersist(CPersistContext&) -- empty override: nothing to persist (`ret 4`)
// Leaf: ?OnPersist@CEmptyData@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD4680, 3 bytes. Identity: the retail vtable 0x012C2724 of NScript::CEmptyData (stored by the landed ctor 0x00CD4660)
//   slot 1 is this address; FableWin.pdb (one PDB) ?OnPersist@CEmptyData@NScript@@UAEXAAVCPersistContext@@@Z (public virtual), the slot CScriptDataBase
//   declares pure (engine/CScriptDataBase.h). Agent DEF67 (2026-12-09): was the made-up gap-scan stand-in ?Hook@T@@QAEXH@Z; now on the shared engine/CEmptyData.h.
#include "engine/CEmptyData.h"
void NScript::CEmptyData::OnPersist(CPersistContext&) {}
