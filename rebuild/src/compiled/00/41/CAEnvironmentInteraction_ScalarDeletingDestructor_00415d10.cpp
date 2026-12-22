// NParticleEngine::CAEnvironmentInteraction::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor
// Leaf: ??_GCAEnvironmentInteraction@NParticleEngine@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00415D10, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0122ED10, RTTI .?AVCAEnvironmentInteraction@NParticleEngine@@, the only RTTI class table that points here; the spelling is in FableWin.pdb (Ego_r.pdb has the ??_E alias).
//   RTTI bases: none.
// Shape: the class's own empty inline destructor leaves its vftable store; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit B_DELDTOR_1): the self was ??_GCAEnvironmentInteraction@@UAEPAXI@Z: the class without its namespace, a name two rows shared.
// Model: the shared header class with its inline-destructor opt-in. The class is abstract, so the helper destroys one by a qualified call; never called.
#define FABLE_RETAIL_CAENVIRONMENTINTERACTION_INLINE_DTOR
#include "engine/CAEnvironmentInteraction.h"

namespace {
// Fidelity: scaffolding, not retail (the form of the landed 0x0067F560).
void DestroyCAEnvironmentInteraction(NParticleEngine::CAEnvironmentInteraction* p)
{
    p->NParticleEngine::CAEnvironmentInteraction::~CAEnvironmentInteraction();
}
}
