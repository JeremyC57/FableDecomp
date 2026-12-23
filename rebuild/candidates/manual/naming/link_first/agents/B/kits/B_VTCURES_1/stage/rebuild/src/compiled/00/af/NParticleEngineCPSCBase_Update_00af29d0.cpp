// NParticleEngine::CPSCBase::Update(CParticleSystem&, const CParticleUpdateParameters<unsigned long,unsigned long>&, bool&) -- does nothing
// Leaf: ?Update@CPSCBase@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF29D0, thiscall, `ret 0Ch`.
// Name: slot 9 of the CPSCBase tables (the neighbours 7 and 10 to 12 are landed CPSCBase virtuals; engine/CPSCBase.h lists the class in table order). FableWin.pdb
//   has this symbol; the derived classes' Update in Ego_r.pdb have the same signature. Was a non-virtual stand-in with int parameters.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPSCBase.h"

void NParticleEngine::CPSCBase::Update(CParticleSystem&, const CParticleUpdateParameters<unsigned long, unsigned long>&, bool&)
{
}
