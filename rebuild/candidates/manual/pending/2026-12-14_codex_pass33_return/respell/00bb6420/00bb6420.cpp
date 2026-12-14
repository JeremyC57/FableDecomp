// Leaf: ?IsBusy@CEngineParticleSimulationRenderData@@UBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_VERTEX_BUFFER_POOL_BUILD_OWNER_PASS32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_DTOR
#include "engine/CEngineParticleSimulationRenderData.h"

bool CEngineParticleSimulationRenderData::IsBusy() const
{
    for (long i = 0; i < 2; ++i) {
        if (VertexBuffers[i].IsInitialised() && VertexBuffers[i].IsBusy())
            return true;
    }
    return false;
}
