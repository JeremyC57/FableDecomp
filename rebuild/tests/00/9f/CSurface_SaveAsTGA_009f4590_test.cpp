// The graded CSurface object performs the buffer allocation, encoding and file writes.
// The fixture supplies a pitched D3D surface, a scratch device, and a memory-backed disk file.
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_TGA_DISK_POSITION_PASS29
#define FABLE_RETAIL_TGA_PIXEL_RECORDS_PASS29
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER
// Leaf: ?SaveAsTGA@CSurface@@QBE_NABVCWideString@@PBVC2DExtentsI@@_N@Z
// Flags: /O2 /Oy /Gr /GS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26
#define FABLE_RETAIL_CSURFACE_COPYFROMSURFACE
#define FABLE_RETAIL_CSURFACE_READONLYLOCK
#define FABLE_RETAIL_CSURFACE_LOCK
#define FABLE_RETAIL_CSURFACE_SAVEASTGA
#define FABLE_RETAIL_CSURFACE_BITMAP
#define FABLE_RETAIL_CSURFACE_DIMENSIONS_INLINE
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CSURFACELOCKEDRECT_ORIGINAL_IMPLICIT_CTORS_PASS26
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_GETBYTESIZE
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CBaseClassNonCopyable.h"
#define private public
#define protected public
#include "engine/Direct3DSurface9.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CPixelFormat.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/CDisplayManager.h"
#include "engine/CSystemManager.h"
#include "engine/CSurface.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CArray.h"
#include "engine/SurfaceTGAPixels.h"
#include "engine/CFileInformation.h"
#undef protected
#undef private

static int failures, initialises, copies, locks, unlocks, destroyed, closes, writes;
static int width, height, source_width, source_height, pitch_padding;
static long file_size, file_offset;
static bool alpha, lock_fails;
static const CWideString* expected_filename;
static unsigned char encoded[18+260*260*4];
#define CHECK(c) do { if (!(c)) { if (failures < 8) printf("FAIL line %d %s\n", __LINE__, #c); ++failures; } } while (0)
struct FakeSurface : public IDirect3DSurface9 {
    int width, height, pitch, start; _D3DFORMAT format; unsigned char* bytes; unsigned long refs; bool heap; int descs;
    FakeSurface() : width(0), height(0), pitch(0), start(0), bytes(0), format(D3DFMT_A8R8G8B8), refs(1), heap(false), descs(0) {}
    virtual long FABLE_STDCALL QueryInterface(const _GUID&, void**) { return -1; }
    virtual unsigned long FABLE_STDCALL AddRef() { return ++refs; }
    virtual unsigned long FABLE_STDCALL Release() { unsigned long r = --refs; if (!r && heap) { ++destroyed; delete[] bytes; delete this; } return r; }
    virtual long FABLE_STDCALL GetDevice(IDirect3DDevice9**) { return -1; }
    virtual long FABLE_STDCALL SetPrivateData(const _GUID&, const void*, unsigned long, unsigned long) { return -1; }
    virtual long FABLE_STDCALL GetPrivateData(const _GUID&, void*, unsigned long*) { return -1; }
    virtual long FABLE_STDCALL FreePrivateData(const _GUID&) { return -1; }
    virtual unsigned long FABLE_STDCALL SetPriority(unsigned long) { return 0; }
    virtual unsigned long FABLE_STDCALL GetPriority() { return 0; }
    virtual void FABLE_STDCALL PreLoad() {}
    virtual _D3DRESOURCETYPE FABLE_STDCALL GetType() { return D3DRTYPE_SURFACE; }
    virtual long FABLE_STDCALL GetContainer(const _GUID&, void**) { return -1; }
    virtual long FABLE_STDCALL GetDesc(_D3DSURFACE_DESC* desc) { ++descs; memset(desc, 0, sizeof *desc); desc->Format = format; desc->Type = D3DRTYPE_SURFACE; desc->Width = width; desc->Height = height; return 0; }
    virtual long FABLE_STDCALL LockRect(_D3DLOCKED_RECT* out, const tagRECT* rect, unsigned long flags) {
        CHECK(flags == 0x10); CHECK(rect && rect->left == 0 && rect->top == 0 && rect->right == width && rect->bottom == height);
        ++locks; if (lock_fails) return -1; out->Pitch = pitch; out->pBits = bytes; return 0;
    }
    virtual long FABLE_STDCALL UnlockRect() { ++unlocks; return 0; }
    virtual long FABLE_STDCALL GetDC(HDC__**) { return -1; }
    virtual long FABLE_STDCALL ReleaseDC(HDC__*) { return -1; }
};

