#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
// Preserve private and protected mangling. Only the fixture may access test fields.
struct SpriteTest;
#define private private: friend struct SpriteTest; private
#define protected protected: friend struct SpriteTest; protected
#define FABLE_RETAIL_ORIGINAL_PRIMITIVE_TO_D3D_PASS26
#define FABLE_RETAIL_C3DVECTOR_INITIALISE_SUB
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_CINDEXBUFFER_PRIMITIVE_TYPE_PASS26
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_ZSPRITE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGEROCCLUSIONBASE_PREPAREOCCLUSIONTEST
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD_DIRECT

#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_ZSPRITE_ACCESSORS
#define FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_ZSPRITE_PASS26
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_OCCLUSIONTEST
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR_RENDERBILLBOARD
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_GETSTIPLEFADETEXTURE
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_CENTER_MIN_FIRST
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPRETRANSPOSEDBONEMATRIX_SET
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_PARTICLE_POINT
#define FABLE_RETAIL_CMATRIX3X4_SPRITE_Y_PASS33
#define FABLE_RETAIL_CMATRIX3X4_ZSPRITE_SOURCE_GEOMETRY_PASS26
#define FABLE_RETAIL_CMATRIX3X4_DATA_UNION
#define FABLE_RETAIL_CMATRIX3X4_PRETRANSLATE
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY_XYZ
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SOURCE_DEST_SUMS
#define FABLE_RETAIL_CMATRIX3X4_POSTSCALE_XYZ
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_DIV_SPRITE_GROUP_Y_PASS33
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_GROUPED_SUM
#define FABLE_RETAIL_C3DVECTOR_DIV_ZSPRITE_OWNER_GROUP_PASS26
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION_SQUARE_PAREN_PASS26
#define FABLE_RETAIL_GFFASTONEOVERSQRT_HOST_BITS_PASS23
#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_CENGINECAMERA_PEEKWINDOW
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_GETBLOCKONLOAD
#define FABLE_RETAIL_CPRETRANSPOSEDBONEMATRIX_ZSPRITE_CONSTRUCTOR
#include "fable_compiler.h"
#ifdef FABLE_TEST_WITH_MESH_OWNER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WAITUNTILFINISHED
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_MESH_LOD_ACCESS_PASS33
#endif
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CScopedShadersEnable.h"
#include "engine/CScopedVertexShaderConstantLayout.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineLocalDetailGenerator.h"
#include "engine/CEngineOcclusionManager.h"
#include "engine/CEngineBillboardGenerator.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CPreTransposedBoneMatrix.h"
#include "engine/CMatrix3x4.h"
#include "engine/C3DVector.h"
#include "engine/CTexture.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/GFCos.h"

