// NParticleEngine::CParticleEmitterManager::CreateInterpolatedEmitter(const CParticleEmitter* from, const CParticleEmitter* to, float interpolate, const C3DVector& position, const CRightHandedSet& orientation) -- when both emitters may spawn here, clone the source into the active list, interpolate it toward the target and place it; null otherwise
// Leaf: ?CreateInterpolatedEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@PBV32@0MABVC3DVector@@ABVCRightHandedSet@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEB600, 202 bytes (`ret 14h`). Ego_r.pdb
//   ?CreateInterpolatedEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@PBV32@0MABVC3DVector@@ABVCRightHandedSet@@@Z.
// Callees: CParticleEmitter::ShouldSpawn const 0x00AECF90 (x2), DatabaseClone const 0x00AF0650, InterpolateTo(const
//   CParticleEmitter&, float) 0x00AED600 (Ego_r.pdb ?InterpolateTo@CParticleEmitter@NParticleEngine@@QAEXABV12@M@Z), SetPosition
//   0x00AEDDC0, SetOrientation 0x00AEDE60, CCountedPointer<CParticleEmitter>(CParticleEmitter*) 0x00AE9450 / dtor 0x00AE94A0,
//   CParticleEmitterList::Insert 0x00AEB060, C3DPositionInterpolator 0x006AF570, C3DOrientationInterpolator 0x005508D0,
//   ~CBaseClass 0x0099A2E0.
// Shape: the TU model of the landed sibling 0x00AEB6D0 CreateEmitter, copied verbatim (its same-TU read-only stand-in bodies
//   for the counted pointer's ctor/dtor and Insert tell VC7.1 the local does not escape, so the clone is read once into esi
//   after Insert, as retail). Without them (chunk 754 tries a-i) VC loaded it through ecx and copied it to esi.
// TU: this function is one of the functions of the row 0x00AEB060 unit, included below with no code of its own (Option S thin row).
#include "../src/compiled/00/ae/NParticleEngineCParticleEmitterList_Insert_00aeb060.cpp"
