// CHeroCombatDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CHeroCombatDef's vftable 0x01234CF4
// Leaf: ??_GCHeroCombatDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458B81, 28 bytes.
// Identity: retail RTTI places 0x00458B81 in slot 0 of CHeroCombatDef's vftable 0x01234CF4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCHeroCombatDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECHeroCombatDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_r and FableWin.
// Unit: Ego_r and FableWin both list CHeroCombatDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x00458AA7's own
//   function ??0CHeroCombatDef@@QAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00458AA7 stores CHeroCombatDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CHeroCombatDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/45/CHeroCombatDef_CEngineVSConstantLayoutRepeatedMesh_00458aa7.cpp"
