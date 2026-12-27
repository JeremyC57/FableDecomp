// NParticleEngine::CPSCSpline::GetComponentCost(CParticleSystemCost& component_cost, const CParticleSystem& system, const float max_particle_count, const float max_decal_count) -- the base class's cost
// Leaf: ?GetComponentCost@CPSCSpline@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1AF40, 5 bytes: a jump to CPSCSplineBase::GetComponentCost 0x00B202C0 with the same arguments.
// Identity: slot 20 of the class table 0x012A0934, which RTTI gives to NParticleEngine::CPSCSpline; Ego_r.pdb and FableWin.pdb name the slot.
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#include "engine/CPSCSpline.h"

namespace NParticleEngine {
void CPSCSpline::GetComponentCost(CParticleSystemCost& component_cost, const CParticleSystem& system, const float max_particle_count, const float max_decal_count)
{
    CPSCSplineBase::GetComponentCost(component_cost, system, max_particle_count, max_decal_count);
}
}