static FakeSurface* source_surface;
static unsigned char channel(unsigned x, unsigned y, unsigned c) {
    return (unsigned char)(37*x + 63*y + (c+1)*(x+c+19));
}
class MockDevice : public IDirect3DDevice9 {
public:
long __stdcall QueryInterface(const _GUID& riid, void** ppvObj) { assert(false); return 0; }
unsigned long __stdcall AddRef() { assert(false); return 0; }
unsigned long __stdcall Release() { assert(false); return 0; }
long __stdcall TestCooperativeLevel() { assert(false); return 0; }
unsigned int __stdcall GetAvailableTextureMem() { assert(false); return 0; }
long __stdcall EvictManagedResources() { assert(false); return 0; }
long __stdcall GetDirect3D(IDirect3D9** ppD3D9) { assert(false); return 0; }
long __stdcall GetDeviceCaps(_D3DCAPS9* pCaps) { assert(false); return 0; }
long __stdcall GetDisplayMode(unsigned int iSwapChain, _D3DDISPLAYMODE* pMode) { assert(false); return 0; }
long __stdcall GetCreationParameters(_D3DDEVICE_CREATION_PARAMETERS* pParameters) { assert(false); return 0; }
long __stdcall SetCursorProperties(unsigned int XHotSpot, unsigned int YHotSpot, IDirect3DSurface9* pCursorBitmap) { assert(false); return 0; }
void __stdcall SetCursorPosition(int X, int Y, unsigned long Flags) { assert(false); }
int __stdcall ShowCursor(int bShow) { assert(false); return 0; }
long __stdcall CreateAdditionalSwapChain(_D3DPRESENT_PARAMETERS_* pPresentationParameters, IDirect3DSwapChain9** pSwapChain) { assert(false); return 0; }
long __stdcall GetSwapChain(unsigned int iSwapChain, IDirect3DSwapChain9** pSwapChain) { assert(false); return 0; }
unsigned int __stdcall GetNumberOfSwapChains() { assert(false); return 0; }
long __stdcall Reset(_D3DPRESENT_PARAMETERS_* pPresentationParameters) { assert(false); return 0; }
long __stdcall Present(const tagRECT* pSourceRect, const tagRECT* pDestRect, HWND__* hDestWindowOverride, const _RGNDATA* pDirtyRegion) { assert(false); return 0; }
long __stdcall GetBackBuffer(unsigned int iSwapChain, unsigned int iBackBuffer, unsigned long Type, IDirect3DSurface9** ppBackBuffer) { assert(false); return 0; }
long __stdcall GetRasterStatus(unsigned int iSwapChain, _D3DRASTER_STATUS* pRasterStatus) { assert(false); return 0; }
long __stdcall SetDialogBoxMode(int bEnableDialogs) { assert(false); return 0; }
void __stdcall SetGammaRamp(unsigned int iSwapChain, unsigned long Flags, const _D3DGAMMARAMP* pRamp) { assert(false); }
void __stdcall GetGammaRamp(unsigned int iSwapChain, _D3DGAMMARAMP* pRamp) { assert(false); }
long __stdcall CreateTexture(unsigned int Width, unsigned int Height, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DTexture9** ppTexture, void** pSharedHandle) { assert(false); return 0; }
long __stdcall CreateVolumeTexture(unsigned int Width, unsigned int Height, unsigned int Depth, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DVolumeTexture9** ppVolumeTexture, void** pSharedHandle) { assert(false); return 0; }
long __stdcall CreateCubeTexture(unsigned int EdgeLength, unsigned int Levels, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DCubeTexture9** ppCubeTexture, void** pSharedHandle) { assert(false); return 0; }
long __stdcall CreateVertexBuffer(unsigned int Length, unsigned long Usage, unsigned long FVF, unsigned long Pool, IDirect3DVertexBuffer9** ppVertexBuffer, void** pSharedHandle) { assert(false); return 0; }
long __stdcall CreateIndexBuffer(unsigned int Length, unsigned long Usage, unsigned long Format, unsigned long Pool, IDirect3DIndexBuffer9** ppIndexBuffer, void** pSharedHandle) { assert(false); return 0; }
long __stdcall CreateRenderTarget(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Lockable, IDirect3DSurface9** ppSurface, void** pSharedHandle) { assert(false); return 0; }
long __stdcall CreateDepthStencilSurface(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Discard, IDirect3DSurface9** ppSurface, void** pSharedHandle) { assert(false); return 0; }
long __stdcall UpdateSurface(IDirect3DSurface9* pSourceSurface, const tagRECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, const tagPOINT* pDestPoint) { assert(false); return 0; }
long __stdcall UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture) { assert(false); return 0; }
long __stdcall GetRenderTargetData(IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface) { assert(false); return 0; }
long __stdcall GetFrontBufferData(unsigned int iSwapChain, IDirect3DSurface9* pDestSurface) { assert(false); return 0; }
long __stdcall StretchRect(IDirect3DSurface9* pSourceSurface, const tagRECT* pSourceRect, IDirect3DSurface9* pDestSurface, const tagRECT* pDestRect, unsigned long Filter) { assert(false); return 0; }
long __stdcall ColorFill(IDirect3DSurface9* pSurface, const tagRECT* pRect, unsigned long color) { assert(false); return 0; }
long __stdcall CreateOffscreenPlainSurface(unsigned int Width, unsigned int Height, unsigned long Format, unsigned long Pool, IDirect3DSurface9** ppSurface, void** pSharedHandle) {
    CHECK((int)Width == width && (int)Height == height);
    CHECK(Format == (unsigned long)(alpha ? D3DFMT_A8R8G8B8 : D3DFMT_X8R8G8B8));
    CHECK(Pool == 3 && !pSharedHandle);
    FakeSurface* surface = new FakeSurface;
    surface->heap = true;
    surface->width = Width;
    surface->height = Height;
    surface->format = (_D3DFORMAT)Format;
    surface->pitch = 4*Width+pitch_padding;
    surface->bytes = new unsigned char[surface->pitch*Height+4];
    memset(surface->bytes, 0xa7, surface->pitch*Height+4);
    *ppSurface = surface;
    ++initialises;
    return 0;
}
long __stdcall SetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9* pRenderTarget) { assert(false); return 0; }
long __stdcall GetRenderTarget(unsigned long RenderTargetIndex, IDirect3DSurface9** ppRenderTarget) { assert(false); return 0; }
long __stdcall SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil) { assert(false); return 0; }
long __stdcall GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface) { assert(false); return 0; }
long __stdcall BeginScene() { assert(false); return 0; }
long __stdcall EndScene() { assert(false); return 0; }
long __stdcall Clear(unsigned long Count, const _D3DRECT* pRects, unsigned long Flags, unsigned long Color, float Z, unsigned long Stencil) { assert(false); return 0; }
long __stdcall SetTransform(unsigned long State, const _D3DMATRIX* pMatrix) { assert(false); return 0; }
long __stdcall GetTransform(unsigned long State, _D3DMATRIX* pMatrix) { assert(false); return 0; }
long __stdcall MultiplyTransform(unsigned long, const _D3DMATRIX*) { assert(false); return 0; }
long __stdcall SetViewport(const _D3DVIEWPORT9* pViewport) { assert(false); return 0; }
long __stdcall GetViewport(_D3DVIEWPORT9* pViewport) { assert(false); return 0; }
long __stdcall SetMaterial(const _D3DMATERIAL9* pMaterial) { assert(false); return 0; }
long __stdcall GetMaterial(_D3DMATERIAL9* pMaterial) { assert(false); return 0; }
long __stdcall SetLight(unsigned long Index, const _D3DLIGHT9*) { assert(false); return 0; }
long __stdcall GetLight(unsigned long Index, _D3DLIGHT9*) { assert(false); return 0; }
long __stdcall LightEnable(unsigned long Index, int Enable) { assert(false); return 0; }
long __stdcall GetLightEnable(unsigned long Index, int* pEnable) { assert(false); return 0; }
long __stdcall SetClipPlane(unsigned long Index, const float* pPlane) { assert(false); return 0; }
long __stdcall GetClipPlane(unsigned long Index, float* pPlane) { assert(false); return 0; }
long __stdcall SetRenderState(unsigned long State, unsigned long Value) { assert(false); return 0; }
long __stdcall GetRenderState(unsigned long State, unsigned long* pValue) { assert(false); return 0; }
long __stdcall CreateStateBlock(unsigned long Type, IDirect3DStateBlock9** ppSB) { assert(false); return 0; }
long __stdcall BeginStateBlock() { assert(false); return 0; }
long __stdcall EndStateBlock(IDirect3DStateBlock9** ppSB) { assert(false); return 0; }
long __stdcall SetClipStatus(const _D3DCLIPSTATUS9* pClipStatus) { assert(false); return 0; }
long __stdcall GetClipStatus(_D3DCLIPSTATUS9* pClipStatus) { assert(false); return 0; }
long __stdcall GetTexture(unsigned long Stage, IDirect3DBaseTexture9** ppTexture) { assert(false); return 0; }
long __stdcall SetTexture(unsigned long Stage, IDirect3DBaseTexture9* pTexture) { assert(false); return 0; }
long __stdcall GetTextureStageState(unsigned long Stage, unsigned long Type, unsigned long* pValue) { assert(false); return 0; }
long __stdcall SetTextureStageState(unsigned long Stage, unsigned long Type, unsigned long Value) { assert(false); return 0; }
long __stdcall GetSamplerState(unsigned long Sampler, unsigned long Type, unsigned long* pValue) { assert(false); return 0; }
long __stdcall SetSamplerState(unsigned long Sampler, unsigned long Type, unsigned long Value) { assert(false); return 0; }
long __stdcall ValidateDevice(unsigned long* pNumPasses) { assert(false); return 0; }
long __stdcall SetPaletteEntries(unsigned int PaletteNumber, const tagPALETTEENTRY* pEntries) { assert(false); return 0; }
long __stdcall GetPaletteEntries(unsigned int PaletteNumber, tagPALETTEENTRY* pEntries) { assert(false); return 0; }
long __stdcall SetCurrentTexturePalette(unsigned int PaletteNumber) { assert(false); return 0; }
long __stdcall GetCurrentTexturePalette(unsigned int* PaletteNumber) { assert(false); return 0; }
long __stdcall SetScissorRect(const tagRECT* pRect) { assert(false); return 0; }
long __stdcall GetScissorRect(tagRECT* pRect) { assert(false); return 0; }
long __stdcall SetSoftwareVertexProcessing(int bSoftware) { assert(false); return 0; }
int __stdcall GetSoftwareVertexProcessing() { assert(false); return 0; }
long __stdcall SetNPatchMode(float nSegments) { assert(false); return 0; }
float __stdcall GetNPatchMode() { assert(false); return 0; }
long __stdcall DrawPrimitive(unsigned long PrimitiveType, unsigned int StartVertex, unsigned int PrimitiveCount) { assert(false); return 0; }
long __stdcall DrawIndexedPrimitive(unsigned long PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) { assert(false); return 0; }
long __stdcall DrawPrimitiveUP(unsigned long PrimitiveType, unsigned int PrimitiveCount, const void* pVertexStreamZeroData, unsigned int VertexStreamZeroStride) { assert(false); return 0; }
long __stdcall DrawIndexedPrimitiveUP(unsigned long PrimitiveType, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int PrimitiveCount, const void* pIndexData, unsigned long IndexDataFormat, const void* pVertexStreamZeroData, unsigned int VertexStreamZeroStride) { assert(false); return 0; }
long __stdcall ProcessVertices(unsigned int SrcStartIndex, unsigned int DestIndex, unsigned int VertexCount, IDirect3DVertexBuffer9* pDestBuffer, IDirect3DVertexDeclaration9* pVertexDecl, unsigned long Flags) { assert(false); return 0; }
long __stdcall CreateVertexDeclaration(const _D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl) { assert(false); return 0; }
long __stdcall SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl) { assert(false); return 0; }
long __stdcall GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl) { assert(false); return 0; }
long __stdcall SetFVF(unsigned long FVF) { assert(false); return 0; }
long __stdcall GetFVF(unsigned long* pFVF) { assert(false); return 0; }
long __stdcall CreateVertexShader(const unsigned long* pFunction, IDirect3DVertexShader9** ppShader) { assert(false); return 0; }
long __stdcall SetVertexShader(IDirect3DVertexShader9* pShader) { assert(false); return 0; }
long __stdcall GetVertexShader(IDirect3DVertexShader9** ppShader) { assert(false); return 0; }
long __stdcall SetVertexShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) { assert(false); return 0; }
long __stdcall GetVertexShaderConstantF(unsigned int StartRegister, float* pConstantData, unsigned int Vector4fCount) { assert(false); return 0; }
long __stdcall SetVertexShaderConstantI(unsigned int StartRegister, const int* pConstantData, unsigned int Vector4iCount) { assert(false); return 0; }
long __stdcall GetVertexShaderConstantI(unsigned int StartRegister, int* pConstantData, unsigned int Vector4iCount) { assert(false); return 0; }
long __stdcall SetVertexShaderConstantB(unsigned int StartRegister, const int* pConstantData, unsigned int BoolCount) { assert(false); return 0; }
long __stdcall GetVertexShaderConstantB(unsigned int StartRegister, int* pConstantData, unsigned int BoolCount) { assert(false); return 0; }
long __stdcall SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) { assert(false); return 0; }
long __stdcall GetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9** ppStreamData, unsigned int* pOffsetInBytes, unsigned int* pStride) { assert(false); return 0; }
long __stdcall SetStreamSourceFreq(unsigned int StreamNumber, unsigned int Setting) { assert(false); return 0; }
long __stdcall GetStreamSourceFreq(unsigned int StreamNumber, unsigned int* pSetting) { assert(false); return 0; }
long __stdcall SetIndices(IDirect3DIndexBuffer9* pIndexData) { assert(false); return 0; }
long __stdcall GetIndices(IDirect3DIndexBuffer9** ppIndexData) { assert(false); return 0; }
long __stdcall CreatePixelShader(const unsigned long* pFunction, IDirect3DPixelShader9** ppShader) { assert(false); return 0; }
long __stdcall SetPixelShader(IDirect3DPixelShader9* pShader) { assert(false); return 0; }
long __stdcall GetPixelShader(IDirect3DPixelShader9** ppShader) { assert(false); return 0; }
long __stdcall SetPixelShaderConstantF(unsigned int StartRegister, const float* pConstantData, unsigned int Vector4fCount) { assert(false); return 0; }
long __stdcall GetPixelShaderConstantF(unsigned int StartRegister, float* pConstantData, unsigned int Vector4fCount) { assert(false); return 0; }
long __stdcall SetPixelShaderConstantI(unsigned int StartRegister, const int* pConstantData, unsigned int Vector4iCount) { assert(false); return 0; }
long __stdcall GetPixelShaderConstantI(unsigned int StartRegister, int* pConstantData, unsigned int Vector4iCount) { assert(false); return 0; }
long __stdcall SetPixelShaderConstantB(unsigned int StartRegister, const int* pConstantData, unsigned int BoolCount) { assert(false); return 0; }
long __stdcall GetPixelShaderConstantB(unsigned int StartRegister, int* pConstantData, unsigned int BoolCount) { assert(false); return 0; }
long __stdcall DrawRectPatch(unsigned int Handle, const float* pNumSegs, const _D3DRECTPATCH_INFO* pRectPatchInfo) { assert(false); return 0; }
long __stdcall DrawTriPatch(unsigned int Handle, const float* pNumSegs, const _D3DTRIPATCH_INFO* pTriPatchInfo) { assert(false); return 0; }
long __stdcall DeletePatch(unsigned int Handle) { assert(false); return 0; }
long __stdcall CreateQuery(unsigned long Type, IDirect3DQuery9** ppQuery) { assert(false); return 0; }
};
static MockDevice device;
template<class T> struct Record {
    union { double aligned; unsigned char bytes[sizeof(T)]; } data;
    T* get() { return reinterpret_cast<T*>(data.bytes); }
};
static Record<CSystemManager> system_manager;
static Record<CDisplayManager> display_manager;
CSystemManager* __fastcall GFGetSystemManager() { return system_manager.get(); }
extern const CD3DFormatInfo GD3DFormats[] = {
    { D3DFMT_X8R8G8B8, PF_TYPE_RGBA, 32, 0, 8, 8, 8, 0, true },
    { D3DFMT_A8R8G8B8, PF_TYPE_RGBA, 32, 8, 8, 8, 8, 0, true }
};
void CPixelFormat::Initialise(long r, long g, long b, long a, bool exact) {
    CHECK(r==8 && g==8 && b==8 && a==(alpha ? 8 : 0) && exact);
    FormatIndex = a ? 1 : 0;
}
unsigned long CPixelFormat::GetByteColourDepth() const { return GD3DFormats[FormatIndex].BitDepth/8; }
void CSurface::CopyFromSurface(const C2DBoxI* dest, const CSurface& source, const C2DBoxI* src, unsigned long filter) {
    CHECK(!dest && !src && filter==0xffffffffUL && source.PD3DSurface==source_surface);
    FakeSurface* surface = static_cast<FakeSurface*>(PD3DSurface);
    CHECK(surface != source_surface && surface->width==width && surface->height==height);
    for (int y=0; y<height; ++y)
        for (int x=0; x<width; ++x)
            for (int c=0; c<4; ++c)
                surface->bytes[surface->pitch*y+4*x+c]=channel(x,y,c);
    ++copies;
}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CWideString::CWideString() : PStringData(0) {}
CWideString::~CWideString() {}
CDiskFileWin32::CDiskFileWin32(const CWideString& name, FileAccessType access, unsigned long flags) {
    CHECK(&name==expected_filename && access==FILE_ACCESS_CREATE && flags==2);
    file_offset=0; Opened=true;
}
void CDiskFileWin32::SetLength(long n) { CHECK(n>=18 && n<=(long)sizeof encoded); file_size=n; }
void CDiskFileWin32::Write(const void* data, long n, CASuspendableProcess* process) {
    CHECK(!process && n>=0 && file_offset+n<=file_size && (writes==0 ? n==18 : n==file_size-18));
    if (n && file_offset+n<=(long)sizeof encoded) memcpy(encoded+file_offset, data, n);
    file_offset+=n; ++writes;
}
void CDiskFileWin32::Close() { CHECK(Opened); ++closes; Opened=false; }
void CDiskFileWin32::Open(const CWideString&,FileAccessType,unsigned long) { abort(); }
void CDiskFileWin32::Read(void*,long,CASuspendableProcess*) { abort(); }
void CDiskFileWin32::SetPosition(long) { abort(); }
void CDiskFileWin32::MovePosition(long) { abort(); }
long CDiskFileWin32::GetPosition() const { return file_offset; }
bool CDiskFileWin32::IsOpen() const { return Opened; }
CWideString CDiskFileWin32::GetPathname() const { abort(); }
CAFile* CDiskFileWin32::Clone() const { abort(); }
bool CAFile::IsIOFinished() const { abort(); }
long CAFile::GetAlignment() const { abort(); }
CFileInformation CAFile::GetFileInformation() { abort(); }
CFileInformation CDiskFileWin32::GetFileInformation() { abort(); }

