// CEngineInternalPrimitiveOcclusionBase::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEngineInternalPrimitiveOcclusionBase's vftable 0x012A3ED4
// Leaf: ??_GCEngineInternalPrimitiveOcclusionBase@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /d2inlT200
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9C6F0, 30 bytes.
// Identity: retail RTTI places 0x00B9C6F0 in slot 0 of CEngineInternalPrimitiveOcclusionBase's vftable 0x012A3ED4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEngineInternalPrimitiveOcclusionBase@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECEngineInternalPrimitiveOcclusionBase@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r lists no scalar deleting destructor proc for CEngineInternalPrimitiveOcclusionBase; FableWin lists it in engine_primitive_manager_animated_meshes.obj (0x00BA0FC0's own function sits in engine_primitive_manager_static_meshes.obj).
//   0x00BA0FC0's own function is ?AddStaticMesh@CEnginePrimitiveManagerStaticMeshesBase@@QAE?AVCEnginePrimitiveHandle@@PBVC3DMeshInfo@@0ABVCMatrix3x4@@MABVCEngineFadeDistance@@JABVCRGBColour@@JM_NK@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00BA0FC0 stores CEngineInternalPrimitiveOcclusionBase's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1_1 (PLAN3 E1): was ?CEngineInternalPrimitiveOcclusionBase_scalar_deleting_destructor@@YIPAXPAVCEngineInternalPrimitiveOcclusionBase@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#include "../src/compiled/00/ba/CEnginePrimitiveManagerStaticMeshesBase_AddStaticMesh_00ba0fc0.cpp"
