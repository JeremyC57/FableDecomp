// CResurrectionItemDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CResurrectionItemDef's vftable 0x0123D9AC
// Leaf: ??_GCResurrectionItemDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D9202, 34 bytes.
// Identity: retail RTTI places 0x004D9202 in slot 0 of CResurrectionItemDef's vftable 0x0123D9AC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCResurrectionItemDef@@UAEPAXI@Z` in FableWin; `??_ECResurrectionItemDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CResurrectionItemDef::`scalar deleting destructor' in one object, tc_register.obj, the object that also holds 0x004D91DE's own
//   function ?Alloc@CResurrectionItemDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004D91DE stores CResurrectionItemDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CResurrectionItemDef_scalar_deleting_destructor@@YIPAXPAVCResurrectionItemDef@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?CResurrectionItemDef_scalar_deleting_destructor@@YIPAXPAVCResurrectionItemDef@@HI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/4d/CResurrectionItemDef_Alloc_004d91de.cpp"
