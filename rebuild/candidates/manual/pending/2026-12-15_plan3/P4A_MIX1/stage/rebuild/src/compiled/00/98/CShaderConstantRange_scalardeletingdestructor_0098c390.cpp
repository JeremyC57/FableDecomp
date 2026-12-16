// CShaderConstantRange::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CShaderConstantRange's vftable 0x0129A04C
// Leaf: ??_GCShaderConstantRange@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098C390, 30 bytes.
// Identity: retail RTTI places 0x0098C390 in slot 0 of CShaderConstantRange's vftable 0x0129A04C (rebuild/manifest/rtti-vtables.tsv), the table's only
//   slot. The body is scalar (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCShaderConstantRange@@UAEPAXI@Z` in
//   Ego_d (egod_carved_names.tsv); `??_ECShaderConstantRange@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Option S thin row (owner ruling 2026-11-24; the RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed unit 0x00987D50
//   (CShaderConstantRange's constructor) stores CShaderConstantRange's vftable and emits this destructor (the implicit virtual destructor, which calls
//   ~CBaseClass 0x0099A2E0) as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included below with no code of its own, and
//   compiled with that unit's catalog flags (P4A_E1U: NOHOME_EQ, vtgate2 OK on the emitter).
// Naming kit P4A_MIX1 (PLAN3 E1): was ?ScalarDeletingDestructor@CShaderConstantRange@@QAEPAXI@Z, a stand-in model of the deleting destructor (no Leaf
//   line); the row-local model is gone with it.
#include "../src/compiled/00/98/CShaderConstantRange_CShaderConstantRange_00987d50.cpp"
