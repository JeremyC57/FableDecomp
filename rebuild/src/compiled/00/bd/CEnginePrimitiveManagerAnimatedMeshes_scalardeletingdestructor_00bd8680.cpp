// CEnginePrimitiveManagerAnimatedMeshes::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveManagerAnimatedMeshes's vftable 0x012A7914
// Leaf: ??_GCEnginePrimitiveManagerAnimatedMeshes@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD8680, 30 bytes: `call CEnginePrimitiveManagerAnimatedMeshesBase::~CEnginePrimitiveManagerAnimatedMeshesBase` (0x00BD7EF0), then operator delete when bit 0 is set.
// Identity: retail RTTI places 0x00BD8680 in slot 0 of CEnginePrimitiveManagerAnimatedMeshes's vftable 0x012A7914 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+8],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveManagerAnimatedMeshes@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECEnginePrimitiveManagerAnimatedMeshes@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.pdb.
// The derived destructor is compiler-generated: both PDBs' type records mark ~CEnginePrimitiveManagerAnimatedMeshes compgenx (LF_ONEMETHOD attr 0x107; Ego_r TPI 0x5A1AA,
//   FableWin TPI 0x6719A; FableWin also keeps a public ??1 proc at 0x02E840D0, Ego_r none). So retail's deleting destructor calls the direct base's
//   destructor ??1CEnginePrimitiveManagerAnimatedMeshesBase@@UAE@XZ (0x00BD7EF0, the landed self) itself.
// Option S thin row (owner ruling 2026-11-24; the RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed constructor unit
//   0x00BD1EF0 stores CEnginePrimitiveManagerAnimatedMeshes's vftable and, with its destructor left implicit (P4A_E1N1), emits this destructor as a pick-any COMDAT whose bytes and
//   relocations equal retail's here; it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1N1 (PLAN4 E1 NEQ cluster a): was ?CEnginePrimitiveManagerAnimatedMeshes_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerAnimatedMeshes@@HI@Z, a stand-in model calling ?CEnginePrimitiveManagerAnimatedMeshes_dtor@@YIXPAVCEnginePrimitiveManagerAnimatedMeshes@@@Z; the row-local model is gone with it.
#include "../src/compiled/00/bd/CEnginePrimitiveManagerAnimatedMeshes_CEnginePrimitiveManagerAnimatedMeshes_00bd1ef0.cpp"
