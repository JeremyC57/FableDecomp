// CEnginePrimitiveManager::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveManager's vftable 0x012A53E8
// Leaf: ??_GCEnginePrimitiveManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BACDE0, 30 bytes.
// Identity: retail RTTI places 0x00BACDE0 in slot 0 of CEnginePrimitiveManager's vftable 0x012A53E8 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveManager@@UAEPAXI@Z` in FableWin; `??_ECEnginePrimitiveManager@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CEnginePrimitiveManager::`scalar deleting destructor' in one object, engine_primitive_manager.obj, the object that also holds 0x00BACDB0's own
//   function ??0CEnginePrimitiveManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00BACDB0 stores CEnginePrimitiveManager's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?ScalarDeletingDestructor@CEnginePrimitiveManager@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/ba/CEnginePrimitiveManager_CEnginePrimitiveManager_00bacdb0.cpp"
