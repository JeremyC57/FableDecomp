// CCreatureAction_CastStrengthMultiStrikeProper::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_CastStrengthMultiStrikeProper's vftable 0x012877A4
// Leaf: ??_GCCreatureAction_CastStrengthMultiStrikeProper@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E6E90, 30 bytes.
// Identity: retail RTTI places 0x008E6E90 in slot 0 of CCreatureAction_CastStrengthMultiStrikeProper's vftable 0x012877A4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_CastStrengthMultiStrikeProper@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_CastStrengthMultiStrikeProper@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_CastStrengthMultiStrikeProper::`scalar deleting destructor' in one object, combat_action_hero_special_moves.obj, the object that also holds 0x008E6F50's own
//   function ?Clone@CCreatureAction_CastStrengthMultiStrikeProper@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008E6F50 stores CCreatureAction_CastStrengthMultiStrikeProper's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_CastStrengthMultiStrikeProper_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastStrengthMultiStrikeProper@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8e/CCreatureActionCastStrengthMultiStrikeProper_Clone_008e6f50.cpp"
