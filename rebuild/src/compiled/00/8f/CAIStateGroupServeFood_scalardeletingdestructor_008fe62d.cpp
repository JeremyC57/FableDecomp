// CAIStateGroup_ServeFood::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CAIStateGroup_ServeFood's vftable 0x0128AA1C
// Leaf: ??_GCAIStateGroup_ServeFood@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FE62D, 28 bytes.
// Identity: retail RTTI places 0x008FE62D in slot 0 of CAIStateGroup_ServeFood's vftable 0x0128AA1C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCAIStateGroup_ServeFood@@UAEPAXI@Z` in FableWin; `??_ECAIStateGroup_ServeFood@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r lists no scalar deleting destructor proc for CAIStateGroup_ServeFood; FableWin lists it in ai_brain_tables.obj, the object that also holds 0x00901A49's own function.
//   0x00901A49's own function is ?Alloc@CAIStateGroup_ServeFoodAtTavern@@SIPAVCAIStateGroupBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00901A49 stores CAIStateGroup_ServeFood's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1_1 (PLAN3 E1): was ?CAIStateGroup_ServeFood_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/90/CAIStateGroupServeFoodAtTavern_Alloc_00901a49.cpp"
