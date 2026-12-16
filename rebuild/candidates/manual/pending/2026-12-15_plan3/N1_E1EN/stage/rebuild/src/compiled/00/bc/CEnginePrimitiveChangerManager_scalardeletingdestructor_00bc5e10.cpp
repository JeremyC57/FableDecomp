// CEnginePrimitiveChangerManager::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveChangerManager's vftable 0x012A65D4
// Leaf: ??_GCEnginePrimitiveChangerManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC5E10, 30 bytes: call 0x0099A300 (~CBaseClassNonCopyable; the class's implicit destructor and its
//   bases' are inline), the flag test, operator delete, `ret 4`.
// Identity: retail RTTI places 0x00BC5E10 in slot 0 of CEnginePrimitiveChangerManager's vftable 0x012A65D4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar,
//   so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveChangerManager@@UAEPAXI@Z` in FableWin; `??_ECEnginePrimitiveChangerManager@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CEnginePrimitiveChangerManager::`scalar deleting destructor' in one object, the object that also holds 0x00BC5570's own
//   function ??0CEnginePrimitiveChangerManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z.
// Option S thin row (owner ruling 2026-11-24; EXTRA_RULES 2026-12-15, K02): the landed unit 0x00BC5570 stores CEnginePrimitiveChangerManager's vftable and,
//   with the implicit destructors of kit N1_E1EN, emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1EN (PLAN3 E1): was ?ScalarDeletingDestructor@CEnginePrimitiveChangerManager@@QAEPAXI@Z, a stand-in model of the deleting destructor; the row-local model is gone with it.
#include "../src/compiled/00/bc/CEnginePrimitiveChangerManager_CEnginePrimitiveChangerManager_00bc5570.cpp"
