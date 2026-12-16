// CTavernGameCoinBaseDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CTavernGameCoinBaseDef's vftable 0x0123D44C
// Leaf: ??_GCTavernGameCoinBaseDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D8F75, 34 bytes.
// Identity: retail RTTI places 0x004D8F75 in slot 0 of CTavernGameCoinBaseDef's vftable 0x0123D44C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCTavernGameCoinBaseDef@@UAEPAXI@Z` in FableWin; `??_ECTavernGameCoinBaseDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CTavernGameCoinBaseDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D8F51's own
//   function ?Alloc@CTavernGameCoinBaseDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D8F51 stores CTavernGameCoinBaseDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CTavernGameCoinBaseDef_scalar_deleting_destructor@@YIPAXPAVCTavernGameCoinBaseDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CTavernGameCoinBaseDef_scalar_deleting_destructor@@YIPAXPAVCTavernGameCoinBaseDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CTavernGameCoinBaseDef_Alloc_004d8f51.cpp"
