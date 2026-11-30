// CParticleSimulationRenderData::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCParticleSimulationRenderData@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BB1DF0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012A56B0, whose RTTI type
//   descriptor is .?AVCParticleSimulationRenderData@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): FableWin.pdb ??_GCParticleSimulationRenderData@@UAEPAXI@Z; Ego_d carved names ??_ECParticleSimulationRenderData@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@CParticleSimulationRenderData@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CParticleSimulationRenderData.h under the existing opt-in(s) FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL+FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_DTOR, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_DTOR
#include "engine/CParticleSimulationRenderData.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCParticleSimulationRenderDataDeletingDestructor()
{
    delete new CParticleSimulationRenderData;
}
}
