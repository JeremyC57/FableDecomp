// NCameraModes::CPhysicsTargetModelGoTo::`scalar deleting destructor'(unsigned int flags) -- the empty inline destructors (only the CSubComponentBase vptr store survives), then operator delete when bit 0 is set
// Leaf: ??_GCPhysicsTargetModelGoTo@NCameraModes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008500B0, 31 bytes, thiscall, `ret 4`; slot 3 of vftable 0x01275918 (RTTI .?AVCPhysicsTargetModelGoTo@NCameraModes@@).
// Identity: the vftable slot plus FableWin.pdb ??_ECPhysicsTargetModelGoTo@NCameraModes@@UAEPAXI@Z (VC7.1's weak alias of the ??_G); the body
//   is byte-for-byte the twin of the landed ??_GCSubComponentBase 0x0084FC20 (the dead derived vptr store is dropped).
// Callees: operator delete 0x00BFE9BC.
// TU: thin row of 0x00850580. The compiler writes the deleting destructor as a pick-any copy beside the class table, in a file whose code stores
//   the table: there it is the constructor 0x0084FCF0, which the leaf constructor expands. No code of its own.
#include "../src/compiled/00/85/NCameraModesCPhysicsLeafNCameraModesCPhysicsTargetModelGoToNCameraModesCPhysicsF_CPhysicsLeaf_00850580.cpp"
