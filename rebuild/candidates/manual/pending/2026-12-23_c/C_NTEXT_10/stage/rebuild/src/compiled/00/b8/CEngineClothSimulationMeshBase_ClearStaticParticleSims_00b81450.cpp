// CEngineClothSimulationMeshBase::ClearStaticParticleSims() -- drop every shared particle simulation from the static pool whose render data is gone or no longer busy
// Leaf: ?ClearStaticParticleSims@CEngineClothSimulationMeshBase@@SIXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B81450, 85 bytes. Static __fastcall (no arguments), plain `ret`.
// Callees: vector<CCountedPointer<CParticleSimulation> >::erase(iterator) @ 0x00B835D0 (__fastcall on the static pool
//   0x014378B8), CParticleSimulationRenderData::IsBusy() (virtual slot 1).
// Identity: FableWin.pdb `?ClearStaticParticleSims@CEngineClothSimulationMeshBase@@SIXXZ` (public static __fastcall) and
//   the static member `CEngineClothSimulationMeshBase::StaticParticleSims` (a dynamic initializer / atexit pair) at
//   0x014378B8; the manifest label matches.
// Shape: `for (i = 0; i < StaticParticleSims.size(); ++i) if (!IsRenderDataBusy(*StaticParticleSims[i]))
//   { StaticParticleSims.erase(StaticParticleSims.begin() + i); --i; }` -- the size is re-read every pass, the start is
//   re-read after the virtual call. The busy test is a bool-returning inline (`RenderData.Get() != 0 &&
//   RenderData->IsBusy()`, descriptive name): written inline in the loop condition VC7.1 keeps the element pointer in
//   edx and the vtable in eax (85v85 register-only diff); through the bool helper it uses ecx / edx as retail does.
//   CParticleSimulation keeps a vptr at +0 and RenderData (CCountedPointer<CParticleSimulationRenderData>, Data +4 /
//   Info +8) next. All classes and the pool come from the shared headers; only the busy test is a function of this file.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL
#include "engine/CParticleSimulationRenderData.h"
#include "engine/CEngineClothSimulationMeshBase.h"
#include "engine/CParticleSimulation.h"

// the busy test, a bool helper as retail's registers show; its name and place are descriptive
static inline bool IsRenderDataBusy(const CParticleSimulation& sim) { return sim.RenderData.Get() != 0 && sim.RenderData->IsBusy(); }

void __fastcall CEngineClothSimulationMeshBase::ClearStaticParticleSims()
{
    for (unsigned long i = 0; i < StaticParticleSims.size(); ++i) {
        if (!IsRenderDataBusy(*StaticParticleSims[i])) {
            StaticParticleSims.erase(StaticParticleSims.begin() + i);
            --i;
        }
    }
}