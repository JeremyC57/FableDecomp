// CCreatureAction_PickupGameObject::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_PickupGameObject's vftable 0x01270C3C
// Leaf: ??_GCCreatureAction_PickupGameObject@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007EB0E0, 43 bytes.
// Identity: retail RTTI places 0x007EB0E0 in slot 0 of CCreatureAction_PickupGameObject's vftable 0x01270C3C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_PickupGameObject@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_PickupGameObject@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_PickupGameObject::`scalar deleting destructor' in one object, tc_action_use_pick_up.obj, the object that also holds 0x007EB030's own
//   function ??0CCreatureAction_PickupGameObject@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x007EB030 stores CCreatureAction_PickupGameObject's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CCreatureAction_PickupGameObject_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/7e/CCreatureActionPickupGameObject_CCreatureActionPickupGameObject_007eb030.cpp"
