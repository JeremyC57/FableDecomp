// CKrakenTentacleDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CKrakenTentacleDef's vftable 0x0123DA24
// Leaf: ??_GCKrakenTentacleDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D9248, 34 bytes.
// Identity: retail RTTI places 0x004D9248 in slot 0 of CKrakenTentacleDef's vftable 0x0123DA24 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCKrakenTentacleDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECKrakenTentacleDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CKrakenTentacleDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D9224's own
//   function ?Alloc@CKrakenTentacleDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D9224 stores CKrakenTentacleDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CKrakenTentacleDef_scalar_deleting_destructor@@YIPAXPAVCKrakenTentacleDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CKrakenTentacleDef_scalar_deleting_destructor@@YIPAXPAVCKrakenTentacleDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CKrakenTentacleDef_Alloc_004d9224.cpp"
