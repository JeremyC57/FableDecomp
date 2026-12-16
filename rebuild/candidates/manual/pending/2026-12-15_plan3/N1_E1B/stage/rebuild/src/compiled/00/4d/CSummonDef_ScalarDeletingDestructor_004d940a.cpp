// CSummonDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CSummonDef's vftable 0x0123DEB4
// Leaf: ??_GCSummonDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D940A, 34 bytes.
// Identity: retail RTTI places 0x004D940A in slot 0 of CSummonDef's vftable 0x0123DEB4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCSummonDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECSummonDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CSummonDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D93E6's own
//   function ?Alloc@CSummonDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D93E6 stores CSummonDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CSummonDef_scalar_deleting_destructor@@YIPAXPAVCSummonDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CSummonDef_scalar_deleting_destructor@@YIPAXPAVCSummonDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CSummonDef_Alloc_004d93e6.cpp"
