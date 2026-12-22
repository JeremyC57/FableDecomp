// CParticleEnvironmentInteraction::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCParticleEnvironmentInteraction@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00419300, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0122ED8C, RTTI .?AVCParticleEnvironmentInteraction@@, the only RTTI class table that points here; the spelling is in Ego_d.pdb (FableWin.pdb has the ??_E alias).
//   RTTI bases: .?AVCAEnvironmentInteraction@NParticleEngine@@.
// Shape: only CAEnvironmentInteraction has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0122ED10; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit B_DELDTOR_1): the self was ??_GCAEnvironmentInteraction@@UAEPAXI@Z, a name of the root class whose vftable the body stores.
// Model: the shared header classes. The file-local helper makes VC7.1 emit the class's vftable and this row's leaf; never called.
#define FABLE_RETAIL_CAENVIRONMENTINTERACTION_INLINE_DTOR
#include "engine/CParticleEnvironmentInteraction.h"

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne(const CWorld& world)
{
    return new CParticleEnvironmentInteraction(world);
}
}
