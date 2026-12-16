// CCombatSequence_WillPhysicalShieldNonMelee::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatSequence_WillPhysicalShieldNonMelee's vftable 0x0127A3B4
// Leaf: ??_GCCombatSequence_WillPhysicalShieldNonMelee@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B5530, 30 bytes.
// Identity: retail RTTI places 0x008B5530 in slot 0 of CCombatSequence_WillPhysicalShieldNonMelee's vftable 0x0127A3B4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatSequence_WillPhysicalShieldNonMelee@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCombatSequence_WillPhysicalShieldNonMelee@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCombatSequence_WillPhysicalShieldNonMelee::`scalar deleting destructor' in one object, combat_sequence.obj, the object that also holds 0x008B64D0's own
//   function ?Create@CCombatSequence_WillPhysicalShieldNonMelee@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008B64D0 stores CCombatSequence_WillPhysicalShieldNonMelee's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CCombatSequence_WillPhysicalShieldNonMelee_scalar_deleting_destructor@@YIPAXPAUCCombatSequence_WillPhysicalShieldNonMelee@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8b/global_AllocCCombatSequenceWillPhysicalShieldNonMelee_008b64d0.cpp"
