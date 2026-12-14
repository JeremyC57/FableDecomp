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
