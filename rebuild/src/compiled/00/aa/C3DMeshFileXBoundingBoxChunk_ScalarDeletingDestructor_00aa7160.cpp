// C3DMeshFileXBoundingBoxChunk::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of C3DMeshFileXBoundingBoxChunk's vftable 0x0129E2FC
// Leaf: ??_GC3DMeshFileXBoundingBoxChunk@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA7160, 30 bytes.
// Identity: retail RTTI places 0x00AA7160 in slot 0 of C3DMeshFileXBoundingBoxChunk's vftable 0x0129E2FC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GC3DMeshFileXBoundingBoxChunk@@UAEPAXI@Z` in FableWin; `??_EC3DMeshFileXBoundingBoxChunk@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list C3DMeshFileXBoundingBoxChunk::`scalar deleting destructor' in one object, lib_3d_mesh_file_extras.obj, the object that also holds 0x00AA5C80's own
//   function ??0C3DMeshFileXLoader@@QAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00AA5C80 stores C3DMeshFileXBoundingBoxChunk's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?ScalarDeletingDestructor@C3DMeshFileXBoundingBoxChunk@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/aa/C3DMeshFileXLoader_C3DMeshFileXLoader_00aa5c80.cpp"
