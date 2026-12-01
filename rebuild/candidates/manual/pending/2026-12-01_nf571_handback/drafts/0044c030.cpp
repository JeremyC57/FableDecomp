// CPlayerManager::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CPlayerManager, then operator
//   delete when bit 0 of flags is set; returns this
// Leaf: ??_GCPlayerManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C030, thiscall, `ret 4`; slot 0 of vftable 0x01231CD0 (??_7CPlayerManager@@6B@, which the landed
//   destructor 0x0044A140 stores). Identity: retail RTTI of the vftable plus Ego_r.pdb / FableWin.pdb ??1CPlayerManager@@UAE@XZ (the callee).
//   Was ?CPlayerManager_scalar_deleting_destructor@CPlayerManager@@QAEPAXI@Z calling the stand-in ?RealDtor@CPlayerManager@@QAEXXZ.
// TU (Option S, NF571 2026-12-01; the NF422 / NF424 thin-row pattern): VC7.1 emits ??_GCPlayerManager@@UAEPAXI@Z as a pick-any COMDAT beside
//   the vtable, only in a TU whose code stores the vptr; 0x0044A140 CPlayerManager::~CPlayerManager stores 0x01231CD0, so this function is
//   produced by that translation unit, included below with no code of its own.
#include "../src/compiled/00/44/CPlayerManager_CPlayerManager_0044a140.cpp"
