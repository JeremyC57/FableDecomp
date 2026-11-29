// CEngineLandscapeMeshBuilder::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CEngineLandscapeMeshBuilder, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCEngineLandscapeMeshBuilder@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE32D0, 30 bytes, thiscall, `ret 4`; vftable 0x012A7FB8 slot 0 (its only slot).
// Identity (NF500 vtunit, R499-6): retail RTTI .?AVCEngineLandscapeMeshBuilder@@ names the vftable (rebuild/manifest/rtti-vtables-full.tsv), the body is
//   the scalar form; PDB name sets: Ego_r ??_E, FableWin ??_E, Ego_d carved ??_G (VC7.1 writes the slot as a weak ??_E defaulting to the ??_G body).
//   Was ?ScalarDeletingDestructor@CEngineLandscapeMeshBuilder@@QAEPAXI@Z (a hand-written stand-in of the compiler's body).
// TU (Option S, owner 0x00BE32A0): VC7.1 emits ??_GCEngineLandscapeMeshBuilder@@UAEPAXI@Z as a pick-any COMDAT beside the vftable in a TU whose code
//   stores the vptr; retail places this function right after the constructor 0x00BE32A0, so it is produced by that translation
//   unit, included below with no code of its own. Callee: ~CEngineLandscapeMeshBuilder 0x00BE2B20 (??1CEngineLandscapeMeshBuilder@@UAE@XZ), operator delete.
#include "../src/compiled/00/be/CEngineLandscapeMeshBuilder_CEngineLandscapeMeshBuilder_00be32a0.cpp"