int main() {
    display_manager.get()->D3DDevice=&device;
    system_manager.get()->PDisplayManager.Data=display_manager.get();
    const int sizes[][2]={{1,1},{7,3},{2,257},{259,4}};
    unsigned cases=0;
    for (int k=0; k<4; ++k) for (int crop=0; crop<2; ++crop)
    for (int mode=0; mode<2; ++mode) for (int stride=0; stride<3; ++stride)
    for (int failed=0; failed<2; ++failed) {
        width=sizes[k][0]; height=sizes[k][1]; pitch_padding=stride*3;
        source_width=width+crop*3; source_height=height+crop*5;
        alpha=mode!=0; lock_fails=failed!=0;
        initialises=copies=locks=unlocks=destroyed=closes=writes=0;
        file_size=-1; memset(encoded, 0xbd, sizeof encoded);
        FakeSurface source; source.width=source_width; source.height=source_height;
        source_surface=&source;
        CSurface texture; texture.PD3DSurface=&source; source.AddRef();
        CWideString filename;
        expected_filename=&filename;
        C2DExtentsI clip(width,height);
        CHECK(texture.SaveAsTGA(filename,crop ? &clip : 0,alpha));
        CHECK(initialises==1 && copies==1 && locks==1 && unlocks==1 && destroyed==1 && closes==1 && writes==2);
        CHECK(source.descs==2 && source.refs==2);
        int w=failed ? 0 : width, h=failed ? 0 : height, channels=alpha ? 4 : 3;
        CHECK(file_size==18+w*h*channels && file_offset==file_size);
        for (int i=0;i<12;++i) CHECK(encoded[i]==(i==2 ? 2:0));
        CHECK((encoded[12]+256*encoded[13])==w && (encoded[14]+256*encoded[15])==h);
        CHECK(encoded[16]==channels*8 && encoded[17]==0x20);
        for (int y=0;y<h;++y) for (int x=0;x<w;++x) for(int c=0;c<channels;++c)
            CHECK(encoded[18+(y*w+x)*channels+c]==channel(x,y,c));
        ++cases;
    }
    if (failures) return 1;
    printf("009f4590_TEST PASS (%u cases)\n",cases);
    return 0;
}