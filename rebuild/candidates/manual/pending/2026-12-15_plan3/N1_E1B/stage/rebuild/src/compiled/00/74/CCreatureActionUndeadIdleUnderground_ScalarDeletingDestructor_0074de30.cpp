// CCreatureAction_UndeadIdleUnderground::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_UndeadIdleUnderground's vftable 0x0126908C
// Leaf: ??_GCCreatureAction_UndeadIdleUnderground@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074DE30, 30 bytes.
// Identity: retail RTTI places 0x0074DE30 in slot 0 of CCreatureAction_UndeadIdleUnderground's vftable 0x0126908C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_UndeadIdleUnderground@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_UndeadIdleUnderground@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_UndeadIdleUnderground::`scalar deleting destructor' in one object, tc_creature_generator.obj, the object that also holds 0x0074DFD0's own
//   function ?Clone@CCreatureAction_UndeadIdleUnderground@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0074DFD0 stores CCreatureAction_UndeadIdleUnderground's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CCreatureAction_UndeadIdleUnderground_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UndeadIdleUnderground@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/74/CCreatureActionUndeadIdleUnderground_Clone_0074dfd0.cpp"
