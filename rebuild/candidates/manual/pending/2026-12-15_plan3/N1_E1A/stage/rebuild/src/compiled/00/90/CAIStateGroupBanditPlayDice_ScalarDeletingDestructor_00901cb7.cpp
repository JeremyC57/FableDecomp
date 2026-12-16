// CAIStateGroup_BanditPlayDice::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_BanditPlayDice's vftable 0x0128AD54
// Leaf: ??_GCAIStateGroup_BanditPlayDice@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00901CB7, 28 bytes.
// Identity: retail RTTI places 0x00901CB7 in slot 0 of CAIStateGroup_BanditPlayDice's vftable 0x0128AD54 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_BanditPlayDice@@UAEPAXI@Z` in FableWin; `??_ECAIStateGroup_BanditPlayDice@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CAIStateGroup_BanditPlayDice::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x00901C93's own
//   function ?Alloc@CAIStateGroup_BanditPlayDice@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00901C93 stores CAIStateGroup_BanditPlayDice's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CAIStateGroup_BanditPlayDice_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupBanditPlayDice_Alloc_00901c93.cpp"
