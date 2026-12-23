// NParticleEngine::CPSCBase::StartUpdate(const CParticleUpdateParameters<unsigned long,unsigned long>&) -- does nothing
// Leaf: ?StartUpdate@CPSCBase@NParticleEngine@@UAEXABV?$CParticleUpdateParameters@KK@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF29C0, thiscall, `ret 4`.
// Name: slot 8 of the CPSCBase tables (the neighbours 7 and 10 to 12 are landed CPSCBase virtuals; engine/CPSCBase.h lists the class in table order). FableWin.pdb
//   has this symbol; the derived classes' StartUpdate in Ego_r.pdb have the same signature. Was a non-virtual stand-in with int parameters.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CPSCBase.h"

void NParticleEngine::CPSCBase::StartUpdate(const CParticleUpdateParameters<unsigned long, unsigned long>&)
{
}
