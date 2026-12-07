// NScript::CalextestData::OnPersist(CPersistContext&) -- empty override: nothing to persist (`ret 4`)
// Leaf: ?OnPersist@CalextestData@NScript@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD4640, 3 bytes. Identity: the retail vtable 0x012C2718 of NScript::CalextestData (stored by the landed ctor 0x00CD4620)
//   slot 1 is this address; FableWin.pdb (one PDB) ?OnPersist@CalextestData@NScript@@UAEXAAVCPersistContext@@@Z (public virtual), the slot CScriptDataBase
//   declares pure (engine/CScriptDataBase.h). Agent BEH61 (2026-12-07): was the made-up gap-scan stand-in ?Hook@T@@QAEXH@Z; now on the shared engine/CalextestData.h.
#include "engine/CalextestData.h"
void NScript::CalextestData::OnPersist(CPersistContext&) {}
