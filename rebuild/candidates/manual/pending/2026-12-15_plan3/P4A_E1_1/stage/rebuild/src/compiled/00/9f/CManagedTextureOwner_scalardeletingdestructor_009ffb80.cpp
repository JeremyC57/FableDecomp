// CManagedTextureOwner::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CManagedTextureOwner's vftable 0x0129C848
// Leaf: ??_GCManagedTextureOwner@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FFB80, 30 bytes.
// Identity: retail RTTI places 0x009FFB80 in slot 0 of CManagedTextureOwner's vftable 0x0129C848 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCManagedTextureOwner@@UAEPAXI@Z` in FableWin; `??_ECManagedTextureOwner@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r lists no scalar deleting destructor proc for CManagedTextureOwner; FableWin lists it in engine_surface_composition_manager.obj, the object that also holds 0x00B2D9F0's own function.
//   0x00B2D9F0's own function is ?UpdateDiskCache@CEngineSurfaceCompositionManager@@QAEXABV?$CArray@VCEngineTextureMorph@@@@_NMPBV?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00B2D9F0 stores CManagedTextureOwner's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1_1 (PLAN3 E1): was ?ScalarDeletingDestructor@CManagedTextureOwner@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/b2/CEngineSurfaceCompositionManager_UpdateDiskCache_00b2d9f0.cpp"
