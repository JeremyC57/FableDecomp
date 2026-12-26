// NParticleEngine::CPSCSplineBase::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float) -- empty: a spline alone draws nothing
// Leaf: ?GetComponentCost@CPSCSplineBase@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B202C0, 3 bytes, `ret 10h`.
// Identity: slot 20 of the class table 0x012A0B14, which RTTI gives to NParticleEngine::CPSCSplineBase; Ego_r.pdb and FableWin.pdb name the slot.
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#include "engine/CPSCSplineBase.h"

namespace NParticleEngine {
void CPSCSplineBase::GetComponentCost(CParticleSystemCost&, const CParticleSystem&, const float, const float)
{
}
}
