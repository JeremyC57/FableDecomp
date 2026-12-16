// CCreatureAction_BlockBroken::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_BlockBroken's vftable 0x01267104
// Leaf: ??_GCCreatureAction_BlockBroken@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00739CC0, 30 bytes.
// Identity: retail RTTI places 0x00739CC0 in slot 0 of CCreatureAction_BlockBroken's vftable 0x01267104 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_BlockBroken@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_BlockBroken@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_BlockBroken::`scalar deleting destructor' in one object, tc_combat.obj, the object that also holds 0x00739A00's own
//   function ??0CCreatureAction_BlockBroken@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00739A00 stores CCreatureAction_BlockBroken's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?ScalarDeletingDestructor@CCreatureAction_BlockBroken@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `?ScalarDeletingDestructor@CCreatureAction_BlockBroken@@QAEPAXI@Z`); the row-local model is gone with it.
#include "../src/compiled/00/73/CCreatureActionBlockBroken_CCreatureActionBlockBroken_00739a00.cpp"
