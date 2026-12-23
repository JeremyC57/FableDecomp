// NParticleEngine::CPSCAttractor::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) -- an attractor costs nothing
// Leaf: ?GetComponentCost@CPSCAttractor@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B17990, `ret 10h`. Slot 20 of CPSCAttractor's vftable 0x012A04AC and of no other table; the spelling is in
//   Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30          // the class of engine/CPSCAttractor.h
#include "engine/CPSCAttractor.h"

namespace NParticleEngine {
void CPSCAttractor::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) { }
}
