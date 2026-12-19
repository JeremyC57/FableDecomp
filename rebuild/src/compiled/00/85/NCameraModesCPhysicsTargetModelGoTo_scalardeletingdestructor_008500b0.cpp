// NCameraModes::CPhysicsTargetModelGoTo::`scalar deleting destructor'(unsigned int flags) -- the empty inline destructors (only the CSubComponentBase vptr store survives), then operator delete when bit 0 is set
// Leaf: ??_GCPhysicsTargetModelGoTo@NCameraModes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008500B0, 31 bytes, thiscall, `ret 4`; slot 3 of vftable 0x01275918 (RTTI .?AVCPhysicsTargetModelGoTo@NCameraModes@@).
// Identity: the vftable slot plus FableWin.pdb ??_ECPhysicsTargetModelGoTo@NCameraModes@@UAEPAXI@Z (VC7.1's weak alias of the ??_G); the body
//   is byte-for-byte the twin of the landed ??_GCSubComponentBase 0x0084FC20 (the dead derived vptr store is dropped).
// Callees: operator delete 0x00BFE9BC.
// TU (Option S thin row): VC7.1 emits the ??_G as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the constructor
//   0x0084FCF0, included below with no code of its own.
#include "../src/compiled/00/84/NCameraModesCPhysicsTargetModelGoTo_CPhysicsTargetModelGoTo_0084fcf0.cpp"
