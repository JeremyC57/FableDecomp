// CCreatureAction_ScorpionUnblockableRightTurnAttack::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_ScorpionUnblockableRightTurnAttack's vftable 0x01298B6C
// Leaf: ??_GCCreatureAction_ScorpionUnblockableRightTurnAttack@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097C9E0, 30 bytes.
// Identity: retail RTTI places 0x0097C9E0 in slot 0 of CCreatureAction_ScorpionUnblockableRightTurnAttack's vftable 0x01298B6C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_ScorpionUnblockableRightTurnAttack@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_ScorpionUnblockableRightTurnAttack@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_ScorpionUnblockableRightTurnAttack::`scalar deleting destructor' in one object, ai_state_group_scorpion.obj, the object that also holds 0x0097CA50's own
//   function ?Clone@CCreatureAction_ScorpionUnblockableRightTurnAttack@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0097CA50 stores CCreatureAction_ScorpionUnblockableRightTurnAttack's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_ScorpionUnblockableRightTurnAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionUnblockableRightTurnAttack@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/97/CCreatureActionScorpionUnblockableRightTurnAttack_Clone_0097ca50.cpp"
