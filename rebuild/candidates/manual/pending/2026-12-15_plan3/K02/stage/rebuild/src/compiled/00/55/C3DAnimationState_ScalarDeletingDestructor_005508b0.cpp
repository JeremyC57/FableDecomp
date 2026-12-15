// C3DAnimationState::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of C3DAnimationState's vftable 0x01249F50
// Leaf: ??_GC3DAnimationState@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /Os
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005508B0, 31 bytes.
// Identity: retail RTTI places 0x005508B0 in slot 0 of C3DAnimationState's vftable 0x01249F50 (rebuild/manifest/rtti-vtables.tsv; ghidra_out/labels_rtti_port_dtors.tsv),
//   and FableWin names the class (the tracker reads this spelling as agree_pdb). The body is scalar (`test byte ptr [esp+4],1`), so the
//   kind is ??_G; retail has no ICF (GOTCHAS 458), so this address is C3DAnimationState's own copy, not ??_GCIVCountedPointeeBase@@UAEPAXI@Z's.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict route, EXTRA_RULES 2026-12-15): the landed unit 0x005502E0 constructs C3DAnimationState,
//   stores its vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included
//   below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit K02 (PLAN3): was ??_GCIVCountedPointeeBase@@UAEPAXI@Z, a generated copy of another class's deleting destructor
//   (its Leaf line read `ScalarDeletingDestructor`); its row-local class model is gone with it.
#include "../src/compiled/00/55/NUISystemCMesh_Draw_005502e0.cpp"
