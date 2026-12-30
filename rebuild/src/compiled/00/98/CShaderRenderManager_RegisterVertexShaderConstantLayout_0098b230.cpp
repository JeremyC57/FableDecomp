// Leaf: ?RegisterVertexShaderConstantLayout@CShaderRenderManager@@QAEXJPBVCVertexShaderConstantLayout@@@Z

#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::RegisterVertexShaderConstantLayout(long index, const CVertexShaderConstantLayout* layout)
{
    if (static_cast<unsigned long>(index) >= VertexShaderConstantLayouts.size())
        VertexShaderConstantLayouts.resize(index + 1, 0);
    VertexShaderConstantLayouts[index] = layout;
}
