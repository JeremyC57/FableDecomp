// CManagedTexture::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CManagedTexture, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCManagedTexture@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A00620, 30 bytes, thiscall, `ret 4`; vftable 0x0129C880 slot 0 (its only slot).
// Identity (NF500 vtunit, R499-6): retail RTTI .?AVCManagedTexture@@ names the vftable (rebuild/manifest/rtti-vtables-full.tsv), the body is
//   the scalar form; PDB name sets: Ego_r ??_E, FableWin ??_G, Ego_d carved none (VC7.1 writes the slot as a weak ??_E defaulting to the ??_G body).
//   Was ?ScalarDeletingDestructor@CManagedTexture@@QAEPAXI@Z (a hand-written stand-in of the compiler's body).
// TU (Option S, owner 0x00A00600): VC7.1 emits ??_GCManagedTexture@@UAEPAXI@Z as a pick-any COMDAT beside the vftable in a TU whose code
//   stores the vptr; retail places this function right after the constructor 0x00A00600, so it is produced by that translation
//   unit, included below with no code of its own. Callee: ~CManagedTexture 0x00A69E20 (??1CManagedTexture@@UAE@XZ), operator delete.
#include "../src/compiled/00/a0/CManagedTexture_CManagedTexture_00a00600.cpp"
