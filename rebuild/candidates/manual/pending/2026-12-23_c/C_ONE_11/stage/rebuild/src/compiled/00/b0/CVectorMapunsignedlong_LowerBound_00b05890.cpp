// public: struct std::pair<unsigned long, class C3DVector> const * __thiscall CVectorMap<unsigned long, class C3DVector, struct NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::
// Leaf: ?LowerBound@?$CVectorMap@KVC3DVector@@V?$CParticleUpdateCCompareVector@K@?$CParticleUpdateParameters@KK@NParticleEngine@@@@QBEPBU?$pair@KVC3DVector@@@std@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B05890; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x00B059F0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@KVC3DMeshVolume@@V?$CKeyPairCompareLess@KVC3DMeshVolume@@@@@@QBEPAU?$pair@KVC3DMeshVo....
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 39c64f0375).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00AF2C50 of the same function)
#include "engine/C3DVector.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
template std::pair<unsigned long, C3DVector> const * CVectorMap<unsigned long, C3DVector, NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long> >::LowerBound(unsigned long const&) const;
