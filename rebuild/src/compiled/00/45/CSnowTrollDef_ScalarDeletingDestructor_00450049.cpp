// CSnowTrollDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CSnowTrollDef's vftable 0x01232A1C
// Leaf: ??_GCSnowTrollDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450049, 34 bytes.
// Identity: retail RTTI places 0x00450049 in slot 0 of CSnowTrollDef's vftable 0x01232A1C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCSnowTrollDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECSnowTrollDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CSnowTrollDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x00450025's own
//   function ?Alloc@CSnowTrollDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00450025 stores CSnowTrollDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?ScalarDeletingDestructor@CSnowTrollDef@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/45/CSnowTrollDef_Alloc_00450025.cpp"
