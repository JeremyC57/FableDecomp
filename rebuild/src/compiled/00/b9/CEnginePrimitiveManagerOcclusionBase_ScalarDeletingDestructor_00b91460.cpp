// CEnginePrimitiveManagerOcclusionBase::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveManagerOcclusionBase's vftable 0x012A3E14
// Leaf: ??_GCEnginePrimitiveManagerOcclusionBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B91460, 30 bytes.
// Identity: retail RTTI places 0x00B91460 in slot 0 of CEnginePrimitiveManagerOcclusionBase's vftable 0x012A3E14 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveManagerOcclusionBase@@UAEPAXI@Z` in FableWin; `??_ECEnginePrimitiveManagerOcclusionBase@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CEnginePrimitiveManagerOcclusionBase::`scalar deleting destructor' in one object, engine_primitive_manager_occlusion_base.obj, the object that also holds 0x00B90270's own
//   function ??0CEnginePrimitiveManagerOcclusionBase@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00B90270 stores CEnginePrimitiveManagerOcclusionBase's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CEnginePrimitiveManagerOcclusionBase_scalar_deleting_destructor@@YIPAXPAUCEnginePrimitiveManagerOcclusionBase@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/b9/CEnginePrimitiveManagerOcclusionBase_CEnginePrimitiveManagerOcclusionBase_00b90270.cpp"
