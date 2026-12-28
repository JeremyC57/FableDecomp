// CDisplayManager::ResetDevice(parameters) -- gives back what hangs on the device, resets it for the new mode, and takes its buffers again
// Leaf: ?ResetDevice@CDisplayManager@@AAE?AW4ECreateDeviceSuccess@1@ABUCCreateDeviceParameters@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BFB30, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Model: 0x009BF7E0, CreateDevice.
// Expanded functions of the same .cpp, written out here because their homes are functions of their own (CreateDevice, 0x009BF7E0, needs /EHsc, which this row does not have): IsAntiAliasingModeValid 0x009BE3C0, ReadDeviceRefreshRate 0x009BE340, CalcPresentationIntervalTime 0x009BE380.
// Callees: PreDeviceReset 0x009BF500, PostDeviceReset 0x009BF550, GetClosestMode 0x009BF600, GetClosestDepthBufferFormat 0x009BEBB0, CalculateD3DPresentationInterval 0x009BE2D0,
//   SetupDepthAndBackBufferTextures 0x009BEE40, and of CSurface, CTexture and CPixelFormat.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_CREATEDEVICE
#define FABLE_RETAIL_CDISPLAYMANAGER_RESETDEVICE
#define FABLE_RETAIL_CDISPLAYMANAGER_DEVICERESET
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_PREALLOCATED
#define FABLE_RETAIL_CSURFACE_ASSIGN
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_PIXELFORMAT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTEXTURE
#include <string.h>
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CDisplayManager.h"
#include "engine/IDirect3D9.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CGenericException.h"

CDisplayManager::ECreateDeviceSuccess CDisplayManager::ResetDevice(const CCreateDeviceParameters& parameters)
{
    LastDeviceCreationParameters = parameters;

    PreDeviceReset();
    BackBufferSurface.Uninitialise();
    DepthBufferSurface.Uninitialise();
    RenderTargetSurface.Uninitialise();
    RenderTargetDepthBuffer.Uninitialise();
    BackBufferCopyTexture.Uninitialise();

    CurrentMode = GetClosestMode(parameters.BackBufferDimensions, parameters.BackBufferBitDepth, parameters.ExclusiveMode);
    CurrentScreenIndex = 0;
    NoBackBuffers = parameters.BackBufferCount;
    PresentationInterval = parameters.PresentationInterval;

    memset(&PresentParams, 0, sizeof(PresentParams));
    PresentParams.BackBufferWidth = CurrentMode.Width;
    PresentParams.BackBufferHeight = CurrentMode.Height;
    PresentParams.BackBufferFormat = CurrentMode.Format;
    PresentParams.Windowed = !parameters.ExclusiveMode;
    if (parameters.MultisampleType != SURFACE_MULTISAMPLE_NONE && !PresentParams.Windowed) {
        CPixelFormat pixel_format(PresentParams.BackBufferFormat);
        ESurfaceMultisampleType multisampling_mode = parameters.MultisampleType;
        if (D3D->CheckDeviceMultiSampleType(D3DADAPTER_DEFAULT, D3DDeviceCaps.DeviceType, pixel_format.GetAsD3DPixelFormat(), 0, (D3DMULTISAMPLE_TYPE)multisampling_mode, 0) == 0)
            MultisampleType = parameters.MultisampleType;
        else
            MultisampleType = SURFACE_MULTISAMPLE_NONE;
    }
    else
        MultisampleType = SURFACE_MULTISAMPLE_NONE;
    PresentParams.MultiSampleType = (D3DMULTISAMPLE_TYPE)MultisampleType;
    PresentParams.SwapEffect = D3DSWAPEFFECT_DISCARD;
    PresentParams.EnableAutoDepthStencil = 1;
    PresentParams.AutoDepthStencilFormat = GetClosestDepthBufferFormat(CurrentMode, parameters.ZBufferBitDepth).GetAsD3DPixelFormat();
    PresentParams.hDeviceWindow = WindowHandle;
    PresentParams.BackBufferCount = NoBackBuffers;
    if (parameters.ExclusiveMode) {
        PresentParams.FullScreen_RefreshRateInHz = parameters.RefreshRate;
        PresentParams.PresentationInterval = CalculateD3DPresentationInterval(PresentationInterval);
    }
    else {
        PresentParams.FullScreen_RefreshRateInHz = 0;
        PresentParams.PresentationInterval = 0;
    }

    HRESULT hr = D3DDevice->Reset(&PresentParams);
    if (hr < 0) {
        if (hr == (HRESULT)0x88760868) {                                     // D3DERR_DEVICELOST
            DeviceLostFlag = true;
            return CREATE_DEVICE_DEVICE_LOST;
        }
        DeviceLostFlag = false;
        return CREATE_DEVICE_FAILED;
    }
    DeviceLostFlag = false;

    {
        D3DDISPLAYMODE mode;
        if (D3D->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &mode) < 0)
            throw CGenericException();
        RefreshRate = mode.RefreshRate;
        PresentationIntervalTime = (float)PresentationInterval.VSyncCount / (long)mode.RefreshRate;
    }

    IDirect3DSurface9* pbackbuffer_surface;
    hr = D3DDevice->GetBackBuffer(0, 0, 0, &pbackbuffer_surface);
    if (hr < 0)
        return CREATE_DEVICE_FAILED;
    BackBufferSurface.InitialiseFromPreallocatedSurface(pbackbuffer_surface, false);
    BackBufferDimensions = BackBufferSurface.GetDimensions();
    BackBufferFormat = BackBufferSurface.GetPixelFormat();

    IDirect3DSurface9* pdepthbuffer_surface;
    hr = D3DDevice->GetDepthStencilSurface(&pdepthbuffer_surface);
    if (hr < 0)
        return CREATE_DEVICE_FAILED;
    DepthBufferSurface.InitialiseFromPreallocatedSurface(pdepthbuffer_surface, false);
    DepthBufferFormat = DepthBufferSurface.GetPixelFormat();

    RenderTargetSurface = BackBufferSurface;
    RenderTargetDepthBuffer = DepthBufferSurface;
    RenderTargetDimensions = BackBufferDimensions;
    ExclusiveMode = parameters.ExclusiveMode;

    if (!SetupDepthAndBackBufferTextures())
        return CREATE_DEVICE_FAILED;
    if (!PostDeviceReset())
        return CREATE_DEVICE_FAILED;
    return CREATE_DEVICE_SUCCESS;
}
