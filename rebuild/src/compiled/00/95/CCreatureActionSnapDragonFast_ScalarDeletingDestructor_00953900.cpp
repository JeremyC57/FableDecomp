// CCreatureAction_SnapDragonFast::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_SnapDragonFast's vftable 0x0129369C
// Leaf: ??_GCCreatureAction_SnapDragonFast@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953900, 30 bytes.
// Identity: retail RTTI places 0x00953900 in slot 0 of CCreatureAction_SnapDragonFast's vftable 0x0129369C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_SnapDragonFast@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_SnapDragonFast@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_SnapDragonFast::`scalar deleting destructor' in one object, ai_state_group_dragon.obj, the object that also holds 0x00953B00's own
//   function ?Clone@CCreatureAction_SnapDragonFast@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00953B00 stores CCreatureAction_SnapDragonFast's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_SnapDragonFast_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SnapDragonFast@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/95/CCreatureActionSnapDragonFast_Clone_00953b00.cpp"
