// CAIStateGroup_CreatureTakeCover::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_CreatureTakeCover's vftable 0x0128D54C
// Leaf: ??_GCAIStateGroup_CreatureTakeCover@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00903408, 28 bytes.
// Identity: retail RTTI places 0x00903408 in slot 0 of CAIStateGroup_CreatureTakeCover's vftable 0x0128D54C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_CreatureTakeCover@@UAEPAXI@Z` in FableWin; `??_ECAIStateGroup_CreatureTakeCover@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CAIStateGroup_CreatureTakeCover::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x009033E4's own
//   function ?Alloc@CAIStateGroup_CreatureTakeCover@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x009033E4 stores CAIStateGroup_CreatureTakeCover's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CAIStateGroup_CreatureTakeCover_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupCreatureTakeCover_Alloc_009033e4.cpp"
