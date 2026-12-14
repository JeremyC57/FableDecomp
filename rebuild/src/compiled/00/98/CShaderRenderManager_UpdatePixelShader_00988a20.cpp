//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00988a20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?UpdatePixelShader@CShaderRenderManager@@AAEXXZ
// Flags: /O2 /Oy /W3
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::UpdatePixelShader()
{
    if (CurrentPixelShader.Data)
        D3DDevice->SetPixelShader(CurrentPixelShader.Data->PixelShader);
    UpdateFlags &= ~1u;
}
