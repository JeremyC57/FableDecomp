// CEnginePrimitiveRenderUtil::CEnginePrimitiveRenderUtil() -- base CBase() then this class's vtable
// Leaf: ??0CEnginePrimitiveRenderUtil@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8B5E0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CBaseClassNonCopyable::CBaseClassNonCopyable ; mov dword ptr [esi],offset CEnginePrimitiveRenderUtil::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x0099A2F0 runs, then the compiler stores this class's vtable (0x012A3BD0
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
// Option S thin row: the unit is the row of the constructor of CEngineBillboardGenerator, 0x00B8B630. Ego_d.pdb and FableWin.pdb have both functions in
//   engine_billboard_generator.obj, and retail has this one expanded in the other (0x00B8B639, 0x00B8B643). Both PDBs flag it compgen=1 (written by the
//   compiler); here it is an ordinary function of the unit, so that this row stays its only strong home. The unit is included below.
#include "../src/compiled/00/b8/CEngineBillboardGenerator_CEngineBillboardGenerator_00b8b630.cpp"
