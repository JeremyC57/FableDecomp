// CEnemyDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnemyDef's vftable 0x0123B3F4
// Leaf: ??_GCEnemyDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D837E, 34 bytes.
// Identity: retail RTTI places 0x004D837E in slot 0 of CEnemyDef's vftable 0x0123B3F4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnemyDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECEnemyDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CEnemyDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D835A's own
//   function ?Alloc@CEnemyDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D835A stores CEnemyDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CEnemyDef_scalar_deleting_destructor@@YIPAXPAVCEnemyDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CEnemyDef_scalar_deleting_destructor@@YIPAXPAVCEnemyDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CEnemyDef_Alloc_004d835a.cpp"
