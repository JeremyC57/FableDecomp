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
