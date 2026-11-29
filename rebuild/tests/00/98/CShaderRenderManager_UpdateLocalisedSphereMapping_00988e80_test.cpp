// 00988e80 CShaderRenderManager::UpdateLocalisedSphereMapping
// Leaf: ?UpdateLocalisedSphereMapping@CShaderRenderManager@@AAEXXZ
// Flags: none
// Leaf identity: both donor PDBs and the call from PrepareForRender identify this private member.
// Retail-asm: 00988ed3 uses the existing shared aligned SSE multiply. FABLE_PORTABLE selects its C++ twin.
// Inline-budget: the transposed matrix wrapper expands at 00988ea5. Leaving its existing force-inline opt-in off produces an out-of-line multiply.
// Bracket: grouping the three V products places the second reciprocal-square-root seed in retail order at 00989159. The singly grouped products leave a different scalar matrix path.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_ELEMENT_ACCESS
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDSETMULTIPLY_ACCESSORS
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDSETMULTIPLY_EGOD
#define FABLE_RETAIL_CMATRIX4X4_SIMD_ORIGINAL_FLAG
#define FABLE_RETAIL_CMATRIX4X4_SETMULTIPLYTRANSPOSED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_FLASH_SQRT_SEED_PASS30
#define FABLE_RETAIL_CMATRIX4X4_SETMULTIPLYTRANSPOSED_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_SHADER_DEVICE_GETTER_SPHERE_PASS31
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#include "engine/CShaderRenderManager.h"

void CShaderRenderManager::UpdateLocalisedSphereMapping()
{
    if (CurrentVSConstantLayout->SphereMapMatrix.Count >= 2) {
#ifdef _MSC_VER
        __declspec(align(16))
#elif defined(__GNUC__)
        __attribute__((aligned(16)))
#endif
        CMatrix4x4 wvmatrix;
        wvmatrix.AlignedSetMultiplyTransposed(WorldMatrix, ViewMatrix);
        float spheremap_matrix[2][4];
        C3DVector uvect(wvmatrix(0, 0), wvmatrix(0, 1), wvmatrix(0, 2));
        uvect.Normalise();
        spheremap_matrix[0][0] = uvect.X * 0.5f;
        spheremap_matrix[0][1] = uvect.Y * 0.5f;
        spheremap_matrix[0][2] = uvect.Z * 0.5f;
        spheremap_matrix[0][3] = 0.5f;
        C3DVector vvect(-wvmatrix(1, 0), -wvmatrix(1, 1), -wvmatrix(1, 2));
        vvect.Normalise();
        spheremap_matrix[1][0] = ((vvect.X * 0.5f));
        spheremap_matrix[1][1] = ((vvect.Y * 0.5f));
        spheremap_matrix[1][2] = ((vvect.Z * 0.5f));
        spheremap_matrix[1][3] = 0.5f;
        typedef long HRESULT;
        HRESULT hr = GetD3DDevice()->SetVertexShaderConstantF(
            CurrentVSConstantLayout->SphereMapMatrix.Offset, &spheremap_matrix[0][0], 2);
    }
    UpdateFlags &= ~0x8000;
}

#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
static unsigned calls, start;
static long device_result;
static float values[2][4];
bool GEnableSIMD;
unsigned long GFastOneOverSqrtTable[128];

static void BuildTable() {
    for (unsigned i=0; i<128; ++i) {
        unsigned bits = (i | 0x1f80u) << 17;
        float value;
        memcpy(&value, &bits, sizeof value);
        value = (float)(1.0 / sqrt((double)value));
        memcpy(&bits, &value, sizeof bits);
        GFastOneOverSqrtTable[i] = ((bits + 0x2000u) >> 15) & 255u;
    }
    GFastOneOverSqrtTable[64] = 255;
}
struct TestDevice : IDirect3DDevice9 {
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
    virtual long __stdcall SetTransform(unsigned long State, const _D3DMATRIX* pMatrix) { abort(); }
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
#ifdef FABLE_RETAIL_ORIGINAL_PRIMITIVE_TO_D3D_PASS26
    virtual long __stdcall DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) { abort(); }
#else
    virtual long __stdcall DrawIndexedPrimitive(unsigned long PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) { abort(); }
