// CCreatureAction_CastWillSummonSpell::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_CastWillSummonSpell's vftable 0x0127D704
// Leaf: ??_GCCreatureAction_CastWillSummonSpell@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BE010, 30 bytes.
// Identity: retail RTTI places 0x008BE010 in slot 0 of CCreatureAction_CastWillSummonSpell's vftable 0x0127D704 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_CastWillSummonSpell@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_CastWillSummonSpell@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_CastWillSummonSpell::`scalar deleting destructor' in one object, creature_action_will.obj, the object that also holds 0x008BE870's own
//   function ?Clone@CCreatureAction_CastWillSummonSpell@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008BE870 stores CCreatureAction_CastWillSummonSpell's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CCreatureAction_CastWillSummonSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillSummonSpell@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8b/CCreatureActionCastWillSummonSpell_Clone_008be870.cpp"
