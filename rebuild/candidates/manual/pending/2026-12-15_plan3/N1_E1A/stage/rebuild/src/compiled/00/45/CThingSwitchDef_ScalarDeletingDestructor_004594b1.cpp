// CThingSwitchDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CThingSwitchDef's vftable 0x012332CC
// Leaf: ??_GCThingSwitchDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004594B1, 28 bytes.
// Identity: retail RTTI places 0x004594B1 in slot 0 of CThingSwitchDef's vftable 0x012332CC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCThingSwitchDef@@UAEPAXI@Z` in FableWin; `??_ECThingSwitchDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CThingSwitchDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x0045948D's own
//   function ?Alloc@CThingSwitchDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0045948D stores CThingSwitchDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?ScalarDeletingDestructor@CThingSwitchDef@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/45/CThingSwitchDef_Alloc_0045948d.cpp"
