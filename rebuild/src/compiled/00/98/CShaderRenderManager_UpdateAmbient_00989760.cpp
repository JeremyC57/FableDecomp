// CShaderRenderManager::UpdateAmbient() -- upload the ambient colour (alpha 1.0) as one vertex-shader constant row at the current
// vertex-shader layout's Ambient offset; clear the ambient update flag.
// Leaf: ?UpdateAmbient@CShaderRenderManager@@AAEXXZ
// Retail: 0x00989760, 85 bytes, private thiscall. Identity: Ego_r.pdb / FableWin.pdb ?UpdateAmbient@CShaderRenderManager@@AAEXXZ.
// Shape: FableWin debug 0x03038670 calls ?SetVSColourConstant@CShaderRenderManager@@AAEXJABVCRGBFloatColour@@M@Z (0x030386D0) with
//   (CurrentVSConstantLayout->Ambient.Offset, AmbientColour, 1.0f), then UpdateFlags &= ~UPDATE_FLAG_AMBIENT. FableWin.pdb names
//   SetVSColourConstant's parameters and local: index, colour, alpha_override, vect_data (float[4]); it hands vect_data to
//   SetVSConstants(index, vect_data, 1). Retail expands both helpers inline, so this TU defines them, as the CShaderRenderManager.cpp
//   rows do (SetVSConstants is the text of row 0x0098B930, also the same-TU copy in 0x00989CB0 and 0x00989230).
// Flags: none
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#include "engine/CShaderRenderManager.h"
typedef long HRESULT;
void CShaderRenderManager::SetVSConstants(long index, const void* data, unsigned long count)
{
    if (count == 0)
        return;
    HRESULT hr = D3DDevice->SetVertexShaderConstantF(index, (const float*)data, count);
}

void CShaderRenderManager::SetVSColourConstant(long index, const CRGBFloatColour& colour, float alpha_override)
{
    float vect_data[4];
    vect_data[0] = colour.R;
    vect_data[1] = colour.G;
    vect_data[2] = colour.B;
    vect_data[3] = alpha_override;
    SetVSConstants(index, vect_data, 1);
}

void CShaderRenderManager::UpdateAmbient()
{
    SetVSColourConstant(CurrentVSConstantLayout->Ambient.Offset, AmbientColour, 1.0f);
    UpdateFlags &= ~4u;   // UPDATE_FLAG_AMBIENT (the header enum is in the FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER branch this TU does not take)
}
