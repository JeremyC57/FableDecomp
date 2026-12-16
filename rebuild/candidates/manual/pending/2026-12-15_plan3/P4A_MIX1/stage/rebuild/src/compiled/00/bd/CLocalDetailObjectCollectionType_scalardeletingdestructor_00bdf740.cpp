// CLocalDetailObjectCollectionType::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CLocalDetailObjectCollectionType's vftable 0x012A7D94
// Leaf: ??_GCLocalDetailObjectCollectionType@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDF740, 30 bytes.
// Identity: retail RTTI places 0x00BDF740 in slot 0 of CLocalDetailObjectCollectionType's vftable 0x012A7D94 (rebuild/manifest/rtti-vtables.tsv), the
//   table's only slot. The body is scalar (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings:
//   `??_GCLocalDetailObjectCollectionType@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECLocalDetailObjectCollectionType@@UAEPAXI@Z` (the
//   vftable-slot alias) in FableWin.
// Option S thin row (owner ruling 2026-11-24; the RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed unit 0x00BDD6B0
//   (CLocalDetailObjectCollectionType's default constructor) stores the class's vftable and emits this destructor (the empty virtual destructor, which
//   calls ~CBaseClassNonCopyable) as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included below with no code of its own,
//   and compiled with that unit's catalog flags (P4A_E1U: NOHOME_EQ, vtgate2 OK on the emitter).
// Naming kit P4A_MIX1 (PLAN3 E1): was ?ScalarDeletingDestructor@CLocalDetailObjectCollectionType@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (no Leaf line); the row-local model is gone with it.
#include "../src/compiled/00/bd/CLocalDetailObjectCollectionType_CLocalDetailObjectCollectionType_00bdd6b0.cpp"
