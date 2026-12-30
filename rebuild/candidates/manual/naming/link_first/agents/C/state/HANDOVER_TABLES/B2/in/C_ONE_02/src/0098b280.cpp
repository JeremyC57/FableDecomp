// CShaderRenderManager::UnregisterVertexShaderConstantLayouts() -- keep only the null layout, and make it the current one
// Leaf: ?UnregisterVertexShaderConstantLayouts@CShaderRenderManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098B280.
// Callees: std::vector<const CVertexShaderConstantLayout*>::resize @ 0x0098D870.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::UnregisterVertexShaderConstantLayouts()
{
    CurrentVSConstantLayoutIndex = -1;
    VertexShaderConstantLayouts.resize(1, 0);
    VertexShaderConstantLayouts[0] = &NullConstantLayout;
    CurrentVSConstantLayout = &NullConstantLayout;
}
