// CAIStateGroup_FireflyWander::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_FireflyWander's vftable 0x01289578
// Leaf: ??_GCAIStateGroup_FireflyWander@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FF832, 28 bytes.
// Identity: retail RTTI places 0x008FF832 in slot 0 of CAIStateGroup_FireflyWander's vftable 0x01289578 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_FireflyWander@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECAIStateGroup_FireflyWander@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CAIStateGroup_FireflyWander::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x008FF80E's own
//   function ?Alloc@CAIStateGroup_FireflyWander@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x008FF80E stores CAIStateGroup_FireflyWander's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CAIStateGroup_FireflyWander_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/8f/CAIStateGroupFireflyWander_Alloc_008ff80e.cpp"
