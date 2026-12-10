// CStateBlockFunctionSold::Apply() -- configure the solid (opaque) state block: blend ONE / ZERO with blending and alpha test off, z test
// (less-equal) and z write on, stage 0 texture x diffuse (colour and alpha), stage 1 disabled, linear min / mag filtering on stage 0.
// Leaf: ?Apply@CStateBlockFunctionSold@@UAEXXZ
// Retail: 0x009DF060, 1736 bytes, public virtual thiscall (vtable 0x0129B9A8 slot 0, RTTI .?AVCStateBlockFunctionSold@@).
// Identity: Ego_r.pdb 0x00B32280 / FableWin.pdb 0x030E90E0 (same spelling). Statement order and arguments: FableWin debug 0x030E90E0
//   (SetSourceAlphaBlendMode 1, SetDestAlphaBlendMode 0, SetZBufferEnable 1, SetAlphaBlendEnable 0, SetAlphaTestEnable 0,
//   SetZBufferWriteEnable 1, SetZBufferTestFunc 3, SetTextureArgument1/2 (0, 2 / 1), SetTextureAlphaArgument1/2 (0, 2 / 1),
//   SetTextureOperation / SetTextureAlphaOperation (0, 3) then (1, 0), SetTextureFilterModeMin / Mag (0, 1)); the siblings
//   CStateBlockFunctionAlphaText 0x009E0AE0 / AlphaBoolean 0x009E0410 are the landed model.
// Flags: none
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CSTATEBLOCKFUNCTIONSOLD
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include "engine/CStateBlockFunctionSold.h"

void CStateBlockFunctionSold::Apply()
{
    CRenderManagerCore* rm=&GFGetSystemManager()->GetDisplayManager()->GetRenderManager();
    rm->SetSourceAlphaBlendMode(ALPHA_BLEND_ONE);
    rm->SetDestAlphaBlendMode(ALPHA_BLEND_ZERO);
    rm->SetZBufferEnable(true);
    rm->SetAlphaBlendEnable(false);
    rm->SetAlphaTestEnable(false);
    rm->SetZBufferWriteEnable(true);
    rm->SetZBufferTestFunc(ZBUFFER_FUNC_LESS_EQUAL);
    rm->SetTextureArgument1(0,TEXTURE_ARG_TEXTURE);
    rm->SetTextureArgument2(0,TEXTURE_ARG_DIFFUSE);
    rm->SetTextureAlphaArgument1(0,TEXTURE_ARG_TEXTURE);
    rm->SetTextureAlphaArgument2(0,TEXTURE_ARG_DIFFUSE);
    rm->SetTextureOperation(0,TEXTURE_OP_MODULATE);
    rm->SetTextureAlphaOperation(0,TEXTURE_OP_MODULATE);
    rm->SetTextureOperation(1,TEXTURE_OP_DISABLE);
    rm->SetTextureAlphaOperation(1,TEXTURE_OP_DISABLE);
    rm->SetTextureFilterModeMin(0,TEXTURE_FILTER_LINEAR);
    rm->SetTextureFilterModeMag(0,TEXTURE_FILTER_LINEAR);
}
