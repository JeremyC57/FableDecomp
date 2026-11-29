// CPhysicsMeshObject::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CPhysicsMeshObject, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCPhysicsMeshObject@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A6BA0, 30 bytes, thiscall, `ret 4`; vftable 0x0125D084 slot 0 (its only slot).
// Identity (NF500 vtunit, R499-6): retail RTTI .?AVCPhysicsMeshObject@@ names the vftable (rebuild/manifest/rtti-vtables-full.tsv), the body is
//   the scalar form; PDB name sets: Ego_r ??_E, FableWin ??_E, Ego_d carved ??_G (VC7.1 writes the slot as a weak ??_E defaulting to the ??_G body).
//   Was ?ScalarDeletingDestructor@CPhysicsMeshObject@@QAEPAXI@Z (a hand-written stand-in of the compiler's body).
// TU (Option S, owner 0x006A6B80): VC7.1 emits ??_GCPhysicsMeshObject@@UAEPAXI@Z as a pick-any COMDAT beside the vftable in a TU whose code
//   stores the vptr; retail places this function right after the constructor 0x006A6B80, so it is produced by that translation
//   unit, included below with no code of its own. Callee: ~CPhysicsMeshObject 0x00A127D0 (??1CPhysicsMeshObject@@UAE@XZ), operator delete.
#include "../src/compiled/00/6a/CPhysicsMeshObject_CPhysicsMeshObject_006a6b80.cpp"
