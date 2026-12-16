// CTavernTableDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CTavernTableDef's vftable 0x0123C964
// Leaf: ??_GCTavernTableDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D8B1A, 34 bytes.
// Identity: retail RTTI places 0x004D8B1A in slot 0 of CTavernTableDef's vftable 0x0123C964 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCTavernTableDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECTavernTableDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CTavernTableDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D8AF6's own
//   function ?Alloc@CTavernTableDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D8AF6 stores CTavernTableDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CTavernTableDef_scalar_deleting_destructor@@YIPAXPAVCTavernTableDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CTavernTableDef_scalar_deleting_destructor@@YIPAXPAVCTavernTableDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CTavernTableDef_Alloc_004d8af6.cpp"
