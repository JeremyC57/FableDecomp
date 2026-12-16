// CCreatureAction_UnsheatheItemFromInventory::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_UnsheatheItemFromInventory's vftable 0x0125CCBC
// Leaf: ??_GCCreatureAction_UnsheatheItemFromInventory@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A08B0, 30 bytes.
// Identity: retail RTTI places 0x006A08B0 in slot 0 of CCreatureAction_UnsheatheItemFromInventory's vftable 0x0125CCBC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_UnsheatheItemFromInventory@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_UnsheatheItemFromInventory@@UAEPAXI@Z` (the vftable-slot alias) in Ego_r and FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_UnsheatheItemFromInventory::`scalar deleting destructor' in one object, creature_action_use.obj, the object that also holds 0x0069F0F0's own
//   function ??0CCreatureAction_UnsheatheItemFromInventory@@QAE@AAVCThingCreatureBase@@ABVCCharString@@AAVCThing@@JJPAVCCreatureActionBase@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0069F0F0 stores CCreatureAction_UnsheatheItemFromInventory's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R1 (PLAN3 E1): was ?CCreatureAction_UnsheatheItemFromInventory_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UnsheatheItemFromInventory@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/69/CCreatureActionUnsheatheItemFromInventory_CCreatureActionUnsheatheItemFromInventory_0069f0f0.cpp"
