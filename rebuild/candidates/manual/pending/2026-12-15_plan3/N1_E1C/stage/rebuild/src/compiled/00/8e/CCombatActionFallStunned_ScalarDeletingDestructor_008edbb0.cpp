// CCombatAction_FallStunned::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatAction_FallStunned's vftable 0x012880E4
// Leaf: ??_GCCombatAction_FallStunned@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EDBB0, 30 bytes.
// Identity: retail RTTI places 0x008EDBB0 in slot 0 of CCombatAction_FallStunned's vftable 0x012880E4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatAction_FallStunned@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCombatAction_FallStunned@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCombatAction_FallStunned::`scalar deleting destructor' in one object, combat_action_stunned.obj, the object that also holds 0x008EDC10's own
//   function ?Clone@CCombatAction_FallStunned@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008EDC10 stores CCombatAction_FallStunned's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCombatAction_FallStunned_scalar_deleting_destructor@@YIPAXPAVCCombatAction_FallStunned@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8e/CCombatActionFallStunned_Clone_008edc10.cpp"
