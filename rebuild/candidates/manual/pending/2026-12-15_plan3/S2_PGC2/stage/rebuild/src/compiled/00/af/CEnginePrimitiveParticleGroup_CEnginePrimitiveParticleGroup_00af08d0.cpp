// CEnginePrimitiveParticleGroup::CEnginePrimitiveParticleGroup(float, const C3DBoundingSphere&, bool, bool, EEngineEffectWaterStage, bool, bool, bool) -- primitive type 0x18: camera distance, render flags, water stage and bounding sphere
// Leaf: ??0CEnginePrimitiveParticleGroup@@QAE@MABVC3DBoundingSphere@@_N1W4EEngineEffectWaterStage@@111@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF08D0, length 101 bytes. No callees.
// Name fix (PLAN3 S2_PGC2, Ego_r.pdb + FableWin.pdb, as 0x00AEE560 binds it): the water stage parameter is the PDB enum EEngineEffectWaterStage, was
//   `long` (`J`).
// TU (PLAN3 S2_PGC2, coordinator ruling after S2_PGC): the constructor is header-inline in retail, emitted out of line by the particle_emitter unit.
//   Ego_r.pdb lists it as proc 41 of Release\particle_emitter.obj, in the trailing header-inline block after CCountedPointer<...>::DeleteData and
//   before the std::vector / allocator helpers and the `??_G`; FableWin.pdb lists it as proc 47 of Debug\particle_emitter.obj, right after its first
//   user Initialise and the 2D group constructor. Retail agrees: the unit's own functions end at DatabaseClone 0x00AF0650, and the trailing block runs
//   DeleteData 0x00AF0710 .. the 2D constructor 0x00AF0880, this constructor, then ~CCountedPointer 0x00AF09B0 and the std helpers from 0x00AF0A60.
//   So this row is an Option S thin row of the landed unit CParticleEmitter::PreparePrimitives 0x00AEE560, whose `inline __declspec(noinline)`
//   definition emits the constructor as a pick-any COMDAT (bytes and relocations equal to the HEAD standalone body, which was NODUPLICATES).
//   Included below with no code of its own.
#include "../src/compiled/00/ae/CParticleEmitter_PreparePrimitives_00aee560.cpp"
