// CEnginePrimitiveManagerText::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveManagerText's vftable 0x012A68B0
// Leaf: ??_GCEnginePrimitiveManagerText@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC7B00, 30 bytes: call 0x00BC7B20 (~CEnginePrimitiveManagerText), the flag test, operator delete, `ret 4`.
// Identity: retail RTTI places 0x00BC7B00 in slot 0 of CEnginePrimitiveManagerText's vftable 0x012A68B0 (rebuild/manifest/rtti-vtables.tsv). The body is
//   scalar (`test byte ptr [esp+8],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveManagerText@@UAEPAXI@Z` in Ego_r and FableWin;
//   `??_ECEnginePrimitiveManagerText@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CEnginePrimitiveManagerText::`scalar deleting destructor' in Engine_Primitive_Manager_Text.obj, the object that also
//   holds 0x00BC6B50's own function ??0CEnginePrimitiveManagerText@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00BC6B50 stores CEnginePrimitiveManagerText's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal
//   retail's here; it is included below with no code of its own, and compiled with that unit's catalog flags (none).
// Naming kit N1_E1EN (PLAN3 E1): was ?CEnginePrimitiveManagerText_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerText@@HI@Z, a stand-in
//   model of the deleting destructor; the row-local model is gone with it.
#include "../src/compiled/00/bc/CEnginePrimitiveManagerText_CEnginePrimitiveManagerText_00bc6b50.cpp"
