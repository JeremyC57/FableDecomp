// CEngineScene::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEngineScene's vftable 0x012A3E68
// Leaf: ??_GCEngineScene@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98A10, 30 bytes.
// Identity: retail RTTI places 0x00B98A10 in slot 0 of CEngineScene's vftable 0x012A3E68 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEngineScene@@UAEPAXI@Z` in Ego_r; `??_ECEngineScene@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list CEngineScene::`scalar deleting destructor' in one object, engine_scene_grid.obj, the object that also holds 0x00B94B50's own
//   function ??1CEngineScene@@UAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00B94B50 stores CEngineScene's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R2 (PLAN3 E1): was ?ScalarDeletingDestructor@CEngineScene@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/b9/CEngineScene_CEngineScene_00b94b50.cpp"
