// CShaderRenderManager::UpdateFogColour() -- uploads the fog colour (+0x1BC) as one vector to the current layout's fog-colour range
// (when it has registers) and clears dirty bit 0x20000
// Leaf: ?UpdateFogColour@CShaderRenderManager@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009897C0, oracle length 99 bytes.
// Callees: IDirect3DDevice9::SetVertexShaderConstantF (COM slot 94, vtable +0x178, `__stdcall`, `this` pushed).
// Name (NF493, PROVEN): Ego_r.pdb + FableWin.pdb ?UpdateFogColour@CShaderRenderManager@@AAEXXZ (private; PrepareForRender 0x00B54100
//   already binds it here). Was ?UpdateFogColour@CShaderRenderManagerUpdateFogColourView@@QAEXXZ on a stand-in view class.
// Header port (HP3, 2026-11-29): the member is defined on engine/CShaderRenderManager.h's class (CurrentVSConstantLayout +0x004,
//   FogColour +0x1BC, D3DDevice +0x1D4, UpdateFlags +0x3D8), and the range is engine/CVertexShaderConstantLayout.h's FogColour
//   (+0x34: Offset +0x38, Count +0x3C; CShaderRenderManager is its friend).
// Shape: the colour goes to the device through a frame copy built component by component (the four-float constructor; a class
//   copy of FogColour gives 92 bytes, retail is 99).
#include "engine/CShaderRenderManager.h"
void CShaderRenderManager::UpdateFogColour()
{
    CVertexShaderConstantLayout* layout = CurrentVSConstantLayout;
    if (layout->FogColour.Count != 0) {
        CRGBFloatColour colour(FogColour.R, FogColour.G, FogColour.B, FogColour.A);
        D3DDevice->SetVertexShaderConstantF(layout->FogColour.Offset, &colour.R, 1);
    }
    UpdateFlags &= ~0x20000u;
}
