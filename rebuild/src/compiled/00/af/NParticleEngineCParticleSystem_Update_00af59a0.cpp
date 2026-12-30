// NParticleEngine::CParticleSystem::Update(const CParticleUpdateParameters<unsigned long, unsigned long>& params) -- per-frame update: reset the global alpha, take the emitter's update parameters, let every component contribute its parameters, sort both parameter maps, then update the enabled components; when none reports live content the system is marked dead and its particles and decals are destroyed
// Leaf: ?Update@CParticleSystem@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF59A0, 280 bytes, `ret 4`.
// Callees: vector<pair<unsigned long, C3DVector> >::operator= 0x006E2000 and vector<pair<unsigned long,
//   CParticleUpdateParamDesc> >::operator= 0x006E22F0, STLport
//   std::sort(first, last, comp) 0x0076C000 / 0x0076C1A0 (`__fastcall`, comparator by value), CParticleSystem::
//   DeleteAllParticles 0x00AF56E0 and DeleteAllDecals 0x00AF5770; CPSCBase virtual slots 8 (+0x20) StartUpdate,
//   9 (+0x24) Update(CParticleSystem&, const CParticleUpdateParameters&, bool&) and 10 (+0x28)
//   CollectUpdateParameters(CParticleUpdateParameters&, const unsigned long&) (PDB, CPSCUpdateNormal overrides).
// Layout: CParticleUpdateParameters<ulong, ulong> (retail 0x24: vptr, VectorParams +4, UpdateParams +0x14, each a 0x10-byte
//   CVectorMap {12-byte STLport vector, empty comparator +0x0C, Dirty +0x0D}); CPSCBase {vptr, ParticleSystem +4,
//   UpdateStarted:1 / Initialised:1 +8}; CComponentInstance InstanceName +0x10; CParticleSystem as in 0x00AF4100
//   (UpdateParameters +0x24, flag byte +0x50, GlobalAlpha +0x54).
// Shape: the parameters are copied by the implicit operator= of the polymorphic CParticleUpdateParameters (no vptr copy:
//   vector operator= out of line, then the Dirty byte); CVectorMap::Update is expanded (`if (Dirty) Sort();`);
//   per-iteration instance references give the second induction pointer; `alive` is a frame byte passed by reference.
//   After the copy a named reference to UpdateParameters carries every later use (the CollectUpdateParameters / StartUpdate /
//   Update argument and both map updates), so its address stays in edi and params in ebx as retail.
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE_MEMBER
#define FABLE_RETAIL_CPARTICLESYSTEM_DELETEALLPARTICLES
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARDECAL
#define FABLE_RETAIL_CPARTICLESYSTEM_DECAL_OWNERS
#define FABLE_RETAIL_CPSCBASE_GETUPDATESTARTED_PASS27
#define FABLE_RETAIL_CPSCBASE_SETUPDATESTARTED
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
typedef CParticleUpdateParameters<unsigned long, unsigned long> CUpdateParameters;
typedef CVectorMap<EPSCType, CComponentInstance> CComponentMap;

void CParticleSystem::Update(const CUpdateParameters& params)
{
    GlobalAlpha = 1.0f;
    UpdateParameters = params;
    CUpdateParameters& parameters = UpdateParameters;
    CComponentMap::iterator it;
    for (it = Components.begin(); it != Components.end(); ++it) {
        CComponentInstance& instance = it->second;
        instance.Component->CollectUpdateParameters(parameters, instance.InstanceName);
        instance.Component->SetUpdateStarted(false);
    }
    parameters.VectorParams.Update();
    parameters.UpdateParams.Update();
    bool alive = false;
    for (it = Components.begin(); it != Components.end(); ++it) {
        CComponentInstance& instance = it->second;
        if (instance.Enabled) {
            if (!instance.Component->GetUpdateStarted())
                instance.Component->StartUpdate(parameters);
            instance.Component->Update(*this, parameters, alive);
        }
    }
    if (!alive) {
        Initialised = false;
        DeleteAllParticles();
        DeleteAllDecals();
        Dead = true;
    }
}

} // namespace NParticleEngine
