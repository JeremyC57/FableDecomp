// CEngineInternalPrimitiveParticleDecal::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEngineInternalPrimitiveParticleDecal's vftable 0x012A57C4
// Leaf: ??_GCEngineInternalPrimitiveParticleDecal@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB9960, 31 bytes.
// Identity: retail RTTI places 0x00BB9960 in slot 0 of CEngineInternalPrimitiveParticleDecal's vftable 0x012A57C4 (rebuild/manifest/rtti-vtables.tsv; ghidra_out/labels_rtti_port_dtors.tsv),
//   and Ego_r and FableWin names the class (the tracker reads this spelling as agree_pdb). The body is scalar (`test byte ptr [esp+4],1`), so the
//   kind is ??_G; retail has no ICF (GOTCHAS 458), so this address is CEngineInternalPrimitiveParticleDecal's own copy, not ??_GCIVCountedPointeeBase@@UAEPAXI@Z's.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict route, EXTRA_RULES 2026-12-15): the landed unit 0x00BB8690 constructs CEngineInternalPrimitiveParticleDecal,
//   stores its vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included
//   below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit K02 (PLAN3): was ??_GCIVCountedPointeeBase@@UAEPAXI@Z, a generated copy of another class's deleting destructor
//   (its Leaf line read `ScalarDeletingDestructor`); its row-local class model is gone with it.
// Pick-any: ??0?$_List_base@JV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x0053DCD0's copy (EXTRA_RULES 2026-12-18 pick-any debt)
#include "../src/compiled/00/bb/CEnginePrimitiveManagerParticleDecalGroup_CreateInternalPrimitive_00bb8690.cpp"
