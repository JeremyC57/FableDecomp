// CTCParamsBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CTCParamsBase, then operator
//   delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCParamsBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069EED0, 30 bytes, thiscall, `ret 4`; vftable 0x0125C810 slot 0.
// Identity (NF424, S1 local model): retail RTTI .?AV of the vftable plus the FableWin / Ego_r name sets (round-1 histogram).
//   Was ?ScalarDeletingDestructor@CTCParamsBase@@QAEPAXI@Z.
// TU: VC7.1 emits ??_GCTCParamsBase@@UAEPAXI@Z as a pick-any COMDAT beside the vtable. Option S thin row of 0x0069F2B0
//   CCreatureAction_UseObject::FinishAction, whose unit (shared engine/CTCParamsPhysicsBase.h) emits the run's copies in retail's order
//   (0x0069EE90 ctor, 0x0069EEB0 / 0x0069EEC0 the two implicit destructors, this one; kit N1_TCP; was a thin row of the ctor row's local
//   model). Identity of the slot: vftable 0x0125C810 slot 0 (RTTI .?AVCTCParamsBase@@), the vftable the ctor 0x0069EE90 stores at 0x0069EE9A.
#include "../src/compiled/00/69/CCreatureActionUseObject_FinishAction_0069f2b0.cpp"
