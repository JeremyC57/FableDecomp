#include <stdio.h>
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CRENDERMANAGER2D_LIFETIME_PASS23
// 009bef80 CDisplayManager::SetViewport
// Flags: default
// Leaf: ?SetViewport@CDisplayManager@@QAEXABVC2DBoxI@@@Z
#define FABLE_RETAIL_PASS31_C2DBOXI_SETTL
#define FABLE_RETAIL_C2DBOXI_SETBR
#define FABLE_RETAIL_C2DBOXI_ACCESSORS
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_compiler.h"
#include "fable_assert.h"
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_SETVIEWPORT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_BOOL
#define FABLE_RETAIL_PASS31_RENDERCORE_VIEWPORT_NOTIFICATION
#include "stlport/fable_containers.h"
#include "engine/Direct3D9Types.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CVsyncCallbackTimer.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"

#include "engine/IDirect3D9.h"
void CDisplayManager::SetViewport(const C2DBoxI& box)
{
    C2DBoxI new_box;
    long surface_width=RenderTargetDimensions.X;
    long surface_height=RenderTargetDimensions.Y;
    FABLE_RETAIL_ASSERT(surface_width && surface_height);
    new_box.SetTLX(box.GetTLX() < 0 ? 0 : (box.GetTLX() > surface_width ? surface_width : box.GetTLX()));
    new_box.SetBRX(box.GetBRX() + 1 < 0 ? 0 : (box.GetBRX() + 1 > surface_width ? surface_width : box.GetBRX() + 1));
    new_box.SetTLY(box.GetTLY() < 0 ? 0 : (box.GetTLY() > surface_height ? surface_height : box.GetTLY()));
    new_box.SetBRY(box.GetBRY() + 1 < 0 ? 0 : (box.GetBRY() + 1 > surface_height ? surface_height : box.GetBRY() + 1));
    if (new_box.TLX == ViewportBox.TLX && new_box.TLY == ViewportBox.TLY && new_box.BRX == ViewportBox.BRX && new_box.BRY == ViewportBox.BRY)
        return;
    ViewportOffscreen = false;
    if (new_box.GetTLX() == 0 && new_box.GetBRX() == 0) {
        new_box.SetBRX(1);
        ViewportOffscreen = true;
    } else if (new_box.GetTLX() == surface_width && new_box.GetBRX() == surface_width) {
        new_box.SetTLX(surface_width - 1);
        ViewportOffscreen = true;
    }
    if (new_box.GetTLY() == 0 && new_box.GetBRY() == 0) {
        new_box.SetBRY(1);
        ViewportOffscreen = true;
    } else if (new_box.GetTLY() == surface_height && new_box.GetBRY() == surface_height) {
        new_box.SetTLY(surface_height - 1);
        ViewportOffscreen = true;
    }
    D3DViewport.X = new_box.GetTLX();
    D3DViewport.Y = new_box.GetTLY();
    D3DViewport.Width = new_box.GetBRX() - new_box.GetTLX();
    D3DViewport.Height = new_box.GetBRY() - new_box.GetTLY();
    D3DViewport.MinZ = 0.0f;
    D3DViewport.MaxZ = 1.0f;
    HRESULT ddrval = D3DDevice->SetViewport(&D3DViewport);
    if (ddrval >= 0) {
        ViewportBox = new_box;
        ViewportBoxFloat.TLX = (float)new_box.GetTLX();
        ViewportBoxFloat.TLY = (float)new_box.GetTLY();
        ViewportBoxFloat.BRX = (float)new_box.GetBRX();
        ViewportBoxFloat.BRY = (float)new_box.GetBRY();
    }
    if (PRenderManager)
        PRenderManager->OnPostViewportChanged();
    CShaderRenderManager::Get().OnPostViewportChanged();

}

