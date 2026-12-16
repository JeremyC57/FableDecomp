// CGoldDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CGoldDef's vftable 0x0123D2EC
// Leaf: ??_GCGoldDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D8EE9, 34 bytes.
// Identity: retail RTTI places 0x004D8EE9 in slot 0 of CGoldDef's vftable 0x0123D2EC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCGoldDef@@UAEPAXI@Z` in FableWin; `??_ECGoldDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CGoldDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D8EC5's own
//   function ?Alloc@CGoldDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D8EC5 stores CGoldDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CGoldDef_scalar_deleting_destructor@@YIPAXPAVCGoldDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CGoldDef_scalar_deleting_destructor@@YIPAXPAVCGoldDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CGoldDef_Alloc_004d8ec5.cpp"
