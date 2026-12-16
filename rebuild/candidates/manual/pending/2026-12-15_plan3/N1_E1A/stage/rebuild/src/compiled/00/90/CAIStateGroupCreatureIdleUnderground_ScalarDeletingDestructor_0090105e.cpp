// CAIStateGroup_CreatureIdleUnderground::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_CreatureIdleUnderground's vftable 0x0128A634
// Leaf: ??_GCAIStateGroup_CreatureIdleUnderground@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090105E, 28 bytes.
// Identity: retail RTTI places 0x0090105E in slot 0 of CAIStateGroup_CreatureIdleUnderground's vftable 0x0128A634 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_CreatureIdleUnderground@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECAIStateGroup_CreatureIdleUnderground@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CAIStateGroup_CreatureIdleUnderground::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x0090103A's own
//   function ?Alloc@CAIStateGroup_CreatureIdleUnderground@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0090103A stores CAIStateGroup_CreatureIdleUnderground's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CAIStateGroup_CreatureIdleUnderground_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupCreatureIdleUnderground_Alloc_0090103a.cpp"
