// CCreatureAction_FinishFireballSpell::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_FinishFireballSpell's vftable 0x0127E1FC
// Leaf: ??_GCCreatureAction_FinishFireballSpell@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BE110, 30 bytes.
// Identity: retail RTTI places 0x008BE110 in slot 0 of CCreatureAction_FinishFireballSpell's vftable 0x0127E1FC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_FinishFireballSpell@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_FinishFireballSpell@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_FinishFireballSpell::`scalar deleting destructor' in one object, creature_action_will.obj, the object that also holds 0x008BEA50's own
//   function ?Clone@CCreatureAction_FinishFireballSpell@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008BEA50 stores CCreatureAction_FinishFireballSpell's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CCreatureAction_FinishFireballSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_FinishFireballSpell@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8b/CCreatureActionFinishFireballSpell_Clone_008bea50.cpp"
