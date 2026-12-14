#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_WORLD_MATRIX_PASS33
#include "engine/CMatrix3x4.h"
#include "engine/CRenderManagerCore.h"

struct Device : IDirect3DDevice9 {
    _D3DMATRIX result;
    unsigned calls;
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObj) { abort(); }
    virtual unsigned long __stdcall AddRef() { abort(); }
    virtual unsigned long __stdcall Release() { abort(); }
    virtual long __stdcall TestCooperativeLevel() { abort(); }
    virtual unsigned int __stdcall GetAvailableTextureMem() { abort(); }
    virtual long __stdcall EvictManagedResources() { abort(); }
    virtual long __stdcall GetDirect3D(IDirect3D9** ppD3D9) { abort(); }
    virtual long __stdcall GetDeviceCaps(_D3DCAPS9* pCaps) { abort(); }
    virtual long __stdcall GetDisplayMode(unsigned int iSwapChain, _D3DDISPLAYMODE* pMode) { abort(); }
    virtual long __stdcall GetCreationParameters(_D3DDEVICE_CREATION_PARAMETERS* pParameters) { abort(); }
    virtual long __stdcall SetCursorProperties(unsigned int XHotSpot, unsigned int YHotSpot, IDirect3DSurface9* pCursorBitmap) { abort(); }
    virtual void __stdcall SetCursorPosition(int X, int Y, unsigned long Flags) { abort(); }
    virtual int __stdcall ShowCursor(int bShow) { abort(); }
    virtual long __stdcall CreateAdditionalSwapChain(_D3DPRESENT_PARAMETERS_* pPresentationParameters, IDirect3DSwapChain9** pSwapChain) { abort(); }
    virtual long __stdcall GetSwapChain(unsigned int iSwapChain, IDirect3DSwapChain9** pSwapChain) { abort(); }
    virtual unsigned int __stdcall GetNumberOfSwapChains() { abort(); }
    virtual long __stdcall Reset(_D3DPRESENT_PARAMETERS_* pPresentationParameters) { abort(); }
    virtual long __stdcall Present(const tagRECT* pSourceRect, const tagRECT* pDestRect, HWND__* hDestWindowOverride, const _RGNDATA* pDirtyRegion) { abort(); }
    virtual long __stdcall GetBackBuffer(unsigned int iSwapChain, unsigned int iBackBuffer, unsigned long Type, IDirect3DSurface9** ppBackBuffer) { abort(); }
    virtual long __stdcall GetRasterStatus(unsigned int iSwapChain, _D3DRASTER_STATUS* pRasterStatus) { abort(); }
    virtual long __stdcall SetDialogBoxMode(int bEnableDialogs) { abort(); }
    virtual void __stdcall SetGammaRamp(unsigned int iSwapChain, unsigned long Flags, const _D3DGAMMARAMP* pRamp) { abort(); }
    virtual void __stdcall GetGammaRamp(unsigned int iSwapChain, _D3DGAMMARAMP* pRamp) { abort(); }
    virtual long __stdcall CreateTexture(unsigned int Width, unsigned int Height, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DTexture9** ppTexture, void** pSharedHandle) { abort(); }
    virtual long __stdcall CreateVolumeTexture(unsigned int Width, unsigned int Height, unsigned int Depth, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DVolumeTexture9** ppVolumeTexture, void** pSharedHandle) { abort(); }
    virtual long __stdcall CreateCubeTexture(unsigned int EdgeLength, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DCubeTexture9** ppCubeTexture, void** pSharedHandle) { abort(); }
    virtual long __stdcall CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF, unsigned long Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void** pSharedHandle) { abort(); }
    virtual long __stdcall CreateIndexBuffer(unsigned int Length, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DIndexBuffer9** ppIndexBuffer, void** pSharedHandle) { abort(); }
    virtual long __stdcall CreateRenderTarget(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Lockable, IDirect3DSurface9** ppSurface, void** pSharedHandle) { abort(); }
    virtual long __stdcall CreateDepthStencilSurface(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Discard, IDirect3DSurface9** ppSurface, void** pSharedHandle) { abort(); }
    virtual long __stdcall UpdateSurface(IDirect3DSurface9* pSourceSurface, const tagRECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, const tagPOINT* pDestPoint) { abort(); }
    virtual long __stdcall UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture) { abort(); }
    virtual long __stdcall GetRenderTargetData(IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface) { abort(); }
    virtual long __stdcall GetFrontBufferData(unsigned int iSwapChain, IDirect3DSurface9* pDestSurface) { abort(); }
    virtual long __stdcall StretchRect(IDirect3DSurface9* pSourceSurface, const tagRECT* pSourceRect, IDirect3DSurface9* pDestSurface, const tagRECT* pDestRect, unsigned long Filter) { abort(); }
    virtual long __stdcall ColorFill(IDirect3DSurface9* pSurface, const tagRECT* pRect, unsigned long color) { abort(); }
    virtual long __stdcall CreateOffscreenPlainSurface(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long Pool, IDirect3DSurface9** ppSurface, void** pSharedHandle) { abort(); }
    virtual long __stdcall SetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9* pRenderTarget) { abort(); }
    virtual long __stdcall GetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9** ppRenderTarget) { abort(); }
    virtual long __stdcall SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) { abort(); }
    virtual long __stdcall GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) { abort(); }
    virtual long __stdcall BeginScene() { abort(); }
    virtual long __stdcall EndScene() { abort(); }
    virtual long __stdcall Clear(unsigned long Count, const _D3DRECT* pRects, unsigned long Flags, unsigned long Color, float Z, unsigned long Stencil) { abort(); }
    virtual long __stdcall SetTransform(unsigned long State, const _D3DMATRIX* pMatrix) {
        assert(State==0x100 && pMatrix);
        result=*pMatrix;
        ++calls;
        return 0;
    }
    virtual long __stdcall GetTransform(unsigned long State, _D3DMATRIX* pMatrix) { abort(); }
    virtual long __stdcall MultiplyTransform(unsigned long, const _D3DMATRIX*) { abort(); }
    virtual long __stdcall SetViewport(const _D3DVIEWPORT9* pViewport) { abort(); }
    virtual long __stdcall GetViewport(_D3DVIEWPORT9* pViewport) { abort(); }
    virtual long __stdcall SetMaterial(const _D3DMATERIAL9* pMaterial) { abort(); }
    virtual long __stdcall GetMaterial(_D3DMATERIAL9* pMaterial) { abort(); }
    virtual long __stdcall SetLight(unsigned long Index, const _D3DLIGHT9*) { abort(); }
    virtual long __stdcall GetLight(unsigned long Index, _D3DLIGHT9*) { abort(); }
    virtual long __stdcall LightEnable(unsigned long Index, int Enable) { abort(); }
    virtual long __stdcall GetLightEnable(unsigned long Index, int* pEnable) { abort(); }
    virtual long __stdcall SetClipPlane(unsigned long Index, const float* pPlane) { abort(); }
    virtual long __stdcall GetClipPlane(unsigned long Index, float* pPlane) { abort(); }
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) { abort(); }
    virtual long __stdcall GetRenderState(unsigned long State, unsigned long* pValue) { abort(); }
    virtual long __stdcall CreateStateBlock(unsigned long Type, IDirect3DStateBlock9** ppSB) { abort(); }
    virtual long __stdcall BeginStateBlock() { abort(); }
    virtual long __stdcall EndStateBlock(IDirect3DStateBlock9** ppSB) { abort(); }
    virtual long __stdcall SetClipStatus(const _D3DCLIPSTATUS9* pClipStatus) { abort(); }
    virtual long __stdcall GetClipStatus(_D3DCLIPSTATUS9* pClipStatus) { abort(); }
    virtual long __stdcall GetTexture(unsigned long Stage, IDirect3DBaseTexture9** ppTexture) { abort(); }
    virtual long __stdcall SetTexture(unsigned long Stage, IDirect3DBaseTexture9* pTexture) { abort(); }
    virtual long __stdcall GetTextureStageState(unsigned long Stage, unsigned long Type, unsigned long* pValue) { abort(); }
    virtual long __stdcall SetTextureStageState(unsigned long Stage, unsigned long Type, unsigned long Value) { abort(); }
    virtual long __stdcall GetSamplerState(unsigned long Sampler, unsigned long Type, unsigned long* pValue) { abort(); }
    virtual long __stdcall SetSamplerState(unsigned long Sampler, unsigned long Type, unsigned long Value) { abort(); }
    virtual long __stdcall ValidateDevice(unsigned long* pNumPasses) { abort(); }
    virtual long __stdcall SetPaletteEntries(unsigned int PaletteNumber, const tagPALETTEENTRY* pEntries) { abort(); }
    virtual long __stdcall GetPaletteEntries(unsigned int PaletteNumber, tagPALETTEENTRY* pEntries) { abort(); }
    virtual long __stdcall SetCurrentTexturePalette(unsigned int PaletteNumber) { abort(); }
    virtual long __stdcall GetCurrentTexturePalette(unsigned int* PaletteNumber) { abort(); }
    virtual long __stdcall SetScissorRect(const tagRECT* pRect) { abort(); }
    virtual long __stdcall GetScissorRect(tagRECT* pRect) { abort(); }
    virtual long __stdcall SetSoftwareVertexProcessing(int bSoftware) { abort(); }
    virtual int __stdcall GetSoftwareVertexProcessing() { abort(); }
    virtual long __stdcall SetNPatchMode(float nSegments) { abort(); }
    virtual float __stdcall GetNPatchMode() { abort(); }
    virtual long __stdcall DrawPrimitive(unsigned long PrimitiveType, unsigned int StartVertex, unsigned int PrimitiveCount) { abort(); }
    virtual long __stdcall DrawIndexedPrimitive(unsigned long PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) { abort(); }
    virtual long __stdcall DrawPrimitiveUP(unsigned long PrimitiveType, unsigned int PrimitiveCount, const void* pVertexStreamZeroData, unsigned int VertexStreamZeroStride) { abort(); }
    virtual long __stdcall DrawIndexedPrimitiveUP(unsigned long PrimitiveType, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int PrimitiveCount, const void* pIndexData, unsigned long IndexDataFormat, const void* pVertexStreamZeroData, unsigned int VertexStreamZeroStride) { abort(); }
    virtual long __stdcall ProcessVertices(unsigned int SrcStartIndex, unsigned int DestIndex, unsigned int VertexCount, IDirect3DVertexBuffer9* pDestBuffer, IDirect3DVertexDeclaration9* pVertexDecl, unsigned long Flags) { abort(); }
    virtual long __stdcall CreateVertexDeclaration(const _D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl) { abort(); }
    virtual long __stdcall SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl) { abort(); }
    virtual long __stdcall GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl) { abort(); }
    virtual long __stdcall SetFVF(unsigned long FVF) { abort(); }
    virtual long __stdcall GetFVF(unsigned long* pFVF) { abort(); }
    virtual long __stdcall CreateVertexShader(const unsigned long* pFunction, IDirect3DVertexShader9** ppShader) { abort(); }
    virtual long __stdcall SetVertexShader(IDirect3DVertexShader9* pShader) { abort(); }
    virtual long __stdcall GetVertexShader(IDirect3DVertexShader9** ppShader) { abort(); }
    virtual long __stdcall SetVertexShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) { abort(); }
    virtual long __stdcall GetVertexShaderConstantF(unsigned int StartRegister, float* pConstantData, unsigned int Vector4fCount) { abort(); }
    virtual long __stdcall SetVertexShaderConstantI(unsigned int StartRegister, const int* pConstantData, unsigned int Vector4iCount) { abort(); }
    virtual long __stdcall GetVertexShaderConstantI(unsigned int StartRegister, int* pConstantData, unsigned int Vector4iCount) { abort(); }
    virtual long __stdcall SetVertexShaderConstantB(unsigned int StartRegister, const int* pConstantData, unsigned int BoolCount) { abort(); }
    virtual long __stdcall GetVertexShaderConstantB(unsigned int StartRegister, int* pConstantData, unsigned int BoolCount) { abort(); }
    virtual long __stdcall SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) { abort(); }
    virtual long __stdcall GetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9** ppStreamData, unsigned int* pOffsetInBytes, unsigned int* pStride) { abort(); }
    virtual long __stdcall SetStreamSourceFreq(unsigned int StreamNumber, unsigned int Setting) { abort(); }
    virtual long __stdcall GetStreamSourceFreq(unsigned int StreamNumber, unsigned int* pSetting) { abort(); }
    virtual long __stdcall SetIndices(IDirect3DIndexBuffer9* pIndexData) { abort(); }
    virtual long __stdcall GetIndices(IDirect3DIndexBuffer9** ppIndexData) { abort(); }
    virtual long __stdcall CreatePixelShader(const unsigned long* pFunction, IDirect3DPixelShader9** ppShader) { abort(); }
    virtual long __stdcall SetPixelShader(IDirect3DPixelShader9* pShader) { abort(); }
    virtual long __stdcall GetPixelShader(IDirect3DPixelShader9** ppShader) { abort(); }
    virtual long __stdcall SetPixelShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) { abort(); }
    virtual long __stdcall GetPixelShaderConstantF(unsigned int StartRegister, float* pConstantData, unsigned int Vector4fCount) { abort(); }
    virtual long __stdcall SetPixelShaderConstantI(unsigned int StartRegister, const int* pConstantData, unsigned int Vector4iCount) { abort(); }
    virtual long __stdcall GetPixelShaderConstantI(unsigned int StartRegister, int* pConstantData, unsigned int Vector4iCount) { abort(); }
    virtual long __stdcall SetPixelShaderConstantB(unsigned int StartRegister, const int* pConstantData, unsigned int BoolCount) { abort(); }
    virtual long __stdcall GetPixelShaderConstantB(unsigned int StartRegister, int* pConstantData, unsigned int BoolCount) { abort(); }
    virtual long __stdcall DrawRectPatch(unsigned int Handle, const float* pNumSegs, const _D3DRECTPATCH_INFO* pRectPatchInfo) { abort(); }
    virtual long __stdcall DrawTriPatch(unsigned int Handle, const float* pNumSegs, const _D3DTRIPATCH_INFO* pTriPatchInfo) { abort(); }
    virtual long __stdcall DeletePatch(unsigned int Handle) { abort(); }
    virtual long __stdcall CreateQuery(unsigned long Type, IDirect3DQuery9** ppQuery) { abort(); }
};

