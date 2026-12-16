// CThingMultiArrowShotDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CThingMultiArrowShotDef's vftable 0x01232BBC
// Leaf: ??_GCThingMultiArrowShotDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450B79, 34 bytes.
// Identity: retail RTTI places 0x00450B79 in slot 0 of CThingMultiArrowShotDef's vftable 0x01232BBC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCThingMultiArrowShotDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECThingMultiArrowShotDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CThingMultiArrowShotDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x00450B55's own
//   function ?Alloc@CThingMultiArrowShotDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00450B55 stores CThingMultiArrowShotDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CThingMultiArrowShotDef_scalar_deleting_destructor@@YIPAXPAVCThingMultiArrowShotDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/45/CThingMultiArrowShotDef_Alloc_00450b55.cpp"