#endif // FABLE_RETAIL_ORIGINAL_PRIMITIVE_TO_D3D_PASS26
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
    virtual long __stdcall SetVertexShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) {
        if (Vector4fCount != 2) abort();
        ++calls;
        start = StartRegister;
        memcpy(values, pConstantData, sizeof values);
        return device_result;
    }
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

static TestDevice device;
static CVertexShaderConstantLayout layout;
static CShaderConstantRange range;
static CMatrix4x4 input_world, input_view;
static unsigned long input_flags, output_flags;
void CVertexShaderConstantLayout::SetSphereMapMatrix(const CShaderConstantRange& source) {
    SphereMapMatrix.Offset = source.Offset;
    SphereMapMatrix.Count = source.Count;
}
void CShaderRenderManager::OnPostViewportChanged() {
    WorldMatrix = input_world;
    ViewMatrix = input_view;
    D3DDevice = &device;
    CurrentVSConstantLayout = &layout;
    UpdateFlags = input_flags;
    UpdateLocalisedSphereMapping();
    output_flags = UpdateFlags;
}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CShaderRenderManager::CShaderRenderManager() : LightPool(0,0) {}
CShaderRenderManager::~CShaderRenderManager() {}
CPixelShader::CPixelShader() {}
unsigned long CPixelShader::CountReferences() { return 0; }
CCharString CPixelShader::GetDebugName() const { return CCharString(); }
CCharString CShaderBase::GetDebugName() const { return CCharString(); }
CSimpleMemoryPool::CSimpleMemoryPool(unsigned long,unsigned long) {}
void CSimpleMemoryPool::ClearMemoryBlocks() {}
CVertexShaderConstantLayout::CVertexShaderConstantLayout() {}
CVertexShaderConstantLayout::~CVertexShaderConstantLayout() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}

CCharString CVertexShaderConstantLayout::PeekName() const { return CCharString(); }
CShaderConstantRange::CShaderConstantRange() {}
CShaderConstantRange::~CShaderConstantRange() {}

#if defined(_MSC_VER)
__declspec(align(16))
#elif defined(__GNUC__)
__attribute__((aligned(16)))
#endif
static CShaderRenderManager manager;

static void Fill(CMatrix4x4& matrix, unsigned seed) {
    for (unsigned row=0; row<4; ++row)
        for (unsigned col=0; col<4; ++col) {
            seed = seed * 1664525u + 1013904223u;
            matrix.Data[row][col] = (float)((int)(seed >> 29) - 3) * 0.25f + (row==col ? 2.0f : 0.0f);
        }
}
static void Check() {
    if (output_flags != (input_flags & ~0x8000UL)) abort();
    if (range.Count < 2) { if(calls || start!=500u) abort(); return; }
    if (calls != 1 || start!=(unsigned)range.Offset) abort();
    for (unsigned row=0; row<2; ++row) {
        double projected[3];
        double squared = 0.0;
        for (unsigned col=0; col<3; ++col) {
            double result=0;
            for (unsigned k=0;k<4;++k)
                result += (double)input_view.Data[row][k] * input_world.Data[k][col];
            projected[col] = result;
            squared += result * result;
        }
        if (values[row][3] != 0.5f) abort();
        for (unsigned col=0;col<3;++col) {
            const double expected = squared==0 ? 0.0 : projected[col] * (row==0 ? 0.5 : -0.5) / sqrt(squared);
            if (!(fabs(values[row][col] - expected) < 0.00015)) abort();
        }
    }
}
int main() {
    BuildTable();
    for(unsigned sample=0; sample<32; ++sample) {
        Fill(input_world,7u+sample*23u);
        Fill(input_view,51u+sample*11u);
        if (sample==0)
            for(unsigned j=0;j<4;++j)
                input_view.Data[0][j]=0;
        for(unsigned mode=0;mode<2;++mode)
            for(unsigned count=0;count<5;++count)
                for(unsigned f=0;f<4;++f)
                    for(unsigned result=0;result<2;++result) {
                        GEnableSIMD=mode!=0;
                        range.Count=count;
                        range.Offset=(long)(sample+3u);
                        layout.SetSphereMapMatrix(range);
                        const unsigned flags[4]={0,0x8000u,0x8001u,0x2ac75u};
                        input_flags=flags[f];
                        device_result=result ? -1L : 0L;
                        start=500;calls=0;
                        manager.OnPostViewportChanged();
                        Check();
                    }
    }
    puts("00988e80_TEST PASS");
    return 0;
}