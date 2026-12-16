// CStealthDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CStealthDef's vftable 0x0123AB1C
// Leaf: ??_GCStealthDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D7F20, 34 bytes.
// Identity: retail RTTI places 0x004D7F20 in slot 0 of CStealthDef's vftable 0x0123AB1C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCStealthDef@@UAEPAXI@Z` in FableWin; `??_ECStealthDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CStealthDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D7EFC's own
//   function ?Alloc@CStealthDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D7EFC stores CStealthDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CStealthDef_scalar_deleting_destructor@@YIPAXPAVCStealthDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CStealthDef_scalar_deleting_destructor@@YIPAXPAVCStealthDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CStealthDef_Alloc_004d7efc.cpp"
