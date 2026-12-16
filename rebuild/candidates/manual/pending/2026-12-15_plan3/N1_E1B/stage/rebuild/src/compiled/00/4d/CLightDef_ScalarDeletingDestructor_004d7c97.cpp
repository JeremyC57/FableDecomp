// CLightDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CLightDef's vftable 0x0123A814
// Leaf: ??_GCLightDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D7C97, 34 bytes.
// Identity: retail RTTI places 0x004D7C97 in slot 0 of CLightDef's vftable 0x0123A814 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCLightDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECLightDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CLightDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D7C73's own
//   function ?Alloc@CLightDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D7C73 stores CLightDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CLightDef_scalar_deleting_destructor@@YIPAXPAVCLightDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CLightDef_scalar_deleting_destructor@@YIPAXPAVCLightDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CLightDef_Alloc_004d7c73.cpp"
