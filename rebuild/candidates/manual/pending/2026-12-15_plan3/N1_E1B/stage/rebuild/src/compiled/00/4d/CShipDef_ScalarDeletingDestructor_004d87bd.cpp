// CShipDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CShipDef's vftable 0x0123C0A4
// Leaf: ??_GCShipDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D87BD, 34 bytes.
// Identity: retail RTTI places 0x004D87BD in slot 0 of CShipDef's vftable 0x0123C0A4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCShipDef@@UAEPAXI@Z` in FableWin; `??_ECShipDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CShipDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D8799's own
//   function ?Alloc@CShipDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D8799 stores CShipDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CShipDef_scalar_deleting_destructor@@YIPAXPAVCShipDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CShipDef_scalar_deleting_destructor@@YIPAXPAVCShipDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CShipDef_Alloc_004d8799.cpp"
