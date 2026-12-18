// NParticleEngine::CPSCEmitterGeneric::ChangeOrientation(const C3DVector& v) -- remaps an emitter-space direction for the XZ or YZ emitter orientation (swapping axes and negating Z), unchanged for the default XY orientation
// Leaf: ?ChangeOrientation@CPSCEmitterGeneric@NParticleEngine@@AAE?AVC3DVector@@ABV3@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B10360, length 136 bytes, thiscall `ret 8` (hidden result pointer, &v),
//   the result pointer returned in eax.
// Signature from Ego_r.pdb: ?ChangeOrientation@CPSCEmitterGeneric@NParticleEngine@@AAE?AVC3DVector@@ABV3@@Z (private).
//   Callers: CPSCEmitterGeneric::GenerateParticle @ 0x00B10B10 (seven calls).
// Callees: none.
// Layout (Ego_r.pdb): the emitter's first bitfield dword at +0x30 = NoParticlesToStart:10, NoParticlesToStartRand:10,
//   EmitterType:2, Solid:1, UseEmitterLifeSecs:1, UseEmitterTimelineSecs:1, OrientationXY:1, OrientationXZ:1 (bit 26,
//   0x4000000), OrientationYZ:1 (bit 27, 0x8000000), ...
// Label: catalog "CParticleDataSource_ApplyAxisRotation" is behavioural.
// TU: VC7.1 emits ?ChangeOrientation@CPSCEmitterGeneric@NParticleEngine@@AAE?AVC3DVector@@ABV3@@Z as a pick-any COMDAT in the landed row 0x00B10B10 (NParticleEngineCPSCEmitterGeneric_GenerateParticle_00b10b10.cpp), whose own TU
//   defines the body in place as `inline`; included below with no code of its own (the 0x004FB310 precedent). Owner rule 3
//   (2026-12-18, strong local copies) in its tested in-place form; the owner described the header-body form. Option S: one
//   retail compiland.
#include "../src/compiled/00/b1/NParticleEngineCPSCEmitterGeneric_GenerateParticle_00b10b10.cpp"
