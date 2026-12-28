// CDisplayManager::SetRenderTargetAsBackScreen() -- render into the back buffer and its depth buffer again, with a viewport of the whole surface
// Leaf: ?SetRenderTargetAsBackScreen@CDisplayManager@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BF220. Callees as CDisplayManager::SetRenderTarget 0x009BF160.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_BACKSCREEN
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
#include "engine/CDisplayManager.h"

bool CDisplayManager::SetRenderTargetAsBackScreen()
{
    RenderTargetSurface = BackBufferSurface;
    RenderTargetDepthBuffer = DepthBufferSurface;
    RenderTargetDimensions = RenderTargetSurface.GetDimensions();
    InitVirtualPixels();

    if (D3DDevice->SetRenderTarget(0, BackBufferSurface.GetD3DSurface()) >= 0) {
        if (D3DDevice->SetDepthStencilSurface(DepthBufferSurface.GetD3DSurface()) >= 0) {
            SetViewport(C2DBoxI(0, 0, RenderTargetDimensions.X, RenderTargetDimensions.Y));
            return true;
        }
    }
    return false;
}
