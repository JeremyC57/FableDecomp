// CAIStateGroup_HandyMan::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_HandyMan's vftable 0x01289CA0
// Leaf: ??_GCAIStateGroup_HandyMan@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00900313, 28 bytes.
// Identity: retail RTTI places 0x00900313 in slot 0 of CAIStateGroup_HandyMan's vftable 0x01289CA0 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_HandyMan@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECAIStateGroup_HandyMan@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CAIStateGroup_HandyMan::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x009002EF's own
//   function ?Alloc@CAIStateGroup_HandyMan@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x009002EF stores CAIStateGroup_HandyMan's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CAIStateGroup_HandyMan_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupHandyMan_Alloc_009002ef.cpp"
