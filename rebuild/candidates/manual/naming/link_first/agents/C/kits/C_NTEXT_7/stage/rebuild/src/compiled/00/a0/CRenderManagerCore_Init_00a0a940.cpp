// CRenderManagerCore::Init(IDirect3DDevice9* device) -- initialise the render-state base, keep the device, start the system font, reset the render flags and counters, read the device caps and the back buffer's pixel format
// Leaf: ?Init@CRenderManagerCore@@QAEXPAUIDirect3DDevice9@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0A940, 130 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CRenderStateManager::Init(IDirect3DDevice9*) 0x00A07900 (the base), CSystemFont::Initialise 0x00A6C170,
//   IDirect3DDevice9::GetDeviceCaps (slot 7, +0x1C), CSurface::GetPixelFormat 0x009F2F60 (CPixelFormat through a hidden pointer).
// Shape: statement order as below (one `mov al,1` for both true flags, one zero register for the rest; the device is read again after the
//   font call); the pixel format temporary lies in the dead slot of the device argument.
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_SYSTEMFONT
#define FABLE_RETAIL_CRENDERMANAGERCORE_SCREENPIXELFORMAT
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_FRONTEND                    // GetBackBuffer
#include "engine/CPixelFormat.h"
#include "engine/Direct3D9Types.h"
#include "engine/CRenderManagerCore.h"
#include "engine/CDisplayManager.h"

void CRenderManagerCore::Init(IDirect3DDevice9* device)
{
    CRenderStateManager::Init(device);
    PD3DDevice = device;
    SystemFont.Initialise();
    TexturesEnabled = true;
    FixedFunctionPipelineEnabled = true;
    HighestMipmapToRender = 0;
    PSelectedIndexBuffer = 0;
    PD3DDevice->GetDeviceCaps(reinterpret_cast<_D3DCAPS9*>(D3DDeviceCaps));
    TextureStagesInUse = 0;
    Rendering = false;
    ScreenPixelFormat = DisplayManager->GetBackBuffer().GetPixelFormat();
    XBoxShaderConstantsEnabled = false;
}
