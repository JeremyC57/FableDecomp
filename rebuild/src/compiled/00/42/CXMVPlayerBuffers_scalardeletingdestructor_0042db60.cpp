// CXMVPlayerBuffers::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CXMVPlayerBuffers, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCXMVPlayerBuffers@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042DB60, 30 bytes, thiscall, `ret 4`; vftable 0x01230C34 slot 0 (its only slot).
// Identity (NF500 vtunit, R499-6): retail RTTI .?AVCXMVPlayerBuffers@@ names the vftable (rebuild/manifest/rtti-vtables-full.tsv), the body is
//   the scalar form; PDB name sets: Ego_r ??_G, FableWin ??_G, Ego_d carved ??_E (VC7.1 writes the slot as a weak ??_E defaulting to the ??_G body).
//   Was ?ScalarDeletingDestructor@CXMVPlayerBuffers@@QAEPAXI@Z (a hand-written stand-in of the compiler's body).
// TU (Option S, owner 0x0042DB40): VC7.1 emits ??_GCXMVPlayerBuffers@@UAEPAXI@Z as a pick-any COMDAT beside the vftable in a TU whose code
//   stores the vptr; retail places this function right after the constructor 0x0042DB40, so it is produced by that translation
//   unit, included below with no code of its own. Callee: ~CXMVPlayerBuffers 0x009BC8F0 (??1CXMVPlayerBuffers@@UAE@XZ), operator delete.
#include "../src/compiled/00/42/CXMVPlayerBuffers_CXMVPlayerBuffers_0042db40.cpp"
