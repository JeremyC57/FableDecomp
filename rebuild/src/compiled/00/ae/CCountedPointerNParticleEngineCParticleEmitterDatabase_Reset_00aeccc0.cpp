// CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::Reset(CParticleEmitterDatabase* data) -- drop the current share (destroying the database on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@QAEXPAVCParticleEmitterDatabase@NParticleEngine@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AECCC0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00AECCA0.
// Names (NFB7 2026-12-08, run ondie; was the stand-in CCountedPointer_00aecca0::Reset with a local count-block model): Ego_r.pdb 0x00AB0A20 and
//   FableWin.pdb 0x02EF7CD0
//   ?Reset@?$CCountedPointer@VCParticleEmitterDatabase@NParticleEngine@@@@QAEXPAVCParticleEmitterDatabase@NParticleEngine@@@Z, the spelling its one
//   caller NParticleEngine::Initialise 0x00AEBE20 already binds; the body stores CCountedPointer<CParticleEmitterDatabase>::DeleteData 0x00AECCA0
//   (Ego_r 0x00AB0A00 + FableWin 0x02EF8C10) as the count block's DeleteFunc.
// Shape: engine/CCountedPointer.h Reset (the 0x0069C3D0 / 0x009A7510 recipe): ReleaseData expanded, Data = data, then the count block for a
//   non-null data re-reads Data through `this`; a failed new leaves Info 0. The DeleteData COMDAT this TU instantiates is 0x00AECCA0's body
//   (FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL: the destructor 0x00AECB80 called out of line).
#define FABLE_RETAIL_CPARTICLEEMITTERDATABASE_DTOR_DECL
#include "engine/CParticleEmitterDatabase.h"

template void CCountedPointer<NParticleEngine::CParticleEmitterDatabase>::Reset(NParticleEngine::CParticleEmitterDatabase*);
