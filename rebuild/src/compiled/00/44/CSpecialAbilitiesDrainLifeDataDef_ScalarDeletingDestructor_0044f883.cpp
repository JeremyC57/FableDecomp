// CSpecialAbilitiesDrainLifeDataDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CSpecialAbilitiesDrainLifeDataDef's vftable 0x012320DC
// Leaf: ??_GCSpecialAbilitiesDrainLifeDataDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044F883, 34 bytes.
// Identity: retail RTTI places 0x0044F883 in slot 0 of CSpecialAbilitiesDrainLifeDataDef's vftable 0x012320DC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCSpecialAbilitiesDrainLifeDataDef@@UAEPAXI@Z` in FableWin; `??_ECSpecialAbilitiesDrainLifeDataDef@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CSpecialAbilitiesDrainLifeDataDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x0044F85F's own
//   function ?Alloc@CSpecialAbilitiesDrainLifeDataDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0044F85F stores CSpecialAbilitiesDrainLifeDataDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?ScalarDeletingDestructor@CSpecialAbilitiesDrainLifeDataDef@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/44/CSpecialAbilitiesDrainLifeDataDef_Alloc_0044f85f.cpp"
