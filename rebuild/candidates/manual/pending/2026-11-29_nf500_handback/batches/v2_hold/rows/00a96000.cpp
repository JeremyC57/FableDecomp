// C3DClothPrimitive::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~C3DClothPrimitive, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GC3DClothPrimitive@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A96000, 30 bytes, thiscall, `ret 4`; vftable 0x0129DF74 slot 0 (its only slot).
// Identity (NF500 vtunit, R499-6): retail RTTI .?AVC3DClothPrimitive@@ names the vftable (rebuild/manifest/rtti-vtables-full.tsv), the body is
//   the scalar form; PDB name sets: Ego_r ??_G, FableWin ??_E, Ego_d carved none (VC7.1 writes the slot as a weak ??_E defaulting to the ??_G body).
//   Was ?ScalarDeletingDestructor@C3DClothPrimitive@@QAEPAXI@Z (a hand-written stand-in of the compiler's body).
// TU (Option S, owner 0x00A95FE0): VC7.1 emits ??_GC3DClothPrimitive@@UAEPAXI@Z as a pick-any COMDAT beside the vftable in a TU whose code
//   stores the vptr; retail places this function right after the constructor 0x00A95FE0, so it is produced by that translation
//   unit, included below with no code of its own. Callee: ~C3DClothPrimitive 0x00AC3B80 (??1C3DClothPrimitive@@UAE@XZ), operator delete.
#include "../src/compiled/00/a9/C3DClothPrimitive_C3DClothPrimitive_00a95fe0.cpp"
