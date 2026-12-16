// CCreatureAction_DragonRoar::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_DragonRoar's vftable 0x012937EC
// Leaf: ??_GCCreatureAction_DragonRoar@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953920, 30 bytes.
// Identity: retail RTTI places 0x00953920 in slot 0 of CCreatureAction_DragonRoar's vftable 0x012937EC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_DragonRoar@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureAction_DragonRoar@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureAction_DragonRoar::`scalar deleting destructor' in one object, ai_state_group_dragon.obj, the object that also holds 0x00953B30's own
//   function ?Clone@CCreatureAction_DragonRoar@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00953B30 stores CCreatureAction_DragonRoar's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_DragonRoar_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonRoar@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/95/CCreatureActionDragonRoar_Clone_00953b30.cpp"
