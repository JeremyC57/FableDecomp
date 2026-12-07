// NScript::CalextestData::Init() -- empty override (`ret`)
// Leaf: ?Init@CalextestData@NScript@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD4650, 1 byte. Identity: the retail vtable 0x012C2718 of NScript::CalextestData (stored by the landed ctor 0x00CD4620)
//   slot 2 is this address; FableWin.pdb (one PDB) ?Init@CalextestData@NScript@@UAEXXZ (public virtual), the slot CScriptDataBase declares pure
//   (engine/CScriptDataBase.h). Agent BEH61 (2026-12-07): was the made-up gap-scan stand-in ?Hook@T@@QAEXXZ; now on the shared engine/CalextestData.h.
#include "engine/CalextestData.h"
void NScript::CalextestData::Init() {}
