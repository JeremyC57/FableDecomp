// CEnginePrimitiveOcclusionManager::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveOcclusionManager's vftable 0x012A124C
// Leaf: ??_GCEnginePrimitiveOcclusionManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2FAF0, 30 bytes.
// Identity: retail RTTI places 0x00B2FAF0 in slot 0 of CEnginePrimitiveOcclusionManager's vftable 0x012A124C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveOcclusionManager@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECEnginePrimitiveOcclusionManager@@UAEPAXI@Z` (the vftable-slot alias) in Ego_r and FableWin.
// Unit: Ego_r and FableWin both list CEnginePrimitiveOcclusionManager::`scalar deleting destructor' in one object, engine_primitive_occlusion.obj, the object that also holds 0x00B2F760's own
//   function ??0CEnginePrimitiveOcclusionManager@@QAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00B2F760 stores CEnginePrimitiveOcclusionManager's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CEnginePrimitiveOcclusionManager_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveOcclusionManager@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/b2/CEnginePrimitiveOcclusionManager_CEnginePrimitiveOcclusionManager_00b2f760.cpp"
