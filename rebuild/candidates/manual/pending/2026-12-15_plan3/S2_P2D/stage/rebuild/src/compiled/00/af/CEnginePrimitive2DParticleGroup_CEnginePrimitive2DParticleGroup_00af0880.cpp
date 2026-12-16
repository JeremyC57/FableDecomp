// CEnginePrimitive2DParticleGroup::CEnginePrimitive2DParticleGroup(EEngine2DLayer, const CMatrix3x4&, const C2DVector&, bool, bool) -- primitive type 0x20: 2D layer, screen displacement / z-buffer flags, inverse transform and position
// Leaf: ??0CEnginePrimitive2DParticleGroup@@QAE@W4EEngine2DLayer@@ABVCMatrix3x4@@ABVC2DVector@@_N3@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF0880, 79 bytes, thiscall, `ret 14h`, returns this.
// Name: one PDB, FableWin.pdb Debug\particle_emitter.obj proc 46 (Ego_r.pdb lists no proc for it, and the Ego_r / Ego_d name files have no
//   line for it; the former standalone row had credited Ego_r). Layout = PDB CEnginePrimitive2DParticleGroup (0x4C: Layer +0x0C, ScreenDisplacement +0x10, ReadZBuffer +0x11,
//   InverseTransform +0x14, Position +0x44).
// TU (PLAN3 S2_P2D, the S2_PGC2 route): the constructor is header-inline in retail, emitted out of line by the particle_emitter unit.
//   FableWin.pdb lists it as proc 46 of Debug\particle_emitter.obj (first use in Initialise, proc 45), right before the 3D group constructor
//   (proc 47, 0x00AF08D0, a thin row of the same unit since S2_PGC2). Retail agrees: in the unit's trailing block after DatabaseClone 0x00AF0650
//   (DeleteData 0x00AF0710, ~CCountedPointer 0x00AF0760, SetDefault 0x00AF07A0, ShareData 0x00AF0830) this constructor 0x00AF0880 comes
//   directly before 0x00AF08D0. The unit object emits it in that order too: the in-class inline constructor in 0x00AEE560's text is its
//   COMDAT section 22, the 3D constructor section 38.
//   So this row is an Option S thin row of the landed unit CParticleEmitter::PreparePrimitives 0x00AEE560, whose in-class definition emits
//   the constructor as a pick-any COMDAT (bytes and relocations equal to the HEAD standalone body, which was NODUPLICATES; retail also
//   expands it inside 0x00AEE560). Included below with no code of its own; the former standalone model is gone.
#include "../src/compiled/00/ae/CParticleEmitter_PreparePrimitives_00aee560.cpp"
