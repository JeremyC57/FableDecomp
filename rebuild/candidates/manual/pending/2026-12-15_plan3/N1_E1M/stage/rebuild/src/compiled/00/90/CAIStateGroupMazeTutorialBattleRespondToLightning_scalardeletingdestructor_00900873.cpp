// CAIStateGroup_MazeTutorialBattleRespondToLightning::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_MazeTutorialBattleRespondToLightning's vftable 0x0128C314
// Leaf: ??_GCAIStateGroup_MazeTutorialBattleRespondToLightning@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00900873, 28 bytes.
// Identity: retail RTTI places 0x00900873 in slot 0 of CAIStateGroup_MazeTutorialBattleRespondToLightning's vftable 0x0128C314 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_MazeTutorialBattleRespondToLightning@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECAIStateGroup_MazeTutorialBattleRespondToLightning@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CAIStateGroup_MazeTutorialBattleRespondToLightning::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x0090279B's own
//   function ?Alloc@CAIStateGroup_MazeTutorialBattleRespondToLightning@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0090279B stores CAIStateGroup_MazeTutorialBattleRespondToLightning's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1M (PLAN3 E1): was ?CAIStateGroup_MazeTutorialBattleRespondToLightning_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupMazeTutorialBattleRespondToLightning_Alloc_0090279b.cpp"