int main()
{
    Device device;
    device.calls=0;
    union { unsigned long align; unsigned char data[sizeof(CRenderManagerCore)]; } storage;
    memset(&storage,0,sizeof storage);
    CRenderManagerCore* renderer=reinterpret_cast<CRenderManagerCore*>(&storage);
    renderer->PD3DDevice=&device;
    assert(sizeof(CMatrix3x4)==48 && sizeof(device.result)==64);
    for (int i=0; i<4096; ++i) {
        float input[12], expected[16], received[16];
        for (int r=0; r<4; ++r) {
            for (int c=0; c<3; ++c)
                expected[4*r+c]=input[3*r+c]=(float)((i*31+r*43+c*61)%65537-32768)*0.125f;
            expected[4*r+3]=(r==3) ? 1.0f : 0.0f;
        }
        CMatrix3x4 matrix;
        memcpy(&matrix,input,sizeof input);
        renderer->SetWorldTransform(matrix);
        memcpy(received,&device.result,sizeof received);
        assert(device.calls==unsigned(i+1));
        assert(!memcmp(&matrix,input,sizeof input));
        assert(!memcmp(expected,received,sizeof expected));
    }
    puts("4096 world transforms, all 16 components checked");
    puts("00a0b140_TEST PASS");
    return 0;
}
