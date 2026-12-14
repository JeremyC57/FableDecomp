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
