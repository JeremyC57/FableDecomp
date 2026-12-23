// _global::$E1() -- dynamic initializer of the anonymous-namespace CEnginePrimitiveHandle hit_dir @ 0x013BAF4C: default-constructs it and registers its exit cleanup
// Leaf: _$E4
// Unit: Option S thin row of 0x00839940, whose file defines the variable and holds this function; it has no code of its own (RS5, 2026-12-23).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121F5C0, 42 bytes, plain `ret`, reached from the .CRT$XCU table; catalog "sub_0121f5c0" was a
//   gap-scan placeholder.
// Identity: Ego_r.pdb 0x01011EB0 / FableWin.pdb 0x03FF7270 `anonymous namespace'::`dynamic initializer for 'hit_dir'' (both PDB name sets list it next to
//   `dynamic atexit destructor for 'hit_dir''); the object 0x013BAF4C is bound as ?hit_dir@?A0xcbcdafed@@3VCEnginePrimitiveHandle@@A
//   (reloc_bindings.tsv) and the atexit function pushed here, 0x0122A010, is the landed `dynamic atexit destructor for 'hit_dir'' (_$E2 of
//   the same one-object TU). The vptr stored is CEnginePrimitiveHandle's vtable 0x0122F598 (rtti-vtables.tsv).
//   the CIVCountedPointer Data (+4); VC7.1 schedules the atexit push between the base call and the member stores. This is the same TU
//   as the landed _$E2 (source text identical, leaf _$E1).
#include "../src/compiled/00/83/CThingGameObject_OnHit_00839940.cpp"
