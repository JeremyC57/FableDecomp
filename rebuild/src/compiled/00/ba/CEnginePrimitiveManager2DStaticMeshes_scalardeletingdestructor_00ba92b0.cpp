// CEnginePrimitiveManager2DStaticMeshes::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveManager2DStaticMeshes's vftable 0x012A5160
// Leaf: ??_GCEnginePrimitiveManager2DStaticMeshes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BA92B0, 30 bytes: `call CEnginePrimitiveManagerStaticMeshesBase::~CEnginePrimitiveManagerStaticMeshesBase` (0x00BA8C70), then operator delete when bit 0 is set.
// Identity: retail RTTI places 0x00BA92B0 in slot 0 of CEnginePrimitiveManager2DStaticMeshes's vftable 0x012A5160 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+8],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveManager2DStaticMeshes@@UAEPAXI@Z` in FableWin.pdb; `??_ECEnginePrimitiveManager2DStaticMeshes@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// The derived destructor is compiler-generated: both PDBs' type records mark ~CEnginePrimitiveManager2DStaticMeshes compgenx (LF_ONEMETHOD attr 0x107; Ego_r TPI 0x5A38A,
//   FableWin TPI 0x673E6; FableWin also keeps a public ??1 proc at 0x02EA25A0, Ego_r none). So retail's deleting destructor calls the direct base's
//   destructor ??1CEnginePrimitiveManagerStaticMeshesBase@@UAE@XZ (0x00BA8C70, the landed self) itself.
// Option S thin row (owner ruling 2026-11-24; the RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed constructor unit
//   0x00BA1AC0 stores CEnginePrimitiveManager2DStaticMeshes's vftable and, with its destructor left implicit (P4A_E1N1), emits this destructor as a pick-any COMDAT whose bytes and
//   relocations equal retail's here; it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1N1 (PLAN4 E1 NEQ cluster a): was ?ScalarDeletingDestructor@CEnginePrimitiveManager2DStaticMeshes@@QAEPAXI@Z, a stand-in model calling ?Dtor@CEnginePrimitiveManager2DStaticMeshes@@QAEXXZ; the row-local model is gone with it.
#include "../src/compiled/00/ba/CEnginePrimitiveManager2DStaticMeshes_CEnginePrimitiveManager2DStaticMeshes_00ba1ac0.cpp"
