// CEnginePrimitiveManager2DAnimatedMeshes::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveManager2DAnimatedMeshes's vftable 0x012A7964
// Leaf: ??_GCEnginePrimitiveManager2DAnimatedMeshes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD86A0, 30 bytes: `call CEnginePrimitiveManagerAnimatedMeshesBase::~CEnginePrimitiveManagerAnimatedMeshesBase` (0x00BD7EF0), then operator delete when bit 0 is set.
// Identity: retail RTTI places 0x00BD86A0 in slot 0 of CEnginePrimitiveManager2DAnimatedMeshes's vftable 0x012A7964 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+8],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveManager2DAnimatedMeshes@@UAEPAXI@Z` in FableWin.pdb; `??_ECEnginePrimitiveManager2DAnimatedMeshes@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d.
// The derived destructor is compiler-generated: both PDBs' type records mark ~CEnginePrimitiveManager2DAnimatedMeshes compgenx (LF_ONEMETHOD attr 0x107; Ego_r TPI 0x5A1B3,
//   FableWin TPI 0x671AB; FableWin also keeps a public ??1 proc at 0x02E841D0, Ego_r none). So retail's deleting destructor calls the direct base's
//   destructor ??1CEnginePrimitiveManagerAnimatedMeshesBase@@UAE@XZ (0x00BD7EF0, the landed self) itself.
// Option S thin row (owner ruling 2026-11-24; the RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed constructor unit
//   0x00BD1F30 stores CEnginePrimitiveManager2DAnimatedMeshes's vftable and, with its destructor left implicit (P4A_E1N1), emits this destructor as a pick-any COMDAT whose bytes and
//   relocations equal retail's here; it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1N1 (PLAN4 E1 NEQ cluster a): was ?ScalarDeletingDestructor@CEnginePrimitiveManager2DAnimatedMeshes@@QAEPAXI@Z, a stand-in model calling ?Dtor@CEnginePrimitiveManager2DAnimatedMeshes@@QAEXXZ; the row-local model is gone with it.
#include "../src/compiled/00/bd/CEnginePrimitiveManager2DAnimatedMeshes_CEnginePrimitiveManager2DAnimatedMeshes_00bd1f30.cpp"
