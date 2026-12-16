// CCreatureStatsDef::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureStatsDef's vftable 0x012321AC
// Leaf: ??_GCCreatureStatsDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0044F90F, 34 bytes.
// Identity: retail RTTI places 0x0044F90F in slot 0 of CCreatureStatsDef's vftable 0x012321AC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureStatsDef@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECCreatureStatsDef@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CCreatureStatsDef::`scalar deleting destructor' in one object, definition_manager.obj, the object that also holds 0x0044F8EB's own
//   function ?Alloc@CCreatureStatsDef@@SIPAVCDefClassBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0044F8EB stores CCreatureStatsDef's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?ScalarDeletingDestructor@CCreatureStatsDef@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/44/CCreatureStatsDef_Alloc_0044f8eb.cpp"
