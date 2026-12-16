// CCreatureAction_WaspQueenPrimaryAttack::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_WaspQueenPrimaryAttack's vftable 0x01294EFC
// Leaf: ??_GCCreatureAction_WaspQueenPrimaryAttack@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095CC40, 30 bytes.
// Identity: retail RTTI places 0x0095CC40 in slot 0 of CCreatureAction_WaspQueenPrimaryAttack's vftable 0x01294EFC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_WaspQueenPrimaryAttack@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_WaspQueenPrimaryAttack@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_WaspQueenPrimaryAttack::`scalar deleting destructor' in one object, ai_state_group_hover_hornet_queen.obj, the object that also holds 0x0095CCA0's own
//   function ?Clone@CCreatureAction_WaspQueenPrimaryAttack@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0095CCA0 stores CCreatureAction_WaspQueenPrimaryAttack's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_WaspQueenPrimaryAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_WaspQueenPrimaryAttack@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/95/CCreatureActionWaspQueenPrimaryAttack_Clone_0095cca0.cpp"
