// CCreatureAction_JackShotFloat::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_JackShotFloat's vftable 0x012978A4
// Leaf: ??_GCCreatureAction_JackShotFloat@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009773E0, 30 bytes.
// Identity: retail RTTI places 0x009773E0 in slot 0 of CCreatureAction_JackShotFloat's vftable 0x012978A4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_JackShotFloat@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_JackShotFloat@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_JackShotFloat::`scalar deleting destructor' in one object, ai_state_group_jack_of_blades_stage1.obj, the object that also holds 0x00977530's own
//   function ?Clone@CCreatureAction_JackShotFloat@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00977530 stores CCreatureAction_JackShotFloat's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_JackShotFloat_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JackShotFloat@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/97/CCreatureActionJackShotFloat_Clone_00977530.cpp"
