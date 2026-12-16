// CCreatureAction_PlayAnimation::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_PlayAnimation's vftable 0x01273A0C
// Leaf: ??_GCCreatureAction_PlayAnimation@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084AAC0, 30 bytes.
// Identity: retail RTTI places 0x0084AAC0 in slot 0 of CCreatureAction_PlayAnimation's vftable 0x01273A0C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_PlayAnimation@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_PlayAnimation@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_PlayAnimation::`scalar deleting destructor' in one object, creature_action.obj, the object that also holds 0x00843A80's own
//   function ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@MABVCSoundPair@@_N33JJ@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00843A80 stores CCreatureAction_PlayAnimation's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R1 (PLAN3 E1): was ?CCreatureAction_PlayAnimation_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_PlayAnimation@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/84/CCreatureActionPlayAnimation_CCreatureActionPlayAnimation_00843a80.cpp"
