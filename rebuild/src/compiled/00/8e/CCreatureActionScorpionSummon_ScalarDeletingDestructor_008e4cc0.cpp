// CCreatureAction_ScorpionSummon::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_ScorpionSummon's vftable 0x012865DC
// Leaf: ??_GCCreatureAction_ScorpionSummon@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4CC0, 30 bytes.
// Identity: retail RTTI places 0x008E4CC0 in slot 0 of CCreatureAction_ScorpionSummon's vftable 0x012865DC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_ScorpionSummon@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_ScorpionSummon@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_ScorpionSummon::`scalar deleting destructor' in one object, creature_modes.obj, the object that also holds 0x008E4FD0's own
//   function ?Clone@CCreatureAction_ScorpionSummon@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008E4FD0 stores CCreatureAction_ScorpionSummon's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_ScorpionSummon_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionSummon@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8e/CCreatureActionScorpionSummon_Clone_008e4fd0.cpp"
