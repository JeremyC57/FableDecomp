// CCreatureAction_ScorpionRecover::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_ScorpionRecover's vftable 0x01286724
// Leaf: ??_GCCreatureAction_ScorpionRecover@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4CE0, 30 bytes.
// Identity: retail RTTI places 0x008E4CE0 in slot 0 of CCreatureAction_ScorpionRecover's vftable 0x01286724 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_ScorpionRecover@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_ScorpionRecover@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_ScorpionRecover::`scalar deleting destructor' in one object, creature_modes.obj, the object that also holds 0x008E5000's own
//   function ?Clone@CCreatureAction_ScorpionRecover@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008E5000 stores CCreatureAction_ScorpionRecover's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_ScorpionRecover_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionRecover@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8e/CCreatureActionScorpionRecover_Clone_008e5000.cpp"
