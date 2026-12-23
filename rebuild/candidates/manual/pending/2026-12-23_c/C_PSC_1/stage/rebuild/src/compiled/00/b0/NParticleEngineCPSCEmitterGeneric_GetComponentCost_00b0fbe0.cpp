// NParticleEngine::CPSCEmitterGeneric::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) -- an emitter costs nothing
// Leaf: ?GetComponentCost@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B0FBE0, `ret 10h`. Slot 20 of CPSCEmitterGeneric's vftable 0x012A002C and of no other table; the spelling
//   is in Ego_r.pdb and FableWin.pdb.
#include "engine/CPSCEmitterGeneric.h"

namespace NParticleEngine {
void CPSCEmitterGeneric::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) { }
}
