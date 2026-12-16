// CCreatureAction_BeStunned::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_BeStunned's vftable 0x01276E24
// Leaf: ??_GCCreatureAction_BeStunned@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00867F20, 30 bytes.
// Identity: retail RTTI places 0x00867F20 in slot 0 of CCreatureAction_BeStunned's vftable 0x01276E24 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_BeStunned@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_BeStunned@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_BeStunned::`scalar deleting destructor' in one object, combat_action_generic_response.obj, the object that also holds 0x00868390's own
//   function ?Clone@CCreatureAction_BeStunned@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00868390 stores CCreatureAction_BeStunned's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CCreatureAction_BeStunned_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BeStunned@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/86/CCreatureActionBeStunned_Clone_00868390.cpp"
