// CEngineInternalPrimitive2DViewport::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated destructor (Primitives destroyed, then the inline CIVCountedPointeeBase destructor's vtable store) and the flag-tested operator delete
// Leaf: ??_GCEngineInternalPrimitive2DViewport@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE25F0, 42 bytes (+ int3 padding), thiscall `ret 4`, returns this.
// Identity (proven): CEngineInternalPrimitive2DViewport::`scalar deleting destructor'; evidence: it is slot 0 of vtable 0x012A7F14 (RTTI .?AVCEngineInternalPrimitive2DViewport@@,
//   bases .?AVCEngineInternalPrimitiveBase@@(+0) .?AVCEnginePersistentPrimitiveBase@@(+0) .?AVCIVCountedPointeeBase@@(+0)), it destroys Primitives at +0x94 (Ego_r.pdb CArray<CEnginePrimitiveHandle> Primitives +0x94) and stores the
//   CIVCountedPointeeBase vtable 0x012354D0 (RTTI .?AVCIVCountedPointeeBase@@).
// Label: the manifest's "`scalar_deleting_destructor'" is propagated (family H085: six deleting destructors of classes whose only non-trivial
//   member is one object at +8 / +0x94; retail has no identical-code folding, so each address is its own class's ??_G).
// Callees: CArray<CEnginePrimitiveHandle>::~CArray 0x00AF7210 on Primitives (each handle's virtual destructor, then the block), operator delete 0x00BFE9BC.
// Option S thin row (owner ruling 2026-11-24; EXTRA_RULES 2026-12-15, K02): the unit 0x00BE21F0, the class's constructor, stores the vftable 0x012A7F14 and emits this
//   destructor as a pick-any COMDAT whose bytes and relocations equal retail's here (the class declares no destructor, so no own vtable store);
//   it is included below with no code of its own.
// 0x00AF7210 is the engine library's CArray<CEnginePrimitiveHandle> destructor (Ego_r.pdb: the engine members are CArray<CEnginePrimitiveHandle>, and
//   ??1?$CArray@VCEnginePrimitiveHandle@@@@QAE@XZ is a PDB symbol); the game's byte-identical std::vector<CEnginePrimitiveHandle>::~vector is 0x00440C40
//   (CTCInventoryExperience members). Two retail addresses cannot share one COMDAT name, so the engine copy is the CArray destructor.
#include "../src/compiled/00/be/CEngineInternalPrimitive2DViewport_CEngineInternalPrimitive2DViewport_00be21f0.cpp"
