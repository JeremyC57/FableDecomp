// CCreatureAction_HobbeLungeAttack::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_HobbeLungeAttack's vftable 0x0128206C
// Leaf: ??_GCCreatureAction_HobbeLungeAttack@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C9D70, 30 bytes.
// Identity: retail RTTI places 0x008C9D70 in slot 0 of CCreatureAction_HobbeLungeAttack's vftable 0x0128206C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_HobbeLungeAttack@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_HobbeLungeAttack@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_HobbeLungeAttack::`scalar deleting destructor' in one object, combat_action_hobbe.obj, the object that also holds 0x008C9D90's own
//   function ?Clone@CCreatureAction_HobbeLungeAttack@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008C9D90 stores CCreatureAction_HobbeLungeAttack's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_HobbeLungeAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_HobbeLungeAttack@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8c/CCreatureActionHobbeLungeAttack_Clone_008c9d90.cpp"
