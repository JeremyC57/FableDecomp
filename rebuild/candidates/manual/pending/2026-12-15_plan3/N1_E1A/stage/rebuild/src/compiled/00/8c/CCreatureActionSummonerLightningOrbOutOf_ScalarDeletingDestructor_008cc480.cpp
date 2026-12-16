// CCreatureAction_SummonerLightningOrbOutOf::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_SummonerLightningOrbOutOf's vftable 0x01283234
// Leaf: ??_GCCreatureAction_SummonerLightningOrbOutOf@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CC480, 30 bytes.
// Identity: retail RTTI places 0x008CC480 in slot 0 of CCreatureAction_SummonerLightningOrbOutOf's vftable 0x01283234 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_SummonerLightningOrbOutOf@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_SummonerLightningOrbOutOf@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_SummonerLightningOrbOutOf::`scalar deleting destructor' in one object, combat_action_summoner.obj, the object that also holds 0x008CBE10's own
//   function ??0CCreatureAction_SummonerLightningOrbOutOf@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008CBE10 stores CCreatureAction_SummonerLightningOrbOutOf's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CCreatureAction_SummonerLightningOrbOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerLightningOrbOutOf@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8c/CCreatureActionSummonerLightningOrbOutOf_CCreatureActionSummonerLightningOrbOutOf_008cbe10.cpp"
