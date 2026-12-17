// CVertexBufferBase::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CVertexBufferBase's vftable 0x0129BA08
// Leaf: ??_GCVertexBufferBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E2B20, 30 bytes.
// Identity: retail RTTI places 0x009E2B20 in slot 0 of CVertexBufferBase's vftable 0x0129BA08 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCVertexBufferBase@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECVertexBufferBase@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r lists no scalar deleting destructor proc for CVertexBufferBase; FableWin lists it in engine_landscape_memory_manager.obj (0x009E2830's own function sits in lib_font_manager.obj).
//   0x009E2830's own function is ??0CVertexBufferWin32@@QAE@W4EVertexType@@JJKW4EVertexBufferPool@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x009E2830 stores CVertexBufferBase's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1_1 (PLAN3 E1): was ?CVertexBufferBase_scalar_deleting_destructor@@YIPAXPAUCVertexBufferBase@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/9e/CVertexBufferWin32_CVertexBufferWin32_009e2830.cpp"
