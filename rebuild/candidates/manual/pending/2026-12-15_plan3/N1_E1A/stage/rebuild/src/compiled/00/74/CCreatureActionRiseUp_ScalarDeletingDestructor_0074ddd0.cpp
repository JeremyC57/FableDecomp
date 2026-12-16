// CCreatureAction_RiseUp::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_RiseUp's vftable 0x01268C9C
// Leaf: ??_GCCreatureAction_RiseUp@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074DDD0, 30 bytes.
// Identity: retail RTTI places 0x0074DDD0 in slot 0 of CCreatureAction_RiseUp's vftable 0x01268C9C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_RiseUp@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_RiseUp@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_RiseUp::`scalar deleting destructor' in one object, tc_creature_generator.obj, the object that also holds 0x0074DF10's own
//   function ?Clone@CCreatureAction_RiseUp@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0074DF10 stores CCreatureAction_RiseUp's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CCreatureAction_RiseUp_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_RiseUp@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/74/CCreatureActionRiseUp_Clone_0074df10.cpp"
