// CAIStateGroup_GameMaster::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_GameMaster's vftable 0x0128BFC4
// Leaf: ??_GCAIStateGroup_GameMaster@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00900341, 28 bytes.
// Identity: retail RTTI places 0x00900341 in slot 0 of CAIStateGroup_GameMaster's vftable 0x0128BFC4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_GameMaster@@UAEPAXI@Z` in Ego_r and FableWin; `??_ECAIStateGroup_GameMaster@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CAIStateGroup_GameMaster::`scalar deleting destructor' in one object, ai_brain_tables.obj, the object that also holds 0x009025C7's own
//   function ?Alloc@CAIStateGroup_GameMaster@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x009025C7 stores CAIStateGroup_GameMaster's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CAIStateGroup_GameMaster_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupGameMaster_Alloc_009025c7.cpp"
