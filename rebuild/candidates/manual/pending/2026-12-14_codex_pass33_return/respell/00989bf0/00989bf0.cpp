// Leaf: ?UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C4DVECTOR_DEFAULT_OUTOFLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::UpdatePixelShaderConstants()
{
    CPixelShaderData* data = CurrentPixelShader.Data;
    if (!data)
        goto clearUpdateFlag;

    {
        const unsigned long no_constants = data->ConstCount;
        const long* const_indices = data->ConstIndices;
        static C4DVector ps_constants[8];
        for (unsigned long c_const = 0; c_const < no_constants; ++c_const) {
            const long table_index = const_indices[c_const];
            ps_constants[c_const] = PSConstTable[table_index];
        }
        if (no_constants)
            D3DDevice->SetPixelShaderConstantF(0, &ps_constants[0].X, no_constants);
    }
clearUpdateFlag:
    UpdateFlags &= ~2u;
}
