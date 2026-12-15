// C3DAnimationBlendState::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of C3DAnimationBlendState's vftable 0x01239838
// Leaf: ??_GC3DAnimationBlendState@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C3CD0, 56 bytes.
// Identity: retail RTTI places 0x004C3CD0 in slot 0 of C3DAnimationBlendState's vftable 0x01239838 (rebuild/manifest/rtti-vtables.tsv; ghidra_out/labels_rtti_port_dtors.tsv),
//   and Ego_r and FableWin names the class (the tracker reads this spelling as agree_pdb). The body is scalar (`test byte ptr [esp+4],1`), so the
//   kind is ??_G; retail has no ICF (GOTCHAS 458), so this address is C3DAnimationBlendState's own copy, not ??_GC3DAnimationBlendState@@QAEPAXI@Z's.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict route, EXTRA_RULES 2026-12-15): the landed unit 0x004BD6E0 constructs C3DAnimationBlendState,
//   stores its vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included
//   below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit K02 (PLAN3): was ??_GC3DAnimationBlendState@@QAEPAXI@Z, a generated copy of another class's deleting destructor
//   (its Leaf line read `??_GC3DAnimationBlendState`); its row-local class model is gone with it.
#include "../src/compiled/00/4b/NGraphicAppearanceCTCGraphicAppearance_SetPrimitive_004bd6e0.cpp"
