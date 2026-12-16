// CCreatureAction_SheatheItemToInventory_ForUnholyPower::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_SheatheItemToInventory_ForUnholyPower's vftable 0x0125CB9C
// Leaf: ??_GCCreatureAction_SheatheItemToInventory_ForUnholyPower@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A0990, 30 bytes.
// Identity: retail RTTI places 0x006A0990 in slot 0 of CCreatureAction_SheatheItemToInventory_ForUnholyPower's vftable 0x0125CB9C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_SheatheItemToInventory_ForUnholyPower@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_SheatheItemToInventory_ForUnholyPower@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_SheatheItemToInventory_ForUnholyPower::`scalar deleting destructor' in one object, creature_action_use.obj, the object that also holds 0x0069F0C0's own
//   function ??0CCreatureAction_SheatheItemToInventory_ForUnholyPower@@QAE@AAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0069F0C0 stores CCreatureAction_SheatheItemToInventory_ForUnholyPower's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?ScalarDeletingDestructor@CCreatureAction_SheatheItemToInventory_ForUnholyPower@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/69/CCreatureActionSheatheItemToInventoryForUnholyPower_CCreatureActionSheatheItemToInventoryForUnholyPo_0069f0c0.cpp"