#include "engine/CSystemManager.h"
static long device_result;
static int device_calls, shader_calls, core_calls, failures;
static _D3DVIEWPORT9 seen;
struct TestDevice : IDirect3DDevice9 {
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObj) { return 0; }
    virtual unsigned long __stdcall AddRef() { return 0; }
    virtual unsigned long __stdcall Release() { return 0; }
    virtual long __stdcall TestCooperativeLevel() { return 0; }
    virtual unsigned int __stdcall GetAvailableTextureMem() { return 0; }
    virtual long __stdcall EvictManagedResources() { return 0; }
    virtual long __stdcall GetDirect3D(IDirect3D9** ppD3D9) { return 0; }
    virtual long __stdcall GetDeviceCaps(_D3DCAPS9* pCaps) { return 0; }
    virtual long __stdcall GetDisplayMode(unsigned int iSwapChain, _D3DDISPLAYMODE* pMode) { return 0; }
    virtual long __stdcall GetCreationParameters(_D3DDEVICE_CREATION_PARAMETERS* pParameters) { return 0; }
    virtual long __stdcall SetCursorProperties(unsigned int XHotSpot, unsigned int YHotSpot, IDirect3DSurface9* pCursorBitmap) { return 0; }
    virtual void __stdcall SetCursorPosition(int X, int Y, unsigned long Flags) { }
    virtual int __stdcall ShowCursor(int bShow) { return 0; }
    virtual long __stdcall CreateAdditionalSwapChain(_D3DPRESENT_PARAMETERS_* pPresentationParameters, IDirect3DSwapChain9** pSwapChain) { return 0; }
    virtual long __stdcall GetSwapChain(unsigned int iSwapChain, IDirect3DSwapChain9** pSwapChain) { return 0; }
    virtual unsigned int __stdcall GetNumberOfSwapChains() { return 0; }
    virtual long __stdcall Reset(_D3DPRESENT_PARAMETERS_* pPresentationParameters) { return 0; }
    virtual long __stdcall Present(const tagRECT* pSourceRect, const tagRECT* pDestRect, HWND__* hDestWindowOverride, const _RGNDATA* pDirtyRegion) { return 0; }
    virtual long __stdcall GetBackBuffer(unsigned int iSwapChain, unsigned int iBackBuffer, unsigned long Type, IDirect3DSurface9** ppBackBuffer) { return 0; }
    virtual long __stdcall GetRasterStatus(unsigned int iSwapChain, _D3DRASTER_STATUS* pRasterStatus) { return 0; }
    virtual long __stdcall SetDialogBoxMode(int bEnableDialogs) { return 0; }
    virtual void __stdcall SetGammaRamp(unsigned int iSwapChain, unsigned long Flags, const _D3DGAMMARAMP* pRamp) { }
    virtual void __stdcall GetGammaRamp(unsigned int iSwapChain, _D3DGAMMARAMP* pRamp) { }
    virtual long __stdcall CreateTexture(unsigned int Width, unsigned int Height, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DTexture9** ppTexture, void** pSharedHandle) { return 0; }
    virtual long __stdcall CreateVolumeTexture(unsigned int Width, unsigned int Height, unsigned int Depth, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DVolumeTexture9** ppVolumeTexture, void** pSharedHandle) { return 0; }
    virtual long __stdcall CreateCubeTexture(unsigned int EdgeLength, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DCubeTexture9** ppCubeTexture, void** pSharedHandle) { return 0; }
    virtual long __stdcall CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF, unsigned long Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void** pSharedHandle) { return 0; }
    virtual long __stdcall CreateIndexBuffer(unsigned int Length, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DIndexBuffer9** ppIndexBuffer, void** pSharedHandle) { return 0; }
    virtual long __stdcall CreateRenderTarget(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Lockable, IDirect3DSurface9** ppSurface, void** pSharedHandle) { return 0; }
    virtual long __stdcall CreateDepthStencilSurface(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Discard, IDirect3DSurface9** ppSurface, void** pSharedHandle) { return 0; }
    virtual long __stdcall UpdateSurface(IDirect3DSurface9* pSourceSurface, const tagRECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, const tagPOINT* pDestPoint) { return 0; }
    virtual long __stdcall UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture) { return 0; }
    virtual long __stdcall GetRenderTargetData(IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface) { return 0; }
    virtual long __stdcall GetFrontBufferData(unsigned int iSwapChain, IDirect3DSurface9* pDestSurface) { return 0; }
    virtual long __stdcall StretchRect(IDirect3DSurface9* pSourceSurface, const tagRECT* pSourceRect, IDirect3DSurface9* pDestSurface, const tagRECT* pDestRect, unsigned long Filter) { return 0; }
    virtual long __stdcall ColorFill(IDirect3DSurface9* pSurface, const tagRECT* pRect, unsigned long color) { return 0; }
    virtual long __stdcall CreateOffscreenPlainSurface(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long Pool, IDirect3DSurface9** ppSurface, void** pSharedHandle) { return 0; }
    virtual long __stdcall SetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9* pRenderTarget) { return 0; }
    virtual long __stdcall GetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9** ppRenderTarget) { return 0; }
    virtual long __stdcall SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) { return 0; }
    virtual long __stdcall GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) { return 0; }
    virtual long __stdcall BeginScene() { return 0; }
    virtual long __stdcall EndScene() { return 0; }
    virtual long __stdcall Clear(unsigned long Count, const _D3DRECT* pRects, unsigned long Flags, unsigned long Color, float Z, unsigned long Stencil) { return 0; }
    virtual long __stdcall SetTransform(unsigned long State, const _D3DMATRIX* pMatrix) { return 0; }
    virtual long __stdcall GetTransform(unsigned long State, _D3DMATRIX* pMatrix) { return 0; }
    virtual long __stdcall MultiplyTransform(unsigned long, const _D3DMATRIX*) { return 0; }
    virtual long __stdcall SetViewport(const _D3DVIEWPORT9* pViewport) { ++device_calls; seen=*pViewport; return device_result; }
    virtual long __stdcall GetViewport(_D3DVIEWPORT9* pViewport) { return 0; }
    virtual long __stdcall SetMaterial(const _D3DMATERIAL9* pMaterial) { return 0; }
    virtual long __stdcall GetMaterial(_D3DMATERIAL9* pMaterial) { return 0; }
    virtual long __stdcall SetLight(unsigned long Index, const _D3DLIGHT9*) { return 0; }
    virtual long __stdcall GetLight(unsigned long Index, _D3DLIGHT9*) { return 0; }
    virtual long __stdcall LightEnable(unsigned long Index, int Enable) { return 0; }
    virtual long __stdcall GetLightEnable(unsigned long Index, int* pEnable) { return 0; }
    virtual long __stdcall SetClipPlane(unsigned long Index, const float* pPlane) { return 0; }
    virtual long __stdcall GetClipPlane(unsigned long Index, float* pPlane) { return 0; }
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) { return 0; }
    virtual long __stdcall GetRenderState(unsigned long State, unsigned long* pValue) { return 0; }
    virtual long __stdcall CreateStateBlock(unsigned long Type, IDirect3DStateBlock9** ppSB) { return 0; }
    virtual long __stdcall BeginStateBlock() { return 0; }
    virtual long __stdcall EndStateBlock(IDirect3DStateBlock9** ppSB) { return 0; }
    virtual long __stdcall SetClipStatus(const _D3DCLIPSTATUS9* pClipStatus) { return 0; }
    virtual long __stdcall GetClipStatus(_D3DCLIPSTATUS9* pClipStatus) { return 0; }
    virtual long __stdcall GetTexture(unsigned long Stage, IDirect3DBaseTexture9** ppTexture) { return 0; }
    virtual long __stdcall SetTexture(unsigned long Stage, IDirect3DBaseTexture9* pTexture) { return 0; }
    virtual long __stdcall GetTextureStageState(unsigned long Stage, unsigned long Type, unsigned long* pValue) { return 0; }
    virtual long __stdcall SetTextureStageState(unsigned long Stage, unsigned long Type, unsigned long Value) { return 0; }
    virtual long __stdcall GetSamplerState(unsigned long Sampler, unsigned long Type, unsigned long* pValue) { return 0; }
    virtual long __stdcall SetSamplerState(unsigned long Sampler, unsigned long Type, unsigned long Value) { return 0; }
    virtual long __stdcall ValidateDevice(unsigned long* pNumPasses) { return 0; }
    virtual long __stdcall SetPaletteEntries(unsigned int PaletteNumber, const tagPALETTEENTRY* pEntries) { return 0; }
    virtual long __stdcall GetPaletteEntries(unsigned int PaletteNumber, tagPALETTEENTRY* pEntries) { return 0; }
    virtual long __stdcall SetCurrentTexturePalette(unsigned int PaletteNumber) { return 0; }
    virtual long __stdcall GetCurrentTexturePalette(unsigned int* PaletteNumber) { return 0; }
    virtual long __stdcall SetScissorRect(const tagRECT* pRect) { return 0; }
    virtual long __stdcall GetScissorRect(tagRECT* pRect) { return 0; }
    virtual long __stdcall SetSoftwareVertexProcessing(int bSoftware) { return 0; }
    virtual int __stdcall GetSoftwareVertexProcessing() { return 0; }
    virtual long __stdcall SetNPatchMode(float nSegments) { return 0; }
    virtual float __stdcall GetNPatchMode() { return 0; }
    virtual long __stdcall DrawPrimitive(unsigned long PrimitiveType, unsigned int StartVertex, unsigned int PrimitiveCount) { return 0; }
