// CEnginePrimitiveManagerParticleGroup::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CEnginePrimitiveManagerParticleGroup's vftable 0x012A5BB8
// Leaf: ??_GCEnginePrimitiveManagerParticleGroup@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBD660, 30 bytes: call 0x0099A300 (~CBaseClassNonCopyable; the class's implicit destructor and its
//   bases' are inline), the flag test, operator delete, `ret 4`.
// Identity: retail RTTI places 0x00BBD660 in slot 0 of CEnginePrimitiveManagerParticleGroup's vftable 0x012A5BB8 (rebuild/manifest/rtti-vtables.tsv). The body is scalar,
//   so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCEnginePrimitiveManagerParticleGroup@@UAEPAXI@Z` in FableWin; `??_ECEnginePrimitiveManagerParticleGroup@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CEnginePrimitiveManagerParticleGroup::`scalar deleting destructor' in one object, the object that also holds 0x00BBBF40's own
//   function ??0CEnginePrimitiveManagerParticleGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z.
// Option S thin row (owner ruling 2026-11-24; EXTRA_RULES 2026-12-15, K02): the landed unit 0x00BBBF40 stores CEnginePrimitiveManagerParticleGroup's vftable and,
//   with the implicit destructors of kit N1_E1EN, emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1EN (PLAN3 E1): was ?ScalarDeletingDestructor@CEnginePrimitiveManagerParticleGroup@@QAEPAXI@Z, a stand-in model of the deleting destructor; the row-local model is gone with it.
#include "../src/compiled/00/bb/CEnginePrimitiveManagerParticleGroup_CEnginePrimitiveManagerParticleGroup_00bbbf40.cpp"
