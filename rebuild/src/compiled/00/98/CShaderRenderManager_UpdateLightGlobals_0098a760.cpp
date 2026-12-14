//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0098a760 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?UpdateLightGlobals@CShaderRenderManager@@AAEXXZ
// Flags: /O2 /Oy /W3
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::UpdateLightGlobals()
{
    const unsigned long count = CurrentVSConstantLayout->LightGlobals.Count;
    if (count)
        D3DDevice->SetVertexShaderConstantF(CurrentVSConstantLayout->LightGlobals.Offset,
                                           &LightGlobals[0].X, count);
    UpdateFlags &= ~0x400u;
}
