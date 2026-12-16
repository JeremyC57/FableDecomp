// CCreatureAction_GetItemOutOfPocket::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_GetItemOutOfPocket's vftable 0x01292BC4
// Leaf: ??_GCCreatureAction_GetItemOutOfPocket@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00945D20, 30 bytes.
// Identity: retail RTTI places 0x00945D20 in slot 0 of CCreatureAction_GetItemOutOfPocket's vftable 0x01292BC4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_GetItemOutOfPocket@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_GetItemOutOfPocket@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_GetItemOutOfPocket::`scalar deleting destructor' in one object, ai_state_group_sit_for_meal.obj, the object that also holds 0x00946070's own
//   function ?Clone@CCreatureAction_GetItemOutOfPocket@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00946070 stores CCreatureAction_GetItemOutOfPocket's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CCreatureAction_GetItemOutOfPocket_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_GetItemOutOfPocket@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/94/CCreatureActionGetItemOutOfPocket_Clone_00946070.cpp"
