// CEngineSimulationManager::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CEngineSimulationManager, then
//   operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCEngineSimulationManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B83FA0, 30 bytes, thiscall, `ret 4`; vftable 0x012A3984 slot 0 and nowhere else.
// Identity: retail RTTI .?AVCEngineSimulationManager@@ of the vftable; the class name is in Ego_r.pdb and FableWin.pdb. It calls
//   ~CEngineSimulationManager 0x00B81CF0; the +4 subobject table 0x012A394C reaches it through the adjustor thunk 0x00B83D20.
//   Was ?CEngineSimulationManager_scalar_deleting_destructor@@YIPAXPAVCEngineSimulationManager@@HI@Z.
// TU: VC7.1 emits ??_GCEngineSimulationManager@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. 0x00B81CF0
//   ??1CEngineSimulationManager@@UAE@XZ stores both vftables,
//   so this function is produced by that translation unit, included below with no code of its own (thin row).
#include "../src/compiled/00/b8/CEngineSimulationManager_CEngineSimulationManager_00b81cf0.cpp"