#ifdef FABLE_RETAIL_ORIGINAL_PRIMITIVE_TO_D3D_PASS26
    virtual long __stdcall DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) { return 0; }
#else
    virtual long __stdcall DrawIndexedPrimitive(unsigned long PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) { return 0; }
#endif // FABLE_RETAIL_ORIGINAL_PRIMITIVE_TO_D3D_PASS26
    virtual long __stdcall DrawPrimitiveUP(unsigned long PrimitiveType, unsigned int PrimitiveCount, const void* pVertexStreamZeroData, unsigned int VertexStreamZeroStride) { return 0; }
    virtual long __stdcall DrawIndexedPrimitiveUP(unsigned long PrimitiveType, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int PrimitiveCount, const void* pIndexData, unsigned long IndexDataFormat, const void* pVertexStreamZeroData, unsigned int VertexStreamZeroStride) { return 0; }
    virtual long __stdcall ProcessVertices(unsigned int SrcStartIndex, unsigned int DestIndex, unsigned int VertexCount, IDirect3DVertexBuffer9* pDestBuffer, IDirect3DVertexDeclaration9* pVertexDecl, unsigned long Flags) { return 0; }
    virtual long __stdcall CreateVertexDeclaration(const _D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl) { return 0; }
    virtual long __stdcall SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl) { return 0; }
    virtual long __stdcall GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl) { return 0; }
    virtual long __stdcall SetFVF(unsigned long FVF) { return 0; }
    virtual long __stdcall GetFVF(unsigned long* pFVF) { return 0; }
    virtual long __stdcall CreateVertexShader(const unsigned long* pFunction, IDirect3DVertexShader9** ppShader) { return 0; }
    virtual long __stdcall SetVertexShader(IDirect3DVertexShader9* pShader) { return 0; }
    virtual long __stdcall GetVertexShader(IDirect3DVertexShader9** ppShader) { return 0; }
    virtual long __stdcall SetVertexShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) { return 0; }
    virtual long __stdcall GetVertexShaderConstantF(unsigned int StartRegister, float* pConstantData, unsigned int Vector4fCount) { return 0; }
    virtual long __stdcall SetVertexShaderConstantI(unsigned int StartRegister, const int* pConstantData, unsigned int Vector4iCount) { return 0; }
    virtual long __stdcall GetVertexShaderConstantI(unsigned int StartRegister, int* pConstantData, unsigned int Vector4iCount) { return 0; }
    virtual long __stdcall SetVertexShaderConstantB(unsigned int StartRegister, const int* pConstantData, unsigned int BoolCount) { return 0; }
    virtual long __stdcall GetVertexShaderConstantB(unsigned int StartRegister, int* pConstantData, unsigned int BoolCount) { return 0; }
    virtual long __stdcall SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) { return 0; }
    virtual long __stdcall GetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9** ppStreamData, unsigned int* pOffsetInBytes, unsigned int* pStride) { return 0; }
    virtual long __stdcall SetStreamSourceFreq(unsigned int StreamNumber, unsigned int Setting) { return 0; }
    virtual long __stdcall GetStreamSourceFreq(unsigned int StreamNumber, unsigned int* pSetting) { return 0; }
    virtual long __stdcall SetIndices(IDirect3DIndexBuffer9* pIndexData) { return 0; }
    virtual long __stdcall GetIndices(IDirect3DIndexBuffer9** ppIndexData) { return 0; }
    virtual long __stdcall CreatePixelShader(const unsigned long* pFunction, IDirect3DPixelShader9** ppShader) { return 0; }
    virtual long __stdcall SetPixelShader(IDirect3DPixelShader9* pShader) { return 0; }
    virtual long __stdcall GetPixelShader(IDirect3DPixelShader9** ppShader) { return 0; }
    virtual long __stdcall SetPixelShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) { return 0; }
    virtual long __stdcall GetPixelShaderConstantF(unsigned int StartRegister, float* pConstantData, unsigned int Vector4fCount) { return 0; }
    virtual long __stdcall SetPixelShaderConstantI(unsigned int StartRegister, const int* pConstantData, unsigned int Vector4iCount) { return 0; }
    virtual long __stdcall GetPixelShaderConstantI(unsigned int StartRegister, int* pConstantData, unsigned int Vector4iCount) { return 0; }
    virtual long __stdcall SetPixelShaderConstantB(unsigned int StartRegister, const int* pConstantData, unsigned int BoolCount) { return 0; }
    virtual long __stdcall GetPixelShaderConstantB(unsigned int StartRegister, int* pConstantData, unsigned int BoolCount) { return 0; }
    virtual long __stdcall DrawRectPatch(unsigned int Handle, const float* pNumSegs, const _D3DRECTPATCH_INFO* pRectPatchInfo) { return 0; }
    virtual long __stdcall DrawTriPatch(unsigned int Handle, const float* pNumSegs, const _D3DTRIPATCH_INFO* pTriPatchInfo) { return 0; }
    virtual long __stdcall DeletePatch(unsigned int Handle) { return 0; }
    virtual long __stdcall CreateQuery(unsigned long Type, IDirect3DQuery9** ppQuery) { return 0; }

};
static TestDevice test_device;
CShaderRenderManager CShaderRenderManager::SingletonInstance;
void CShaderRenderManager::OnPostViewportChanged() { ++shader_calls; }
void CRenderManagerCore::OnPostViewportChanged() { ++core_calls; }
CDisplayManager::CDisplayManager(CSystemManager& system) : SystemManager(system) {
    D3DDevice=&test_device;
    RenderTargetDimensions.X=100;
    RenderTargetDimensions.Y=80;
    C2DBoxI box;
    ViewportBox.TLX=-4; ViewportBox.TLY=-4; ViewportBox.BRX=-4; ViewportBox.BRY=-4;
    box.TLX=-4; box.TLY=4; box.BRX=110; box.BRY=44;
    SetViewport(box);
    if (seen.X!=0 || seen.Y!=4 || seen.Width!=100 || seen.Height!=41 ||
        seen.MinZ!=0.0f || seen.MaxZ!=1.0f || ViewportOffscreen ||
        ViewportBoxFloat.BRX!=100.0f || ViewportBoxFloat.BRY!=45.0f) ++failures;
    SetViewport(box);
    if (device_calls!=1 || shader_calls!=1) ++failures;
    box.TLX=-7; box.BRX=-5; box.TLY=-2; box.BRY=-2;
    SetViewport(box);
    if (seen.Width!=1 || seen.Height!=1 || seen.X!=0 || seen.Y!=0 || !ViewportOffscreen) ++failures;
    box.TLX=111; box.BRX=116; box.TLY=95; box.BRY=120;
    SetViewport(box);
    if (seen.X!=99 || seen.Y!=79 || seen.Width!=1 || seen.Height!=1 || !ViewportOffscreen) ++failures;
    device_result=-1;
    box.TLX=5; box.BRX=6; box.TLY=7; box.BRY=9;
    SetViewport(box);
    if (ViewportBox.TLX!=99 || ViewportBox.TLY!=79 || seen.Width!=2 || seen.Height!=3 || ViewportOffscreen) ++failures;
    device_result=0;
    SetViewport(box);
    if (ViewportBox.TLX!=5 || ViewportBoxFloat.TLY!=7.0f || shader_calls!=5 || core_calls!=0) ++failures;
    CWideString title;
    PRenderManager.reset(new CRenderManager(*this,title,0));
    box.BRX=7;
    SetViewport(box);
    if (core_calls!=1 || shader_calls!=6 || device_calls!=6) ++failures;
    PRenderManager.reset();

}
int main() {
    CSystemManager system;
    CDisplayManager display(system);
    if(failures) return 1;
    puts("009bef80_TEST PASS");
    return 0;
}
bool FABLE_FASTCALL GFAssertFailed(const char*,const char*,const char*,unsigned long) { ++failures; return false; }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBusyResourceManager::CBusyResourceManager() {}
CInitBaseClass::CInitBaseClass() {}
CInitBaseClass::~CInitBaseClass() {}
CWideString::CWideString() {}
CWideString::~CWideString() {}
CShaderRenderManager::CShaderRenderManager() : LightPool(0,0) {}
CShaderRenderManager::~CShaderRenderManager() {}
CDisplayManager::~CDisplayManager() {}
CPixelShader::CPixelShader() {}
unsigned long CPixelShader::CountReferences() { return 0; }
CCharString CPixelShader::GetDebugName() const { return CCharString(); }
CCharString CShaderBase::GetDebugName() const { return CCharString(); }
CSimpleMemoryPool::CSimpleMemoryPool(unsigned long,unsigned long) {}
void CSimpleMemoryPool::ClearMemoryBlocks() {}
CVertexShaderConstantLayout::CVertexShaderConstantLayout() {}
CVertexShaderConstantLayout::~CVertexShaderConstantLayout() {}
CBusyResourceManager::~CBusyResourceManager() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}

CCharString CVertexShaderConstantLayout::PeekName() const { return CCharString(); }
CShaderConstantRange::CShaderConstantRange() {}
CShaderConstantRange::~CShaderConstantRange() {}

CRenderManager::CRenderManager(CDisplayManager& display, const CWideString& title, unsigned long flags)
    : CRenderManager2D(display,title,flags) {}
CRenderManager2D::CRenderManager2D(CDisplayManager& display,const CWideString&,unsigned long flags)
    : CRenderManagerCore(display,flags) {}
CRenderManager2D::~CRenderManager2D() {}
CRenderManagerCore::CRenderManagerCore(CDisplayManager&,unsigned long flags)
    : CRenderStateManager(flags) {}
CRenderManagerCore::~CRenderManagerCore() {}
CRenderStateManager::CRenderStateManager(unsigned long) {}
CRenderStateManager::~CRenderStateManager() {}
CRenderStateManager::CStateInfo::CStateInfo() {}
CRenderStateManager::CDeviceState::CDeviceState() {}
