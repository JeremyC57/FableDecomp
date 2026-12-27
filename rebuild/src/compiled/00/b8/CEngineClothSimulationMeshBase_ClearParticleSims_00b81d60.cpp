// Leaf: ?ClearParticleSims@CEngineClothSimulationMeshBase@@QAEXXZ
// CEngineClothSimulationMeshBase::ClearParticleSims() -- before dropping the cloth's particle simulations, park every simulation whose render data is still busy in the global pending-release vector, then clear ParticleSims
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Count->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B81D60, length 148 bytes (+ int3 padding).
// Callees: CParticleSimulationRenderData virtual slot 1 (+0x04, IsBusy -- cf. the landed CEngineParticleSimulationRenderData::IsBusy 0x00BB6420),
// the global vector's _M_insert_overflow(pos, x, __false_type, n, atEnd) @ 0x00B83970 (thiscall on the vector @ 0x014378B8), ParticleSims.clear()
// @ 0x00B83D30 (thiscall, out of line). Globals: the vector of CCountedPointer<CParticleSimulation> @ 0x014378B8 (start / finish +4 / end of
// storage +8): CEngineClothSimulationMeshBase::StaticParticleSims (Ego_r.pdb, protected static).
// Layout: CEngineClothSimulationMeshBase::ParticleSims (CArray<CCountedPointer<CParticleSimulation>>, a 12-byte STLport vector in retail)
// +0x0c; CParticleSimulation::RenderData (CCountedPointer<CParticleSimulationRenderData>) object word at +4.
// Shape: an index loop over the re-computed unsigned size (`jbe` / `jb`), the element reached through `*(begin() + i)` (its address kept in
// esi for the push_back argument); STLport push_back inlined: `finish != end_of_storage` -> placement copy (null-checked `new (finish)`,
// the counted-pointer copy constructor bumps the count under a null test of the copied block) and `++finish` re-read from the global;
// else _M_insert_overflow with the empty __false_type tag homed in the frame word's high byte (`lea edx,[esp+17h]`), n = 1, atEnd = true.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#include "engine/CEngineClothSimulationMeshBase.h"

class CParticleSimulationRenderData { public:
    virtual void v00();
    virtual bool IsBusy();                   // slot 1 (+0x04)
};

class CParticleSimulation { public:
    void*                                          __vftable;    // +0x00
    CCountedPointer<CParticleSimulationRenderData> RenderData;   // +0x04
};

// 0x00B83970 is called here and expanded nowhere: a declaration only, so that this file writes no copy of it.
namespace std {
template<> void vector<CCountedPointer<CParticleSimulation> >::_M_insert_overflow(iterator, const CCountedPointer<CParticleSimulation>&, const __false_type&, size_type, bool);
}

void CEngineClothSimulationMeshBase::ClearParticleSims()
{
    for (unsigned long i = 0; i < ParticleSims.size(); ++i) {
        CCountedPointer<CParticleSimulation>& sim = ParticleSims[i];
        if (sim.Data && sim->RenderData.Data && sim->RenderData->IsBusy())
            StaticParticleSims.push_back(sim);
    }
    ParticleSims.DeallocateMemory();
}