// CShaderRenderManager::UpdatePixelShaderConstants() -- collects the constants that the current pixel shader uses and hands them to the device; then clears their update flag
// Leaf: ?UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00989BF0, 186 bytes.
// Name: Ego_r.pdb and FableWin.pdb; private.
// Shape: the early way out jumps to the clearing of the flag, as in the text before; `if (CurrentPixelShader.Data) { .. }` gives 204 bytes, because VC7.1 then writes the end twice.
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_C2DBOXF
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DBoxF.h"
#include "engine/CShaderRenderManager.h"
#include "engine/IDirect3DDevice9.h"

void CShaderRenderManager::UpdatePixelShaderConstants()
{
    if (CurrentPixelShader.Data == 0)
        goto clear_flag;
    {
        const unsigned long const_count = CurrentPixelShader.Data->ConstCount;
        const long* const_indices = CurrentPixelShader.Data->ConstIndices;
        static C4DVector ps_constants[8];
        for (unsigned long i = 0; i < const_count; ++i)
            ps_constants[i] = PSConstTable[const_indices[i]];
        if (const_count)
            D3DDevice->SetPixelShaderConstantF(0, &ps_constants[0].X, const_count);
    }
clear_flag:
    UpdateFlags &= ~UPDATE_FLAG_PIXEL_SHADER_CONSTANTS;
}
