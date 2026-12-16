// CCombatAction_RecoverFromDazed::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatAction_RecoverFromDazed's vftable 0x01285C94
// Leaf: ??_GCCombatAction_RecoverFromDazed@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4BE0, 30 bytes.
// Identity: retail RTTI places 0x008E4BE0 in slot 0 of CCombatAction_RecoverFromDazed's vftable 0x01285C94 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatAction_RecoverFromDazed@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCombatAction_RecoverFromDazed@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCombatAction_RecoverFromDazed::`scalar deleting destructor' in one object, creature_modes.obj, the object that also holds 0x008E4E00's own
//   function ?Clone@CCombatAction_RecoverFromDazed@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008E4E00 stores CCombatAction_RecoverFromDazed's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCombatAction_RecoverFromDazed_scalar_deleting_destructor@@YIPAXPAVCCombatAction_RecoverFromDazed@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8e/CCombatActionRecoverFromDazed_Clone_008e4e00.cpp"
