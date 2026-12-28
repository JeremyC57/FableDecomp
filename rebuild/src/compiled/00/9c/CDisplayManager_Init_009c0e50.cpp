// CDisplayManager::Init(init, exclusive mode) -- takes over the settings, makes Direct3D, the timer and the device, and the render manager
// Leaf: ?Init@CDisplayManager@@QAEXABVCDisplayManagerInit@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C0E50, 500 bytes, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: Direct3DCreate9 0x00BFEFB0, CVsyncCallbackTimer 0x009F70E0 / 0x009F7330, CreateDevice 0x009BF7E0, ResizeWindowToBackBufferSize 0x009BE490, CWideString::operator= 0x0099B7D0,
//   CRenderManager2D 0x009D9A30, CRenderManagerCore::Init 0x00A0A940, CShaderRenderManager::Initialise 0x0098ACF0, InitVirtualPixels 0x009BE980.
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_CREATEDEVICE
#define FABLE_RETAIL_CDISPLAYMANAGER_INIT
#define FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS
#define FABLE_RETAIL_CDISPLAYMANAGER_INITVIRTUALPIXELS_PRIVATE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRENDERMANAGER2D_LIFETIME_PASS23
#define FABLE_RETAIL_CRENDERMANAGER_CTOR_INLINE
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_CTOR
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_DTOR
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_SIZE
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CVsyncCallbackTimer.h"
#include "engine/CRenderManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CDisplayManagerInit.h"
#include "engine/CShaderRenderManager.h"
#include "engine/IDirect3D9.h"
#include "engine/CGenericException.h"

extern "C" IDirect3D9* __stdcall Direct3DCreate9(unsigned int sdk_version);

void CDisplayManager::Init(const CDisplayManagerInit& init, bool exclusive_mode)
{
    DeviceLostFlag = false;
    ExclusiveMode = exclusive_mode;
    UsingRenderManager = init.UseRenderManager;
    UsingShaderRenderManager = init.UseShaderRenderManager && init.UseRenderManager;
    MultisampleType = SURFACE_MULTISAMPLE_NONE;
    Rendering = false;
    WindowHandle = init.WindowHandle;
    D3D = Direct3DCreate9(0x20);
    VsyncCallbackTimer.reset(new CVsyncCallbackTimer);
    if (D3D->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &D3DDeviceCaps) < 0)
        D3D->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_REF, &D3DDeviceCaps);

    long width = init.Width;
    long height = init.Height;
    long depth = init.Depth;
    if (width < 32)
        width = 32;
    if (height < 32)
        height = 32;

    CCreateDeviceParameters parameters;
    parameters.WinHandle = WindowHandle;
    parameters.BackBufferDimensions.X = width;
    parameters.BackBufferDimensions.Y = height;
    parameters.BackBufferBitDepth = depth;
    parameters.ZBufferBitDepth = init.ZBufferDepth;
    parameters.BackBufferCount = init.NoBackBuffers;
    parameters.RefreshRate = init.RefreshRate;
    parameters.ExclusiveMode = exclusive_mode;
    parameters.PresentationInterval.PresentImmediate = init.PresentImmediate;
    parameters.PresentationInterval.PresentImmediateIfSyncMissed = init.PresentImmediatelyIfMissedVSync;
    parameters.PresentationInterval.VSyncCount = init.PresentationIntevalVSyncCount;
    parameters.MultisampleType = init.MultisampleType;
    if (CreateDevice(parameters) != CREATE_DEVICE_SUCCESS)
        throw CGenericException();
    ResizeWindowToBackBufferSize();

    RenderManagerInitFlags = init.RenderManagerInitFlags;
    if (UsingRenderManager) {
        ShaderResourcePath = init.ShaderResourcePath;
        PRenderManager.reset(new CRenderManager(*this, ShaderResourcePath, init.RenderManagerInitFlags));
        PRenderManager->Init(D3DDevice);
        if (UsingShaderRenderManager)
            CShaderRenderManager::Get().Initialise(PRenderManager.get(), D3DDevice);
    }
    InitVirtualPixels();
}
