// CDisplayManager::SetRenderTarget(CRenderTarget& target) -- render into the target's surface and depth buffer, with a viewport of the whole surface
// Leaf: ?SetRenderTarget@CDisplayManager@@QAE_NAAVCRenderTarget@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BF160, 178 bytes. Callees: CSurface::operator= , CSurface::GetDimensions, CDisplayManager::InitVirtualPixels 0x009BE980, SetViewport 0x009BEF80;
//   IDirect3DDevice9::SetRenderTarget and SetDepthStencilSurface.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_SETRENDERTARGET
#define FABLE_RETAIL_CDISPLAYMANAGER_SETVIEWPORT
#define FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS
#define FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS_PRIVATE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_CSURFACE_GETD3DSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/Direct3DSurface9.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CRenderTarget.h"
#include "engine/CDisplayManager.h"

bool CDisplayManager::SetRenderTarget(CRenderTarget& target)
{
    RenderTargetSurface = *target.GetPRenderToSurface();
    RenderTargetDepthBuffer = *target.GetPZBuffer();
    RenderTargetDimensions = RenderTargetSurface.GetDimensions();
    InitVirtualPixels();

    IDirect3DSurface9* depthSurface = 0;
    if (target.GetPZBuffer() != 0)
        depthSurface = target.GetPZBuffer()->GetD3DSurface();
    if (D3DDevice->SetRenderTarget(0, RenderTargetSurface.GetD3DSurface()) >= 0) {
        if (D3DDevice->SetDepthStencilSurface(depthSurface) >= 0) {
            SetViewport(C2DBoxI(0, 0, RenderTargetDimensions.X, RenderTargetDimensions.Y));
            return true;
        }
    }
    return false;
}
