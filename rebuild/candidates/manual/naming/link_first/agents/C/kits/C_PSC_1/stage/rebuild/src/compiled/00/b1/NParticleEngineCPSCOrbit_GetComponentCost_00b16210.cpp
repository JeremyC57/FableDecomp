// NParticleEngine::CPSCOrbit::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) -- an orbit costs nothing
// Leaf: ?GetComponentCost@CPSCOrbit@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B16210, `ret 10h`. Slot 20 of CPSCOrbit's vftable 0x012A0374 and of no other table; the spelling is in
//   Ego_r.pdb and FableWin.pdb.
#include "engine/NParticleEngine_CPSCOrbit.h"

namespace NParticleEngine {
void CPSCOrbit::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) { }
}
