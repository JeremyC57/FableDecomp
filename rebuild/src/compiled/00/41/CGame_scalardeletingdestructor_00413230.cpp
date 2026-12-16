// CGame::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CGame, then operator delete when
//   bit 0 of flags is set; returns this
// Leaf: ??_GCGame@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00413230, 30 bytes, thiscall, `ret 4`; vftable 0x0122E59C slot 0.
// Identity (NF424): retail RTTI .?AVCGame@@ of the vftable plus the FableWin / Ego_r name sets. Was ?ScalarDeletingDestructor@CGame@@QAEPAXI@Z.
// TU: VC7.1 emits ??_GCGame@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. 0x01219F00 _$E1
//   stores vftable 0x0122E59C, so this function is produced by that translation unit, included below with no code of its own (the nf251
//   0x00B2AB10 / Option S thin-row pattern of 0x009F49E0 / 0x009F4A30, NF422 ctor-owned units).
#include "../src/compiled/01/21/StaticInitialization_DynamicInitializerGGame_01219f00.cpp"
