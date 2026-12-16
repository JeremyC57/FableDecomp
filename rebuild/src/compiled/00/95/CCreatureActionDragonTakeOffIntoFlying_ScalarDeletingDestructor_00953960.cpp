// CCreatureAction_DragonTakeOffIntoFlying::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_DragonTakeOffIntoFlying's vftable 0x01293A7C
// Leaf: ??_GCCreatureAction_DragonTakeOffIntoFlying@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953960, 30 bytes.
// Identity: retail RTTI places 0x00953960 in slot 0 of CCreatureAction_DragonTakeOffIntoFlying's vftable 0x01293A7C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_DragonTakeOffIntoFlying@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_DragonTakeOffIntoFlying@@UAEPAXI@Z` (the vftable-slot alias) in Ego_r and FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_DragonTakeOffIntoFlying::`scalar deleting destructor' in one object, ai_state_group_dragon.obj, the object that also holds 0x00953BC0's own
//   function ??0CCreatureAction_DragonTakeOffIntoFlying@@QAE@ABV0@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00953BC0 stores CCreatureAction_DragonTakeOffIntoFlying's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CCreatureAction_DragonTakeOffIntoFlying_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonTakeOffIntoFlying@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/95/CCreatureActionDragonTakeOffIntoFlying_CCreatureActionDragonTakeOffIntoFlying_00953bc0.cpp"
