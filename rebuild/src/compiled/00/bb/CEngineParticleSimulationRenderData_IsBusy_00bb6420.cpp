// CEngineParticleSimulationRenderData::IsBusy() -- true when either of the two 0x34-byte simulation slots at +4 holds a buffer (+4 of the slot) that is still in use
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB6420, length 44 bytes.
// Callees: the slot's IsBusy @ 0x00AC20C0 (on the slot; the manifest label "CThingFilter_IsValid::operator()" is propagated). Shape: the index runs in edi
// (`inc ; cmp edi,2 ; jl`), the slot address in esi (`add esi,34h`); a true result leaves the loop with `mov al,1`, the fall-through returns `xor al,al`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00bb6420 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
