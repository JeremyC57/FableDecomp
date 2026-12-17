// CCreatureAction_UnsheatheWeapons::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_UnsheatheWeapons's vftable 0x0127B1B4
// Leaf: ??_GCCreatureAction_UnsheatheWeapons@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B8820, 30 bytes.
// Identity: retail RTTI places 0x008B8820 in slot 0 of CCreatureAction_UnsheatheWeapons's vftable 0x0127B1B4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_UnsheatheWeapons@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_UnsheatheWeapons@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r lists it in combat_action.obj, the object that also holds 0x008B8590's own function; FableWin lists it in combat_action_summoner.obj (0x008B8590's own function sits in combat_action.obj).
//   0x008B8590's own function is ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008B8590 stores CCreatureAction_UnsheatheWeapons's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1_1 (PLAN3 E1): was ?CCreatureAction_UnsheatheWeapons_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UnsheatheWeapons@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8b/CCreatureActionUnsheatheWeapons_CCreatureActionUnsheatheWeapons_008b8590.cpp"
