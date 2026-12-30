// CParticleUpdateParameters<unsigned long, unsigned long>::operator=(const CParticleUpdateParameters&) -- assigns the VectorParams and UpdateParams maps (the vector, then the Dirty byte)
// Leaf: ??4?$CParticleUpdateParameters@KK@NParticleEngine@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E2570, 59 bytes.
// Name: FableWin.pdb and Ego_d.pdb. The implicit assignment; VC7.1 writes it into the object of its only caller 0x006E11A0 (tcd_particle_emitter.cpp).
// Callees: vector<pair<unsigned long, C3DVector> >::operator= 0x006E2000,
//   vector<pair<unsigned long, CParticleUpdateParamDesc<unsigned long, unsigned long> > >::operator= 0x006E22F0.
#include "../src/compiled/00/6e/CTCDParticleEmitter_SetEmitterUpdateParameters_006e11a0.cpp"
