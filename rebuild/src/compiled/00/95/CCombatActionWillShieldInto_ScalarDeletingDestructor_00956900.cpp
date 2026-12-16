// CCombatAction_WillShieldInto::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatAction_WillShieldInto's vftable 0x0129461C
// Leaf: ??_GCCombatAction_WillShieldInto@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00956900, 30 bytes.
// Identity: retail RTTI places 0x00956900 in slot 0 of CCombatAction_WillShieldInto's vftable 0x0129461C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatAction_WillShieldInto@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCombatAction_WillShieldInto@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCombatAction_WillShieldInto::`scalar deleting destructor' in one object, ai_state_group_maze.obj, the object that also holds 0x00956990's own
//   function ?Clone@CCombatAction_WillShieldInto@@EBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00956990 stores CCombatAction_WillShieldInto's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCombatAction_WillShieldInto_scalar_deleting_destructor@@YIPAXPAVCCombatAction_WillShieldInto@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/95/CCombatActionWillShieldInto_Clone_00956990.cpp"
