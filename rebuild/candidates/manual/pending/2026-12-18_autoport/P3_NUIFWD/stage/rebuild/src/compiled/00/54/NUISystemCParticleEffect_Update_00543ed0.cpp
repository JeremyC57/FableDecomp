// NUISystem::CParticleEffect::Update(float dt) -- the CParticleEffect override: forwards to NUISystem::CChangingStateComponent::Update (0x0052C7E0), compiled as a tail call
// Leaf: ?Update@CParticleEffect@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00543ED0, 5 bytes (`jmp rel32` to 0x0052C7E0). Virtual slot 1 of the NUISystem::CParticleEffect vtable 0x0124735C; the base body
//   0x0052C7E0 is slot 1 of the NUISystem::CChangingStateComponent vtable.
// Names (PLAN6 producer P3): Ego_r.pdb + FableWin.pdb ?Update@CParticleEffect@NUISystem@@UAEXM@Z; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_0052c7e0.
#define FABLE_RETAIL_CPARTICLEEFFECT_FORWARDS
#include "engine/NUISystem_CParticleEffect.h"

void NUISystem::CParticleEffect::Update(float dt)
{
    NUISystem::CChangingStateComponent::Update(dt);
}
