// CDisplayManager::SetClientWindow(window) -- makes the device again for another window, with its size and at least 32 by 32
// Leaf: ?SetClientWindow@CDisplayManager@@QAE_NPAUHWND__@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C1050, 317 bytes, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CSurface::Uninitialise 0x009F2E20, GetCurrentWindowedSettings 0x009BED10, CreateDevice 0x009BF7E0, ResizeWindowToBackBufferSize 0x009BE490, CRenderManager2D 0x009D9A30,
//   CRenderManagerCore::Init 0x00A0A940.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_CREATEDEVICE
#define FABLE_RETAIL_CDISPLAYMANAGER_INIT
#define FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRENDERMANAGER2D_LIFETIME_PASS23
#define FABLE_RETAIL_CRENDERMANAGER_CTOR_INLINE
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CVsyncCallbackTimer.h"
#include "engine/CRenderManager.h"
#include "engine/CDisplayManager.h"
#include "engine/IDirect3DDevice9.h"

bool CDisplayManager::SetClientWindow(HWND window)
{
    BackBufferSurface.Uninitialise();
    DepthBufferSurface.Uninitialise();
    if (D3DDevice)
        D3DDevice->Release();
    {
        C2DExtentsI dimensions(0, 0);
        long bit_depth;
        GetCurrentWindowedSettings(window, dimensions, bit_depth);
        long width = dimensions.X;
        if (width <= 32)
            width = 32;
        long height = dimensions.Y;
        if (height <= 32)
            height = 32;
        CCreateDeviceParameters parameters;
        parameters.ZBufferBitDepth = LastDeviceCreationParameters.ZBufferBitDepth;
        parameters.BackBufferCount = LastDeviceCreationParameters.BackBufferCount;
        parameters.RefreshRate = LastDeviceCreationParameters.RefreshRate;
        parameters.PresentationInterval = LastDeviceCreationParameters.PresentationInterval;
        parameters.MultisampleType = LastDeviceCreationParameters.MultisampleType;
        parameters.BackBufferDimensions.Y = height;
        parameters.BackBufferDimensions.X = width;
        parameters.WinHandle = window;
        parameters.BackBufferBitDepth = bit_depth;
        parameters.ExclusiveMode = false;
        if (CreateDevice(parameters) != CREATE_DEVICE_SUCCESS)
            return false;
    }
    ResizeWindowToBackBufferSize();
    if (PRenderManager.get()) {
        PRenderManager.reset(new CRenderManager(*this, ShaderResourcePath, RenderManagerInitFlags));
        PRenderManager->Init(D3DDevice);
    }
    return true;
}
