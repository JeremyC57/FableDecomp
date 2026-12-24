// CEngineSkyRenderer::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CEngineSkyRenderer, then
//   operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCEngineSkyRenderer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B66E70, 30 bytes, thiscall, `ret 4`; vftable 0x012A293C slot 0 and nowhere else.
// Identity: retail RTTI .?AVCEngineSkyRenderer@@ of the vftable; the class name is in Ego_r.pdb and FableWin.pdb. It calls ~CEngineSkyRenderer 0x00B621A0.
//   Was ?ScalarDeletingDestructor@CEngineSkyRenderer@@QAEPAXI@Z.
// TU: VC7.1 emits ??_GCEngineSkyRenderer@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. 0x00B621A0
//   ??1CEngineSkyRenderer@@UAE@XZ stores vftable 0x012A293C,
//   so this function is produced by that translation unit, included below with no code of its own (thin row).
#include "../src/compiled/00/b6/CEngineSkyRenderer_CEngineSkyRenderer_00b621a0.cpp"