#ifdef FABLE_TEST_WITH_MESH_OWNER
#include "engine/C3DMeshLODInfo.h"
#endif
#undef private
#undef protected
namespace NEngineInternal { CRenderManager* GPRenderManager; }
namespace NEngineInternal { CShaderRenderManager* GPShaderRenderManager; }
namespace NEngineInternal { CEngineLightingManager* GPLightingManager; }
namespace NEngineInternal { CEngineResourceManager* GPResourceManager; }
namespace NEngineInternal { CEnginePrimitiveRenderer* GPPrimitiveRenderer; }
namespace NEngineInternal { CEngineCamera* GPCamera; }
namespace NEngineInternal { CEngineLocalDetailGenerator* GPLocalDetailGenerator; }   // 0x01436E88 (kit P2_NEI_1)
namespace NEngineInternal { CEngineOcclusionManager* GPOcclusionManager; }
namespace NEngineInternal { CEngineBillboardGenerator* GPBillboardGenerator; }
inline CBaseClassNonCopyable::CBaseClassNonCopyable() {}
inline CCharString::~CCharString() {}
inline CBaseClass::CBaseClass() {}
inline CBaseClass::~CBaseClass() {}
inline CVertexShaderConstantLayout::CVertexShaderConstantLayout() {}
inline CVertexShaderConstantLayout::~CVertexShaderConstantLayout() {}
inline CPixelShader::CPixelShader() {}
inline unsigned long CPixelShader::CountReferences() { abort(); }
inline CCharString CPixelShader::GetDebugName() const { abort(); }
inline CCharString CShaderBase::GetDebugName() const { abort(); }
inline void CSimpleMemoryPool::ClearMemoryBlocks() {}
inline void CIVCountedPointeeBase::Delete() const { abort(); }
inline CCharString CVertexShaderConstantLayout::PeekName() const { abort(); }
inline CShaderConstantRange::CShaderConstantRange() {}
inline CShaderConstantRange::~CShaderConstantRange() {}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
inline CSimpleMemoryPool::CSimpleMemoryPool(unsigned long, unsigned long) {}
inline CShaderRenderManager::CShaderRenderManager() : LightPool(0,0x1000) {}
inline CShaderRenderManager::~CShaderRenderManager() {}
template<> inline CCountedPointer<CShaderResource>::~CCountedPointer() {}
CShaderRenderManager CShaderRenderManager::SingletonInstance;
CRenderStateManager* CRenderStateCaptureBlock::StateManager;
unsigned long CRenderStateManager::D3DAlphaFuncModeTable[8]={1,2,3,4,5,6,7,8};
unsigned long CRenderStateManager::D3DTextureUVModeTable[4]={1,2,3,4};
unsigned long CRenderStateManager::D3DTextureFilterModeTable[3]={1,2,3};
unsigned long GFastOneOverSqrtTable[128];
static int id;
#define CHECK(c) do { if (!(c)) { printf("FAIL %d at %d\n",id,__LINE__); exit(1); } } while(0)
static struct Trace {
    int stream, indices, draw, realise, restore, load, fetch, billboard, lights, begin, end, release;
    int apply, layouts, prepare;
    unsigned long constants, flags;
    float values[13][4];
} seen;
static bool loaded, available;
static unsigned long expectedCount, query;
static CEngineInternalPrimitiveRepeatedZSprite* sprite;
static CEnginePrimitiveManagerRepeatedZSprites* manager;
static double meshStorage;
static const C3DMesh2* mesh = reinterpret_cast<const C3DMesh2*>(&meshStorage);
struct Device : IDirect3DDevice9 {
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
    virtual long __stdcall DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, int BaseVertexIndex, unsigned int MinVertexIndex, unsigned int NumVertices, unsigned int startIndex, unsigned int primCount) { CHECK(!BaseVertexIndex && !MinVertexIndex && !startIndex && PrimitiveType==D3DPT_TRIANGLELIST); CHECK(NumVertices==4*expectedCount && primCount==2*expectedCount); CHECK(seen.indices==1 && seen.stream==1 && seen.realise==1); ++seen.draw; return 0; }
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
    virtual long __stdcall SetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int OffsetInBytes, unsigned int Stride) { CHECK(!StreamNumber && !OffsetInBytes && Stride == 24); ++seen.stream; return 0; }
    virtual long __stdcall GetStreamSource(unsigned int StreamNumber, IDirect3DVertexBuffer9** ppStreamData, unsigned int* pOffsetInBytes, unsigned int* pStride) { abort(); }
    virtual long __stdcall SetStreamSourceFreq(unsigned int StreamNumber, unsigned int Setting) { abort(); }
    virtual long __stdcall GetStreamSourceFreq(unsigned int StreamNumber, unsigned int* pSetting) { abort(); }
    virtual long __stdcall SetIndices(IDirect3DIndexBuffer9* pIndexData) { ++seen.indices; return 0; }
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
inline bool C3DMeshInfo::IsLoaded() const { CHECK(this==sprite->Mesh); return loaded; }
inline void C3DMeshInfo::BeginLoading(unsigned long p,bool wait,bool texture) const {
#ifdef FABLE_TEST_WITH_MESH_OWNER
    if (wait) {
        CHECK(!p && !texture && this==sprite->Mesh && !available);
        ++seen.fetch;
        return;
    }
#endif
    CHECK(this==sprite->Mesh && !p && !wait && !texture); ++seen.load;
}
#ifdef FABLE_TEST_WITH_MESH_OWNER
inline CCharString::CCharString(const char* s,long n) : PStringData(0) { CHECK(n==-1 && !strcmp(s,"Asset Wait: Mesh 1")); }
inline void FABLE_FASTCALL DisplayProgress(const CCharString&,bool,float,bool) { seen.flags=17; }
inline void CResource::ListInsert(CResource*,CResource*) { abort(); }
inline void CResource::ListRemove() { abort(); }
inline void CResource::SetAsUnloadable() { abort(); }
inline void CResource::RemoveFromResourceList() { abort(); }
inline bool C3DMeshLODInfo::BuildMesh(bool,bool) { abort(); return false; }
inline bool CBankFileAsyncData::WaitUntilFinished() { return false; }
#else
inline bool C3DMeshInfo::GetMesh(CCountedPointer<const C3DMesh2>& out,unsigned long lod,unsigned long flags) const {
    CHECK(this==sprite->Mesh && lod==0 && !out.Data && !out.Info);
    seen.flags=flags; ++seen.fetch;
    if(available) out.Data=mesh;
    return available;
}
#endif
template<> inline CCountedPointer<const C3DMesh2>::~CCountedPointer() { ++seen.release; }
inline void CEngineLightingManager::UpdateGlobalLightingStates() { ++seen.lights; }
inline void CEngineBillboardGenerator::RenderBillboard(const C3DMesh2* m,CEngineBillboard* b,float d,float scale,long alpha) {
    CHECK(m==mesh && b==&manager->BillboardTexture && d==sprite->MinDistance && scale==sprite->MaxScale && alpha==sprite->AlphaRef);
    ++seen.billboard;
}
inline void CRenderStateManager::RealiseRenderState() {
    CHECK(DeviceState.AlphaRef.DesiredState==sprite->AlphaRef);
    CHECK(DeviceState.AlphaTestEnable.DesiredState==(unsigned long)manager->EnableZSpriteAlpha);
    CHECK(DeviceState.FogEnable.DesiredState && DeviceState.SpecularEnable.DesiredState);
    ++seen.realise;
}
inline void CRenderStateManager::RestoreCaptureBlock() {
    CHECK(StateStackSize && StateStack[0].State==&BookmarkDummyState && CurrentBookmarkMask==2);
    ++seen.restore;
}
inline void CEnginePrimitiveManagerOcclusionBase::PrepareOcclusionTest(CEngineInternalPrimitiveOcclusionBase& p, ERenderPassType pass,unsigned long& out) {
    CHECK(&p==sprite && pass==RENDER_PASS_COMBINED); ++seen.prepare; out=query;
}
inline void CEngineOcclusionManager::StartOcclusionTest() { CHECK(!seen.draw); ++seen.begin; }
inline void CEngineOcclusionManager::EndOcclusionTest(unsigned long q) { CHECK(q==query && seen.draw==1); ++seen.end; }
inline void CShaderRenderManager::UpdateWorldSpaceTextureTransform() { }
inline void CShaderRenderManager::UpdateWorldSpaceLighting() { }
inline void CShaderRenderManager::UpdateWorldSpaceFogTransform() { }
inline void CShaderRenderManager::UpdatePixelShaderConstants() { }
inline void CShaderRenderManager::UpdatePixelShader() { }
inline void CShaderRenderManager::UpdateObjectSpaceTextureTransform() { }
inline void CShaderRenderManager::UpdateObjectSpaceLighting(unsigned long) { }
inline void CShaderRenderManager::UpdateObjectSpaceFogTransform() { }
inline void CShaderRenderManager::UpdateLocalisedSphereMapping() { }
inline void CShaderRenderManager::UpdateLightGlobals() { }
inline void CShaderRenderManager::UpdateFogColour() { }
inline void CShaderRenderManager::UpdateCombinedProjectionTransform() { }
inline void CShaderRenderManager::UpdateCameraPos() { }
inline void CShaderRenderManager::UpdateBoneTransform() { }
inline void CShaderRenderManager::UpdateAmbient() { }
inline void CShaderRenderManager::ResetWorldTransform() { }
inline void CShaderRenderManager::SetVSConstants(long, const void*, unsigned long) { }
inline void CShaderRenderManager::EnableVertexShaders() { VertexShadersEnabled=true; }
inline void CShaderRenderManager::DisableVertexShaders() { VertexShadersEnabled=false; }
inline void CShaderRenderManager::EnablePixelShaders() { PixelShadersEnabled=true; }
inline void CShaderRenderManager::DisablePixelShaders() { PixelShadersEnabled=false; }
inline void CShaderRenderManager::SetVertexShaderConstantLayout(long layout) {
    CHECK(layout==(seen.layouts ? 5 : 2)); CurrentVSConstantLayoutIndex=layout; ++seen.layouts;
}
inline void CShaderRenderManager::ApplyVertexShader(const CVertexShader& s,bool flag) {
    CHECK(&s==&manager->VertexShader && !flag && VertexShadersEnabled); ++seen.apply;
}
inline void CShaderRenderManager::ApplyPixelShader(const CPixelShader& s) {
    CHECK(&s==&manager->PixelShader && PixelShadersEnabled); ++seen.apply;
}
inline void CShaderRenderManager::SetUserVertexShaderConstant(unsigned long r,float x,float y,float z,float w) {
    CHECK(r<=12 && !(seen.constants&(1UL<<r))); seen.constants|=1UL<<r;
    float *p=seen.values[r]; p[0]=x;p[1]=y;p[2]=z;p[3]=w;
}
inline void CShaderRenderManager::SetUserVertexShaderConstant(unsigned long r,const C3DVector& v,float w) {
    SetUserVertexShaderConstant(r,v.X,v.Y,v.Z,w);
}
inline void CShaderRenderManager::SetUserVertexShaderConstants(unsigned long r,long n,float* data) {
    CHECK((r==8 && n==3) || (r==16 && (unsigned long)n==expectedCount && data==(float*)sprite->ObjectsEntries));
    seen.constants|=1UL<<r;
}
inline void CPreTransposedBoneMatrix::Set(const CMatrix3x4& m) { memcpy(Data,m.Data,sizeof(Data)); }
template<class T> static T* blank() {
    static double storage[(sizeof(T)+7)/8]; memset(storage,0,sizeof(storage)); return reinterpret_cast<T*>(storage);
}
template<class T> static void require(T p) { CHECK(p!=0); }
using namespace NEngineInternal;
struct SpriteTest {
    static void checkFixtures() {
        require(&C3DMeshInfo::IsLoaded);
        require(&C3DMeshInfo::BeginLoading);
        require(&C3DMeshInfo::GetMesh);
#ifdef FABLE_TEST_WITH_MESH_OWNER
        require(&CResource::ListInsert);
        require(&CResource::ListRemove);
        require(&CResource::SetAsUnloadable);
        require(&CResource::RemoveFromResourceList);
        require(&CBankFileAsyncData::WaitUntilFinished);
        require(&C3DMeshLODInfo::BuildMesh);
        require(&DisplayProgress);
        CCharString warm("Asset Wait: Mesh 1");
#endif
        require(&CEngineLightingManager::UpdateGlobalLightingStates);
        require(&CEngineBillboardGenerator::RenderBillboard);
        require(&CRenderStateManager::RealiseRenderState);
        require(&CRenderStateManager::RestoreCaptureBlock);
        require(&CEnginePrimitiveManagerOcclusionBase::PrepareOcclusionTest);
        require(&CEngineOcclusionManager::StartOcclusionTest);
        require(&CEngineOcclusionManager::EndOcclusionTest);
        require(&CShaderRenderManager::UpdateWorldSpaceTextureTransform);
        require(&CShaderRenderManager::UpdateWorldSpaceLighting);
        require(&CShaderRenderManager::UpdateWorldSpaceFogTransform);
        require(&CShaderRenderManager::UpdatePixelShaderConstants);
        require(&CShaderRenderManager::UpdatePixelShader);
        require(&CShaderRenderManager::UpdateObjectSpaceTextureTransform);
        require(&CShaderRenderManager::UpdateObjectSpaceLighting);
        require(&CShaderRenderManager::UpdateObjectSpaceFogTransform);
        require(&CShaderRenderManager::UpdateLocalisedSphereMapping);
        require(&CShaderRenderManager::UpdateLightGlobals);
        require(&CShaderRenderManager::UpdateFogColour);
        require(&CShaderRenderManager::UpdateCombinedProjectionTransform);
        require(&CShaderRenderManager::UpdateCameraPos);
        require(&CShaderRenderManager::UpdateBoneTransform);
        require(&CShaderRenderManager::UpdateAmbient);
        require(&CShaderRenderManager::ResetWorldTransform);
        require(&CShaderRenderManager::SetVSConstants);
        require(&CShaderRenderManager::EnableVertexShaders);
        require(&CShaderRenderManager::DisableVertexShaders);
        require(&CShaderRenderManager::EnablePixelShaders);
        require(&CShaderRenderManager::DisablePixelShaders);
        require(&CShaderRenderManager::SetVertexShaderConstantLayout);
        require(&CShaderRenderManager::ApplyVertexShader);
        require(&CShaderRenderManager::ApplyPixelShader);
        require(&CShaderRenderManager::SetUserVertexShaderConstants);
        require(&CPreTransposedBoneMatrix::Set);
        typedef void (CShaderRenderManager::*Scalar)(unsigned long,float,float,float,float);
        typedef void (CShaderRenderManager::*Vector)(unsigned long,const C3DVector&,float);
        require(Scalar(&CShaderRenderManager::SetUserVertexShaderConstant));
        require(Vector(&CShaderRenderManager::SetUserVertexShaderConstant));
        CCountedPointer<const C3DMesh2> empty;
    }
    static void run() {
        static Device device;
        memset(&seen,0,sizeof(seen));
        manager=blank<CEnginePrimitiveManagerRepeatedZSprites>();
        sprite=blank<CEngineInternalPrimitiveRepeatedZSprite>();
        sprite->Mesh=blank<C3DMeshInfo>();
        loaded=(id&1)!=0; available=(id&2)!=0;
        bool cached=(id&4)!=0, block=(id&8)!=0, generate=(id&16)!=0, best=(id&32)!=0;
        query=id&64 ? (unsigned long)id : ~0UL;
#ifdef FABLE_TEST_WITH_MESH_OWNER
        best=true;
#endif
        if(best) {
            C3DMeshInfo::CMeshData* data=blank<C3DMeshInfo::CMeshData>();
            sprite->Mesh->MeshData.Object=data;
            sprite->Mesh->LODDataSizes[0]=4;
#ifdef FABLE_TEST_WITH_MESH_OWNER
            C3DMeshLODInfo* entry=blank<C3DMeshLODInfo>();
            entry->FileData.Data=blank<CBankFileAsyncData>();
            if (available) {
                entry->Mesh.Data=const_cast<C3DMesh2*>(mesh);
                entry->Mesh.Info=blank<CCPPointerInfo>();
                entry->Mesh.Info->RefCount=1;
            }
            data->LODMeshes[0].Object=entry;
#else
            data->LODMeshes[0].Object=data;
#endif
        }
        manager->CurrentRenderedMesh=cached ? sprite->Mesh : 0;
        manager->EnableZSpriteAlpha=(id&128)!=0;
        manager->VertexBuffer.Stride=24;
        manager->IndexBuffer.PrimitiveType=PT_TRIANGLE_LIST;
        manager->VerticalControlPointWeightingFactor=1;
        manager->ControlPointWeightingPower=1;
        manager->NonStippleAlphaFactor=0.75f;
        sprite->Mesh->BoundingSphere.Radius=4;
        sprite->Mesh->BoundingBox.SetMinMax(C3DVector(-1,-1,0),C3DVector(1,1,3));
        sprite->MinDistance=20; sprite->MaxScale=2;
        sprite->FadeInStart=8; sprite->FadeInEnd=16;
        sprite->FadeDistance.FadeBeginDistance=100; sprite->FadeDistance.MaxDrawDistance=120;
        sprite->AlphaRef=(unsigned char)(id*37);
        expectedCount=sprite->ObjectCount=1+(id%24);
        GPPrimitiveRenderer=blank<CEnginePrimitiveRenderer>();
        GPPrimitiveRenderer->BlockOnLoad=block;
        GPPrimitiveRenderer->MaximumZSpriteAsMeshDistance=25;
        GPPrimitiveRenderer->ZSpriteDrawDistanceFactor=2;
        GPResourceManager=blank<CEngineResourceManager>();
        GPOcclusionManager=blank<CEngineOcclusionManager>();
        GPLightingManager=blank<CEngineLightingManager>();
        NEngineInternal::GPBillboardGenerator=blank<CEngineBillboardGenerator>();
        NEngineInternal::GPLocalDetailGenerator=blank<CEngineLocalDetailGenerator>();
        NEngineInternal::GPLocalDetailGenerator->ZSpriteGenerationEnabled=generate;
        GPCamera=blank<CEngineCamera>();
        GPCamera->CameraDesc.Window=C2DBoxF(0,0,640,480);
        CMatrix3x4& m=GPCamera->NoScaleViewTransform;
        m.E11=m.E22=m.E33=1;
        GPCamera->InverseNoScaleViewTransform=m;
        GPRenderManager=blank<CRenderManager>();
        CRenderStateCaptureBlock::StateManager=GPRenderManager;
        GPRenderManager->CurrentBookmarkMask=1;
        CShaderRenderManager& sm=CShaderRenderManager::Get();
        GPShaderRenderManager=&sm;
        sm.RenderManager=GPRenderManager; sm.D3DDevice=&device; sm.CurrentVSConstantLayoutIndex=5;
        sm.WorldMatrixIsIdentity=true;
        manager->RenderFromSortList(*sprite);
        int fetch=loaded && !cached, draw=loaded && (cached || available);
        int bill=draw && !cached && generate;
#ifdef FABLE_TEST_WITH_MESH_OWNER
        CHECK(seen.load==!loaded && seen.fetch==(fetch && !available) && seen.release==fetch);
        CHECK(seen.flags==(fetch && block && !available ? 17UL : 0UL));
        if (available) CHECK(sprite->Mesh->MeshData->LODMeshes[0]->Mesh.Info->RefCount==1+unsigned(fetch));
#else
        CHECK(seen.load==(!loaded || !best) && seen.fetch==fetch && seen.release==fetch);
        CHECK(seen.flags==(fetch && block ? 17UL : 0UL));
#endif
        CHECK(seen.lights==draw+bill && seen.billboard==bill);
        CHECK((manager->CurrentRenderedMesh==sprite->Mesh)==(cached || draw));
        CHECK(seen.apply==draw*2 && seen.draw==draw && seen.restore==draw && seen.layouts==draw*2);
        CHECK(!sm.PixelShadersEnabled && !sm.VertexShadersEnabled && sm.CurrentVSConstantLayoutIndex==5);
        CHECK(seen.prepare==draw && seen.begin==(draw && query!=~0UL) && seen.end==seen.begin);
        if(draw) {
            CHECK(seen.constants==0x119ff);
            CHECK(seen.values[2][2]==1.0f/256.0f && seen.values[2][3]==0.375f);
            CHECK(seen.values[11][0]==10 && seen.values[11][1]==-7.5f);
            CHECK(seen.values[12][0]==0.125f && seen.values[12][1]==-1);
        }
    }
};
int main() {
    SpriteTest::checkFixtures();
    for(id=0;id!=4096;++id) SpriteTest::run();
    puts("4096 sprite paths\n00baa870_TEST PASS"); return 0;
}
