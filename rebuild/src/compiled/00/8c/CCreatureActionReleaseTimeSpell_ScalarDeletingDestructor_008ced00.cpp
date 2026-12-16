// CCreatureAction_ReleaseTimeSpell::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_ReleaseTimeSpell's vftable 0x012840F4
// Leaf: ??_GCCreatureAction_ReleaseTimeSpell@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CED00, 30 bytes.
// Identity: retail RTTI places 0x008CED00 in slot 0 of CCreatureAction_ReleaseTimeSpell's vftable 0x012840F4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_ReleaseTimeSpell@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_ReleaseTimeSpell@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_ReleaseTimeSpell::`scalar deleting destructor' in one object, creature_action_special_abilities.obj, the object that also holds 0x008CEEE0's own
//   function ?Clone@CCreatureAction_ReleaseTimeSpell@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008CEEE0 stores CCreatureAction_ReleaseTimeSpell's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_ReleaseTimeSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ReleaseTimeSpell@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8c/CCreatureActionReleaseTimeSpell_Clone_008ceee0.cpp"
