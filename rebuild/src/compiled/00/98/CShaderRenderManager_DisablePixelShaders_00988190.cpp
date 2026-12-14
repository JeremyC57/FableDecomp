//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00988190 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DisablePixelShaders@CShaderRenderManager@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PIXEL_SHADER_UNINITIALISE_PASS33
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::DisablePixelShaders()
{
    if (PixelShadersEnabled) {
        D3DDevice->SetPixelShader(0);
        PixelShadersEnabled = false;
        UpdateFlags &= ~3u;
        CurrentPixelShader.Uninitialise();
    }
}
