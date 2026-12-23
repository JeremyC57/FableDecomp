// CEngineWorldMap::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CEngineWorldMap, then operator delete when
//   bit 0 of flags is set; returns this
// Leaf: ??_GCEngineWorldMap@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B44440, 30 bytes, thiscall, `ret 4`; vftable 0x012A1F50 slot 0 and nowhere else.
// Identity: retail RTTI .?AVCEngineWorldMap@@ of the vftable; the class name is in Ego_r.pdb and FableWin.pdb. It calls ~CEngineWorldMap 0x00B42E70.
//   Was ?ScalarDeletingDestructor@CEngineWorldMap@@QAEPAXI@Z.
// TU: VC7.1 emits ??_GCEngineWorldMap@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. The class's constructor
//   0x00B423F0 stores it, so this function is produced by that translation unit, included below with no code of its own (thin row).
#include "../src/compiled/00/b4/CEngineWorldMap_CEngineWorldMap_00b423f0.cpp"
