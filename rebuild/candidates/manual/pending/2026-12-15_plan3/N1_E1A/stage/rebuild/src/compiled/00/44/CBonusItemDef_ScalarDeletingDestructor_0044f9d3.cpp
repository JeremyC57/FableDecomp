// CBonusItemDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CBonusItemDef's vftable 0x012322E4
// Leaf: ??_GCBonusItemDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044F9D3, 34 bytes.
// Identity: retail RTTI places 0x0044F9D3 in slot 0 of CBonusItemDef's vftable 0x012322E4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCBonusItemDef@@UAEPAXI@Z` in FableWin; `??_ECBonusItemDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CBonusItemDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x0044F9AF's own
//   function ?Alloc@CBonusItemDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0044F9AF stores CBonusItemDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?ScalarDeletingDestructor@CBonusItemDef@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/44/CBonusItemDef_Alloc_0044f9af.cpp"
