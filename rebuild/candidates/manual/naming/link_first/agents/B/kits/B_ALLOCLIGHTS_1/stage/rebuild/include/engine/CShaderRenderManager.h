#ifndef FABLE_ENGINE_CSHADERRENDERMANAGER_H
#define FABLE_ENGINE_CSHADERRENDERMANAGER_H
#include "fable_compiler.h"
// CShaderRenderManager: one retail model (new 2026-11-03; merged from chunk 723b/723c (the water / sprite render passes) and
// Codex pass 13 (rows 0x00989CB0 UpdateObjectSpaceLighting, 0x0098ACF0 Initialise, 0x009DA9F0 CRenderManager2D::Render2DDrawList);
// Codex's per-feature FABLE_RETAIL_SHADER_LIGHTING / FABLE_RETAIL_RENDER2D_TYPES variants are folded in, the class has no macro).
// Ego_r.pdb class (V-keyed); RTTI CShaderRenderManager : CBaseClassNonCopyable : CBaseClass, polymorphic (vtable 0x0129A080,
// ??1CShaderRenderManager@@UAE@XZ, ??_E); constructor ??0CShaderRenderManager@@QAE@XZ 0x0098AB00. The singleton is the private
// static ?SingletonInstance@CShaderRenderManager@@0V1@A at 0x013BC470 (Codex's PDB DATA citation; ?Get@CShaderRenderManager@@SIAAV1@XZ
// returns it, inline in retail); the engine also keeps a pointer at 0x01436E14 (bound ?GPShaderRenderManager@NEngineInternal@@...).
// Layout: retail = Ego_r.pdb names in Ego_r order with the 12-byte STLport CArray / map in place of Ego_r's 16-byte Dinkumware
// ones (VertexShaderConstantLayouts, NullConstantLayout.ReservedPresets, LightGlobals, LightAttenuations: -0x10 by
// WorldMatrixIsIdentity; ResourceManagers and PSConstNames (CArray + map): -0x1C by PSConstTable); the 16-aligned CMatrix4x4
// block absorbs 4 of the first 0x10. Retail-proven offsets: D3DDevice +0x1D4 and CurrentPixelShader.Data +0x1E4 (UpdatePixelShader
// 0x00988A20), WorldMatrixIsIdentity +0x1E8, PSConstTable +0x3CC, UpdateFlags +0x3D8, BoneMatrices +0x3DC (PrepareForRender /
// SetPixelShaderConstant / SetBoneMatrixCount as expanded by 0x00B70230, 0x00B77E20, 0x00B76BC0); Lights +0x164, LightBuffer +0x168,
// LightCount +0x16C (UpdateObjectSpaceLighting 0x00989CB0); sizeof 0x3E8 (Ego_r 0x410; the 0x0098AB00 factory allocates 0x3E8).
// Functions: Ego_r.pdb / FableWin.pdb spellings. Out of line: ApplyVertexShader 0x00988020, ApplyPixelShader 0x00988140,
// SetWorldTransform 0x009881F0, ResetWorldTransform 0x00988290, SetUserVertexShaderConstant(KMMMM) 0x00989B00, SetBoneTransform
// 0x0098A7F0, SetVSConstants 0x0098B930 (the CShaderRenderManager.cpp rows define its body in-TU, where VC7.1 expands it:
// UpdateObjectSpaceLighting 0x00989CB0 calls IDirect3DDevice9::SetVertexShaderConstantF in place) and the Update* helpers.
// Inline (no retail copy; expanded by every render pass): PrepareForRender(flags), SetPixelShaderConstant(index, value),
// SetBoneMatrixCount(count) (the STLport vector::resize it calls is out of line, 0x00B7EDF0), Get(), Set{Vertex,Pixel}ShadersEnable,
// PeekVertexShaderConstantLayout.
#ifndef FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_C4DVECTOR
#endif
#ifndef FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4
#endif
#ifndef FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#define FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT
#endif
#ifndef FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#endif
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/C4DVector.h"
#include "engine/CRGBFloatColour.h"
#include "engine/CRGBColour.h"
#include "engine/CMatrix3x4.h"
#include "engine/CMatrix4x4.h"
#include "engine/CIndexedArray.h"
#include "engine/CPreTransposedBoneMatrix.h"
#include "engine/CSimpleMemoryPool.h"
#include "engine/CVertexShaderConstant.h"
#include "engine/CVertexShaderConstantLayout.h"
#include "engine/CPixelShader.h"
#include "engine/CShaderGenericLight.h"
#include "engine/IDirect3DDevice9.h"
#include "engine/EVertexType.h"
#include "engine/EPrimitiveType.h"
#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_SELECTVERTEXBUFFER
#include "engine/CVertexBufferWin32.h"
#endif
struct IDirect3DVertexShader9;
struct IDirect3DVertexDeclaration9;
struct _D3DMATRIX;
class CRenderManager;
class CShaderResource;
class CShaderLight;
class CTexture;
class CVertexShader;
class CVertexBufferWin32;
class CIndexBuffer;

#ifdef FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
// User declarations reconstructed in original PDB field-list order; generated special members remain implicit.
class CShaderRenderManager : public CBaseClassNonCopyable {
public:
CShaderRenderManager();
public:
virtual ~CShaderRenderManager();
public:
static CShaderRenderManager& __fastcall Get() { return SingletonInstance; }
public:
void Initialise(CRenderManager* render_manager, IDirect3DDevice9* d3ddevice);
public:
void Uninitialise();
public:
void ResetStats();
public:
void GetStatsText(CCharString&, unsigned long);
public:
void SetVertexShaderConstantLayout(long index);
public:
long PeekVertexShaderConstantLayout() { return CurrentVSConstantLayoutIndex; }
public:
void SetVertexShadersEnable(bool enable, bool* old) { if (old) *old = VertexShadersEnabled; if (enable != VertexShadersEnabled) { if (enable) EnableVertexShaders(); else DisableVertexShaders(); } }
public:
void EnableVertexShaders();
public:
void ApplyVertexShader(const CVertexShader& shader, bool force);
public:
void DisableVertexShaders();
public:
void SetPixelShadersEnable(bool enable, bool* old) { if (old) *old = PixelShadersEnabled; if (enable != PixelShadersEnabled) { if (enable) EnablePixelShaders(); else DisablePixelShaders(); } }
public:
void EnablePixelShaders();
public:
void ApplyPixelShader(const CPixelShader& shader);
public:
void DisablePixelShaders();
public:
bool GetPixelShadersEnabled() const;
public:
bool GetVertexShadersEnabled() const;
public:
bool IsFixedFunctionVertexMode() const;
public:
FABLE_FORCEINLINE void PrepareForRender(unsigned long flags)
    {
        if (UpdateFlags & UPDATE_FLAG_RESERVED_VS_PRESETS)
            SetVSConstants(CurrentVSConstantLayout->Reserved.Offset, CurrentVSConstantLayout->ReservedPresets.GetAsCArray(),
                           CurrentVSConstantLayout->ReservedPresets.size());
        if (UpdateFlags & UPDATE_FLAG_PIXEL_SHADER)
            UpdatePixelShader();
        if (UpdateFlags & UPDATE_FLAG_PIXEL_SHADER_CONSTANTS)
            UpdatePixelShaderConstants();
        if ((flags & 0x400) && (UpdateFlags & UPDATE_FLAG_BONE_TRANSFORM))
            UpdateBoneTransform();
        if (flags & 0x40) {
            if (UpdateFlags & UPDATE_FLAG_WORLD_SPACE_TEXTURE_TRANSFORM)
                UpdateWorldSpaceTextureTransform();
        } else if (flags & 0x80) {
            if (UpdateFlags & UPDATE_FLAG_OBJECT_SPACE_TEXTURE_TRANSFORM)
                UpdateObjectSpaceTextureTransform();
        }
        if (flags & 0x200) {
            if (UpdateFlags & UPDATE_FLAG_WORLD_SPACE_FOG_TRANSFORM)
                UpdateWorldSpaceFogTransform();
        } else if (flags & 0x100) {
            if (UpdateFlags & UPDATE_FLAG_OBJECT_SPACE_FOG_TRANSFORM)
                UpdateObjectSpaceFogTransform();
        }
        if (UpdateFlags & UPDATE_FLAG_AMBIENT)
            UpdateAmbient();
        if (UpdateFlags & UPDATE_FLAG_FOG_COLOUR)
            UpdateFogColour();
        if (UpdateFlags & UPDATE_FLAG_LIGHT_GLOBALS)
            UpdateLightGlobals();
        if (flags & 8) {
            if (UpdateFlags & UPDATE_FLAG_OBJECT_SPACE_LIGHTING)
                UpdateObjectSpaceLighting(flags);
        } else if (flags & 0x10) {
            if (UpdateFlags & UPDATE_FLAG_WORLD_SPACE_LIGHTING)
                UpdateWorldSpaceLighting();
        }
        if ((flags & 0x20) && (UpdateFlags & UPDATE_FLAG_LOCALISED_SPHERE_MAPPING))
            UpdateLocalisedSphereMapping();
        if (!(flags & 1) && !WorldMatrixIsIdentity)
            ResetWorldTransform();
        if (UpdateFlags & UPDATE_FLAG_COMBINED_PROJECTION_TRANSFORM)
            UpdateCombinedProjectionTransform();
        if ((flags & 4) && (UpdateFlags & UPDATE_FLAG_CAMERA_POS))
            UpdateCameraPos();
    }
public:
void SelectVertexBuffer(CVertexBufferWin32& buffer);
public:
void DrawBuffersIndexed(const CTexture**, unsigned long, CVertexBufferWin32&, unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
public:
void DrawBuffersIndexed(const CTexture**, unsigned long, unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
public:
void DrawBuffersIndexed(CVertexBufferWin32&, unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
public:
void DrawBuffersIndexed(unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
public:
void DrawBuffersNonIndexed(const CTexture**, unsigned long, CVertexBufferWin32&, unsigned long, unsigned long, EPrimitiveType);
public:
void DrawBuffersNonIndexed(CVertexBufferWin32&, unsigned long, unsigned long, EPrimitiveType);
public:
void SetWorldTransform(const CMatrix3x4& matrix);
public:
void ResetWorldTransform();
public:
void SetBoneTransform(unsigned long index, const CMatrix3x4& matrix);
public:
void SetBoneTransformTransposed(unsigned long, const CMatrix4x4&);
public:
void SetBoneTransforms(long, long, const CPreTransposedBoneMatrix*);
public:
void SetViewTransform(const CMatrix3x4&);
public:
void SetCameraPos(const C3DVector&);
public:
void SetProjectionTransform(const CMatrix4x4&);
public:
void SetProjectionTransform(float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
public:
void SetProjectionTransform(float, float, float, float);
public:
void SetTextureTransform(unsigned long stage, const CMatrix3x4& matrix);
public:
void SetTextureTransformCount(long count);
public:
void SetFogTransform(const C4DVector& transform);
public:
void SetXBoxUserVertexShaderConstant(long, const CRGBFloatColour&);
public:
FABLE_FORCEINLINE void SetBoneMatrixCount(long count)
    {
        BoneMatrices.resize(count, CPreTransposedBoneMatrix());
    }
public:
void SetShadowTextureTransform(const CMatrix4x4&);
public:
void SetShadowFadeTransform(const C4DVector&);
public:
void SetShadowFadeFactors(float, float, float);
public:
void SetShadowSpotLightFallloffParameters(const CMatrix3x4&, float, float, const CRGBFloatColour&);
public:
void ResetLight(unsigned long);
public:
void InitialiseLight(unsigned long, const CShaderGenericLight&);
public:
void InitialiseLight(unsigned long, const CShaderLight&);
public:
void SetLightGlobal(unsigned long, const C4DVector&);
public:
void SetPixelShaderConstant(const CCharString&, const C4DVector&);
public:
#ifdef FABLE_RETAIL_PASS22_SHADER_ORIGINAL_PIXEL_CONSTANT_AT
// Actual02CFC170 uses table_index and calls CArray::At, not begin or operator[] directly.
FABLE_FORCEINLINE void SetPixelShaderConstant(unsigned long table_index, const C4DVector& value)
    {
        PSConstTable.At(table_index) = value;
        UpdateFlags |= 2;
    }
#else
FABLE_FORCEINLINE void SetPixelShaderConstant(unsigned long index, const C4DVector& value)
    {
        *(PSConstTable.begin() + index) = value;
        UpdateFlags |= 2;
    }
#endif

public:
long GetPixelShaderConstantTableIndex(const CCharString&);
public:
void SetAmbientColour(const CRGBFloatColour&);
public:
void SetFogColour(const CRGBFloatColour&);
public:
void SetUserVertexShaderConstant(unsigned long index, float x, float y, float z, float w);
public:
void SetUserVertexShaderConstant(unsigned long index, const C4DVector& value);
public:
void SetUserVertexShaderConstant(unsigned long index, const C3DVector& value, float w);
public:
void SetUserVertexShaderConstant(unsigned long index, const CRGBFloatColour& value);
public:
void SetPosCompressionVertexShaderConstant(float, float, float, float, float, float, float, float);
public:
void SetPosCompressionVertexShaderConstant(float, float, float, float, float, float);
public:
void SetUVCompressionVertexShaderConstant(float, float, float, float);
public:
void SetUserVertexShaderConstants(unsigned long index, long count, float* values);
public:
unsigned long GetMaxUserVertexShaderConstants() const;
public:
void SetVertexShaderConstantsDirect(unsigned long, const void*, unsigned long);
public:
bool GetSoftwareVertexShaderEnable() const;
public:
bool GetSoftwareFixedFunctionEnable() const;
public:
void SetSoftwareVertexShaderEnable(bool);
public:
void SetSoftwareFixedFunctionEnable(bool);
public:
CCountedPointer<CShaderResource> CreateResource();
public:
CVertexShader GetFixedFunctionVertexShader(EVertexType);
public:
IDirect3DDevice9* GetD3DDevice();
public:
#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_GETMAXIMUMLIGHTS
// Add-only opt-in (agent FIX8, row 0x00BF4570): FableWin.pdb ?GetMaximumLights@CShaderRenderManager@@QAEJXZ (0x02E012F0, `mov eax,6`, one
// PDB); inline in retail (0x00BF4655 `mov ebx,5` = GetMaximumLights() - 1).
long GetMaximumLights() { return 6; }
#else
long GetMaximumLights();
#endif
public:
void RegisterVertexShaderConstantLayout(long index, const CVertexShaderConstantLayout* layout);
public:
void UnregisterVertexShaderConstantLayouts();
public:
void OnPostViewportChanged();
public:
void SetMultisampleViewportScale(float);
private:
unsigned long CreateFixedFunctionVertexShader(const unsigned long*);
private:
CPixelShader CreatePixelShader(const CArray<unsigned long>&, const CArray<CCharString>&, const CCharString&);
public:
enum { MAX_SOFTWARE_LIGHTS=16, MAX_HARDWARE_LIGHTS=6, MAX_TEXTURE_TRANSFORMS=1 };
public:
enum { UPDATE_FLAG_PIXEL_SHADER=1, UPDATE_FLAG_PIXEL_SHADER_CONSTANTS=2, UPDATE_FLAG_RESERVED_VS_PRESETS=4, UPDATE_FLAG_AMBIENT=4, UPDATE_FLAG_CAMERA_POS=8, UPDATE_FLAG_WORLD_TRANSFORM=16, UPDATE_FLAG_BONE_TRANSFORM=32, UPDATE_FLAG_PIXEL_CONSTANTS=64, UPDATE_FLAG_COMBINED_PROJECTION_TRANSFORM=128, UPDATE_FLAG_OBJECT_SPACE_LIGHTING=256, UPDATE_FLAG_WORLD_SPACE_LIGHTING=512, UPDATE_FLAG_LIGHT_GLOBALS=1024, UPDATE_FLAG_OBJECT_SPACE_TEXTURE_TRANSFORM=2048, UPDATE_FLAG_WORLD_SPACE_TEXTURE_TRANSFORM=4096, UPDATE_FLAG_WORLD_SPACE_FOG_TRANSFORM=8192, UPDATE_FLAG_OBJECT_SPACE_FOG_TRANSFORM=16384, UPDATE_FLAG_LOCALISED_SPHERE_MAPPING=32768, UPDATE_FLAG_SREEN_SPACE_TRANSFORM=65536, UPDATE_FLAG_FOG_COLOUR=131072 };
public:
enum { UPDATE_FLAGS_WORLD_MATRIX_DEPENDANTS=51600, UPDATE_FLAGS_HW_LIGHTING=1792 };
public:
class CLightInfo { public: CShaderGenericLight Light; bool IsEnabled; bool UpdateFlag; };
private:
void UpdatePixelShader();
private:
void UpdatePixelShaderConstants();
private:
void UpdateAmbient();
private:
void UpdateFogColour();
private:
void UpdateWorldTransform();
private:
void UpdateBoneTransform();
private:
void UpdateCombinedProjectionTransform();
private:
void UpdateObjectSpaceLighting(unsigned long flags);
private:
void UpdateWorldSpaceLighting();
private:
void UpdateLightGlobals();
private:
void UpdateObjectSpaceTextureTransform();
private:
void UpdateWorldSpaceTextureTransform();
private:
void UpdateObjectSpaceFogTransform();
private:
void UpdateWorldSpaceFogTransform();
private:
void UpdateLocalisedSphereMapping();
private:
void UpdateCameraPos();
private:
void UpdateScreenSpaceTransform();
private:
void SetVSVectorAsColour(const CRGBColour&, float*);
private:
void SetVSColourConstant(long, const CRGBFloatColour&, float);
private:
void SetVSColourConstant(long, const CRGBFloatColour&);
private:
void SetVSVectorConstant(long, const C4DVector&);
private:
void SetVSVectorConstant(long, const C3DVector&, float);
private:
void SetVSConstant(long, float, float, float, float);
private:
void SetVSConstants(long reg, const void* data, unsigned long count);
private:
void SetVSMatrixConstantTransposed(long, const CMatrix4x4&, unsigned long);
private:
void SetVSMatrixConstantTransposed(long, const CMatrix3x4&, unsigned long);
private:
void SetPSConstants(unsigned long, const void*, unsigned long);
private:
void SetD3DMatrix(_D3DMATRIX&, const CMatrix3x4&);
private:
void SetD3DMatrix(_D3DMATRIX&, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
private:
CVertexShaderConstant MultiplyMatrixColumn(const CVertexShaderConstant&, const CMatrix3x4&);
private:
void AllocateLights(unsigned long, unsigned long);
private:
CVertexShaderConstantLayout* CurrentVSConstantLayout;
private:
long CurrentVSConstantLayoutIndex;
private:
CArray<const CVertexShaderConstantLayout*> VertexShaderConstantLayouts;
private:
CVertexShaderConstantLayout NullConstantLayout;
private:
CLightInfo* Lights;
private:
C4DVector* LightBuffer;
private:
unsigned long LightCount;
private:
unsigned long AllocatedLights;
private:
unsigned long AllocatedLightSize;
private:
CSimpleMemoryPool LightPool;
private:
CArray<C4DVector> LightGlobals;
private:
CArray<C4DVector> LightAttenuations;
private:
CRGBFloatColour AmbientColour;
private:
CRGBFloatColour FogColour;
private:
CRGBColour TextureFactor;
private:
CRenderManager* RenderManager;
private:
IDirect3DDevice9* D3DDevice;
private:
IDirect3DVertexShader9* CurrentVertexShader;
private:
IDirect3DVertexDeclaration9* CurrentVertexShaderVertexDeclairation;
private:
CPixelShader CurrentPixelShader;
private:
bool WorldMatrixIsIdentity;
private:
unsigned char _pad_0x1e9[0x7];
private:
CMatrix4x4 WorldMatrix;
private:
CMatrix4x4 ViewMatrix;
private:
CMatrix4x4 ProjectionMatrix;
private:
CMatrix4x4 ViewProjectionMatrix;
private:
CMatrix4x4 CombinedProjectionMatrix;
private:
CMatrix4x4 TextureTransforms[1];
private:
C4DVector FogTransform;
private:
C3DVector CameraPos;
private:
long TextureTransformCount;
private:
bool VertexShadersEnabled;
private:
bool PixelShadersEnabled;
private:
bool SWLightingEnable;
private:
bool SoftwareVertexShaderEnable;
private:
bool SoftwareFixedFunctionEnable;
private:
bool FixedFunctionVertexMode;
private:
float MultisampleViewPortScale;
private:
CArray<CTexture>* CycleTextures;
private:
unsigned long NextCycleTexture;
private:
unsigned long CycleTextureStage;
private:
CArray<CCountedPointer<CShaderResource> > ResourceManagers;
private:
CIndexedArray<CCharString> PSConstNames;
private:
CArray<C4DVector> PSConstTable;
private:
unsigned long UpdateFlags;
private:
CArray<CPreTransposedBoneMatrix> BoneMatrices;
private:
static CShaderRenderManager SingletonInstance;
};

#else
class CShaderRenderManager : public CBaseClassNonCopyable {
public:
    // ?CLightInfo@CShaderRenderManager: the light record (0x38 bytes: CShaderGenericLight 0x34, IsEnabled +0x34, UpdateFlag +0x35).
#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_CLIGHTINFO_CTOR
    // B3 opt-in (row 0x0098B420 AllocateLights): FableWin.pdb ??0CLightInfo@CShaderRenderManager@@QAE@XZ (inline in retail: the default
    // light of 0x0098CCC0 / 0x0098B420 zeroes Light.Size and stores IsEnabled = false, UpdateFlag = true). Needs FABLE_RETAIL_CSHADERGENERICLIGHT_CTOR.
    class CLightInfo { public: CShaderGenericLight Light; bool IsEnabled; bool UpdateFlag; CLightInfo() : IsEnabled(false), UpdateFlag(true) { } };
#else
    class CLightInfo { public: CShaderGenericLight Light; bool IsEnabled; bool UpdateFlag; };
#endif
    CShaderRenderManager();                                              // 0x0098AB00 ??0CShaderRenderManager@@QAE@XZ
    virtual ~CShaderRenderManager();                                     // ??1CShaderRenderManager@@UAE@XZ
    static CShaderRenderManager& __fastcall Get() { return SingletonInstance; }   // ?Get@CShaderRenderManager@@SIAAV1@XZ
    void Initialise(CRenderManager* render_manager, IDirect3DDevice9* d3ddevice);  // 0x0098ACF0
    void Uninitialise();                                                 // 0x0098A7A0
    void EnableVertexShaders();                                          // 0x00987FE0
    void DisableVertexShaders();                                         // 0x009880E0
    void EnablePixelShaders();                                           // 0x00988110
    void DisablePixelShaders();                                          // 0x00988190
    void SetVertexShadersEnable(bool enable, bool* old) { if (old) *old = VertexShadersEnabled; if (enable != VertexShadersEnabled) { if (enable) EnableVertexShaders(); else DisableVertexShaders(); } }
    void SetPixelShadersEnable(bool enable, bool* old) { if (old) *old = PixelShadersEnabled; if (enable != PixelShadersEnabled) { if (enable) EnablePixelShaders(); else DisablePixelShaders(); } }
    void RegisterVertexShaderConstantLayout(long index, const CVertexShaderConstantLayout* layout);
    long PeekVertexShaderConstantLayout() { return CurrentVSConstantLayoutIndex; }
    void SetVertexShaderConstantLayout(long index);                      // 0x0098B5E0
    void UnregisterVertexShaderConstantLayouts();                        // 0x0098B280
    void ApplyVertexShader(const CVertexShader& shader, bool force);     // 0x00988020 ?ApplyVertexShader@CShaderRenderManager@@QAEXABVCVertexShader@@_N@Z
    void ApplyPixelShader(const CPixelShader& shader);                   // 0x00988140 ?ApplyPixelShader@CShaderRenderManager@@QAEXABVCPixelShader@@@Z
    void ResetStats();
    void GetStatsText(CCharString&, unsigned long);
#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_ENABLED_INLINE
    // Opt-in (chunk 4010 scout, row 0x00BD3070): FableWin.pdb inline getters (9i/20b each; no Ego_r.pdb / Fable.exe copy): the row reads
    // PixelShadersEnabled +0x391 (0x00BD45A5, SetTextureFactor) and FixedFunctionVertexMode +0x395 (0x00BD54CB, SetWorldTransform) in place.
    bool GetPixelShadersEnabled() const { return PixelShadersEnabled; }
    bool GetVertexShadersEnabled() const;                                // ?GetVertexShadersEnabled@CShaderRenderManager@@QBE_NXZ
    bool IsFixedFunctionVertexMode() const { return FixedFunctionVertexMode; }
#elif defined(FABLE_RETAIL_CSHADERRENDERMANAGER_GETSHADERSENABLED_INLINE)
    // NF68 opt-in (row 0x00B32AD0 CEnginePrimitiveRenderer::PreRenderLayer): FableWin.pdb ?GetVertexShadersEnabled@CShaderRenderManager@@QBE_NXZ
    // (0x02DB1B50) / ?GetPixelShadersEnabled@CShaderRenderManager@@QBE_NXZ (0x02DB1B30), inline getters (no Fable.exe copy): retail reads
    // VertexShadersEnabled +0x390 / PixelShadersEnabled +0x391 in place (0x00B32AD8 / 0x00B32AEA).
    bool GetPixelShadersEnabled() const { return PixelShadersEnabled; }
    bool GetVertexShadersEnabled() const { return VertexShadersEnabled; }
    bool IsFixedFunctionVertexMode() const;
#else
    bool GetPixelShadersEnabled() const;                                 // ?GetPixelShadersEnabled@CShaderRenderManager@@QBE_NXZ
    bool GetVertexShadersEnabled() const;                                // ?GetVertexShadersEnabled@CShaderRenderManager@@QBE_NXZ
    bool IsFixedFunctionVertexMode() const;
#endif
#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_SELECTVERTEXBUFFER
    // Retail opt-in (chunk 2059, row 0x00BC25F0): ?SelectVertexBuffer@CShaderRenderManager@@QAEXAAVCVertexBufferWin32@@@Z has no
    // out-of-line copy in Ego_r.pdb or Fable.exe (FableWin.pdb debug body 537b/151i, assert build); 0x00BC2EF0..0x00BC2F0F expands it
    // as D3DDevice (+0x1D4)->SetStreamSource(0, buffer.PVertexBuffer, 0, buffer.Stride) with no null test.
    void SelectVertexBuffer(CVertexBufferWin32& buffer) { D3DDevice->SetStreamSource(0, buffer.PVertexBuffer, 0, buffer.Stride); }
#else
    void SelectVertexBuffer(CVertexBufferWin32& buffer);                 // ?SelectVertexBuffer@CShaderRenderManager@@QAEXAAVCVertexBufferWin32@@@Z
#endif
    void DrawBuffersIndexed(const CTexture**, unsigned long, CVertexBufferWin32&, unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
    void DrawBuffersIndexed(const CTexture**, unsigned long, unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
    void DrawBuffersIndexed(CVertexBufferWin32&, unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
    void DrawBuffersIndexed(unsigned long, unsigned long, CIndexBuffer&, unsigned long, unsigned long, EPrimitiveType);
#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_DRAWNONINDEXED_TEXTURES
    // Opt-in (chunk 2061, row 0x00BCC800 RenderWeaponTrail): FableWin.pdb
    // ?DrawBuffersNonIndexed@CShaderRenderManager@@QAEXQAPBVCTexture@@KAAVCVertexBufferWin32@@KKW4EPrimitiveType@@@Z (the texture array
    // parameter is itself const, `QAPBV`); inline in retail (0x00BCD20E..0x00BCD2A2 expands it). The row defines the body.
    void DrawBuffersNonIndexed(const CTexture** const textures, unsigned long texture_count, CVertexBufferWin32& vertex_buffer,
                               unsigned long start_vertex, unsigned long primitive_count, EPrimitiveType primitive_type);
#else
    void DrawBuffersNonIndexed(const CTexture**, unsigned long, CVertexBufferWin32&, unsigned long, unsigned long, EPrimitiveType);
#endif
    void DrawBuffersNonIndexed(CVertexBufferWin32&, unsigned long, unsigned long, EPrimitiveType);
    void SetWorldTransform(const CMatrix3x4& matrix);                    // 0x009881F0 ?SetWorldTransform@CShaderRenderManager@@QAEXABVCMatrix3x4@@@Z
    void ResetWorldTransform();                                          // 0x00988290 ?ResetWorldTransform@CShaderRenderManager@@QAEXXZ
    void SetBoneTransform(unsigned long index, const CMatrix3x4& matrix);   // 0x0098A7F0 ?SetBoneTransform@CShaderRenderManager@@QAEXKABVCMatrix3x4@@@Z
    void SetBoneTransformTransposed(unsigned long, const CMatrix4x4&);
    void SetBoneTransforms(long, long, const CPreTransposedBoneMatrix*);
    void SetViewTransform(const CMatrix3x4&);                            // 0x00988350
    void SetCameraPos(const C3DVector&);
    void SetProjectionTransform(const CMatrix4x4&);                      // 0x00988540
    void SetProjectionTransform(float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
    void SetProjectionTransform(float, float, float, float);
    void SetTextureTransform(unsigned long stage, const CMatrix3x4& matrix);   // ?SetTextureTransform@CShaderRenderManager@@QAEXKABVCMatrix3x4@@@Z
    void SetTextureTransformCount(long count);                           // ?SetTextureTransformCount@CShaderRenderManager@@QAEXJ@Z
    void SetFogTransform(const C4DVector& transform);                    // ?SetFogTransform@CShaderRenderManager@@QAEXABVC4DVector@@@Z
    void SetXBoxUserVertexShaderConstant(long, const CRGBFloatColour&);
    void SetShadowTextureTransform(const CMatrix4x4&);
    void SetShadowFadeTransform(const C4DVector&);
    void SetShadowFadeFactors(float, float, float);
    void SetShadowSpotLightFallloffParameters(const CMatrix3x4&, float, float, const CRGBFloatColour&);
    void ResetLight(unsigned long);                                      // 0x00988640
    void InitialiseLight(unsigned long, const CShaderGenericLight&);
    void InitialiseLight(unsigned long, const CShaderLight&);            // 0x00989830
    void SetLightGlobal(unsigned long, const C4DVector&);
    void SetPixelShaderConstant(const CCharString&, const C4DVector&);
    long GetPixelShaderConstantTableIndex(const CCharString&);
    void SetAmbientColour(const CRGBFloatColour&);
    void SetFogColour(const CRGBFloatColour&);                           // 0x00988320
    void SetUserVertexShaderConstant(unsigned long index, float x, float y, float z, float w);   // 0x00989B00 ?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKMMMM@Z
    void SetUserVertexShaderConstant(unsigned long index, const C4DVector& value);              // 0x00989AB0 ?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC4DVector@@@Z
    void SetUserVertexShaderConstant(unsigned long index, const C3DVector& value, float w);     // 0x00989A60 ?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVC3DVector@@M@Z
    void SetUserVertexShaderConstant(unsigned long index, const CRGBFloatColour& value);        // 0x00989B50 ?SetUserVertexShaderConstant@CShaderRenderManager@@QAEXKABVCRGBFloatColour@@@Z
    void SetUserVertexShaderConstants(unsigned long index, long count, float* values);          // 0x009896D0 ?SetUserVertexShaderConstants@CShaderRenderManager@@QAEXKJPAM@Z
    void SetPosCompressionVertexShaderConstant(float, float, float, float, float, float, float, float);
    void SetPosCompressionVertexShaderConstant(float, float, float, float, float, float);
    void SetUVCompressionVertexShaderConstant(float, float, float, float);
    unsigned long GetMaxUserVertexShaderConstants() const;
    void SetVertexShaderConstantsDirect(unsigned long, const void*, unsigned long);
    bool GetSoftwareVertexShaderEnable() const;
    bool GetSoftwareFixedFunctionEnable() const;
    void SetSoftwareVertexShaderEnable(bool);
    void SetSoftwareFixedFunctionEnable(bool);
    CCountedPointer<CShaderResource> CreateResource();                   // 0x0098B860
    CVertexShader GetFixedFunctionVertexShader(EVertexType);
    IDirect3DDevice9* GetD3DDevice();                                    // ?GetD3DDevice@CShaderRenderManager@@QAEPAUIDirect3DDevice9@@XZ
    long GetMaximumLights();
    void OnPostViewportChanged();
    void SetMultisampleViewportScale(float);

    // ?SetPixelShaderConstant@CShaderRenderManager@@QAEXKABVC4DVector@@@Z (inline): copy the value into the constant table and mark
    // the pixel constants dirty (update flag 2).
    #ifdef FABLE_RETAIL_PASS22_SHADER_ORIGINAL_PIXEL_CONSTANT_AT
// Actual02CFC170 uses table_index and calls CArray::At, not begin or operator[] directly.
FABLE_FORCEINLINE void SetPixelShaderConstant(unsigned long table_index, const C4DVector& value)
    {
        PSConstTable.At(table_index) = value;
        UpdateFlags |= 2;
    }
#else
FABLE_FORCEINLINE void SetPixelShaderConstant(unsigned long index, const C4DVector& value)
    {
#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_PSCONST_INDEX
        // Opt-in (chunk 2048): FableWin.pdb's debug copy is 28 instructions / 79 bytes = the CArray subscript (plain VC7.1 /Od of this
        // text, /opt/fable_lane/tools/fwsize.py); `*(begin() + index)` is 29 / 83.
        PSConstTable[index] = value;
#else
        *(PSConstTable.begin() + index) = value;
#endif
        UpdateFlags |= 2;
    }
#endif

    // ?SetBoneMatrixCount@CShaderRenderManager@@QAEXJ@Z (inline): size the bone-matrix table (STLport vector::resize, out of line).
    FABLE_FORCEINLINE void SetBoneMatrixCount(long count)
    {
        BoneMatrices.resize(count, CPreTransposedBoneMatrix());
    }
    // ?PrepareForRender@CShaderRenderManager@@QAEXK@Z (inline; the landed 0x00B77E20 / 0x00B76BC0 / 0x00B7C510 expansions and
    // CRenderManager2D::Render2DDrawList 0x009DA9F0): flush every dirty piece of shader state the vertex format `flags` uses.
    FABLE_FORCEINLINE void PrepareForRender(unsigned long flags)
    {
        if (UpdateFlags & 4)
            SetVSConstants(CurrentVSConstantLayout->Reserved.Offset, CurrentVSConstantLayout->ReservedPresets.GetAsCArray(),
                           CurrentVSConstantLayout->ReservedPresets.size());
        if (UpdateFlags & 1)
            UpdatePixelShader();
        if (UpdateFlags & 2)
            UpdatePixelShaderConstants();
        if ((flags & 0x400) && (UpdateFlags & 0x20))
            UpdateBoneTransform();
        if (flags & 0x40) {
            if (UpdateFlags & 0x1000)
                UpdateWorldSpaceTextureTransform();
        } else if (flags & 0x80) {
            if (UpdateFlags & 0x800)
                UpdateObjectSpaceTextureTransform();
        }
        if (flags & 0x200) {
            if (UpdateFlags & 0x2000)
                UpdateWorldSpaceFogTransform();
        } else if (flags & 0x100) {
            if (UpdateFlags & 0x4000)
                UpdateObjectSpaceFogTransform();
        }
        if (UpdateFlags & 4)
            UpdateAmbient();
        if (UpdateFlags & 0x20000)
            UpdateFogColour();
        if (UpdateFlags & 0x400)
            UpdateLightGlobals();
        if (flags & 8) {
            if (UpdateFlags & 0x100)
                UpdateObjectSpaceLighting(flags);
        } else if (flags & 0x10) {
            if (UpdateFlags & 0x200)
                UpdateWorldSpaceLighting();
        }
        if ((flags & 0x20) && (UpdateFlags & 0x8000))
            UpdateLocalisedSphereMapping();
        if (!(flags & 1) && !WorldMatrixIsIdentity)
            ResetWorldTransform();
        if (UpdateFlags & 0x80)
            UpdateCombinedProjectionTransform();
        if ((flags & 4) && (UpdateFlags & 8))
            UpdateCameraPos();
    }

private:
    static CShaderRenderManager SingletonInstance;                       // 0x013BC470 ?SingletonInstance@CShaderRenderManager@@0V1@A
    unsigned long CreateFixedFunctionVertexShader(const unsigned long*);
    CPixelShader CreatePixelShader(const CArray<unsigned long>&, const CArray<CCharString>&, const CCharString&);   // 0x0098A9A0
    void UpdateWorldTransform();
    void UpdateScreenSpaceTransform();
    void SetVSVectorAsColour(const CRGBColour&, float*);
    void SetVSColourConstant(long, const CRGBFloatColour&, float);
    void SetVSColourConstant(long, const CRGBFloatColour&);
    void SetVSVectorConstant(long, const C4DVector&);
    void SetVSVectorConstant(long, const C3DVector&, float);
    void SetVSConstant(long, float, float, float, float);
    void SetVSMatrixConstantTransposed(long, const CMatrix4x4&, unsigned long);
    void SetVSMatrixConstantTransposed(long, const CMatrix3x4&, unsigned long);
    void SetPSConstants(unsigned long, const void*, unsigned long);
    void SetD3DMatrix(_D3DMATRIX&, const CMatrix3x4&);
    void SetD3DMatrix(_D3DMATRIX&, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float);
    CVertexShaderConstant MultiplyMatrixColumn(const CVertexShaderConstant&, const CMatrix3x4&);
    void AllocateLights(unsigned long, unsigned long);
    void SetVSConstants(long reg, const void* data, unsigned long count);   // 0x0098B930 ?SetVSConstants@CShaderRenderManager@@AAEXJPBXK@Z
    void UpdatePixelShader();                                            // 0x00988A20 ?UpdatePixelShader@CShaderRenderManager@@AAEXXZ
    void UpdatePixelShaderConstants();                                   // 0x00989BF0
    void UpdateBoneTransform();                                          // 0x0098A8E0
    void UpdateWorldSpaceTextureTransform();                             // 0x009894B0
    void UpdateObjectSpaceTextureTransform();                            // 0x00989230
    void UpdateWorldSpaceFogTransform();                                 // 0x00989640
    void UpdateObjectSpaceFogTransform();                                // 0x00989540
    void UpdateAmbient();                                                // 0x00989760
    void UpdateFogColour();                                              // 0x009897C0
    void UpdateLightGlobals();                                           // 0x0098A760
    void UpdateObjectSpaceLighting(unsigned long flags);                 // 0x00989CB0 ?UpdateObjectSpaceLighting@CShaderRenderManager@@AAEXK@Z
    void UpdateWorldSpaceLighting();                                     // 0x0098A540
    void UpdateLocalisedSphereMapping();                                 // 0x00988E80
    void UpdateCombinedProjectionTransform();                            // 0x00988A50
    void UpdateCameraPos();                                              // 0x00989700

    CVertexShaderConstantLayout*   CurrentVSConstantLayout;              // +0x004
    long                           CurrentVSConstantLayoutIndex;         // +0x008
    CArray<const CVertexShaderConstantLayout*> VertexShaderConstantLayouts;   // +0x00c
    CVertexShaderConstantLayout    NullConstantLayout;                   // +0x018
    CLightInfo*                    Lights;                               // +0x164
    C4DVector*                     LightBuffer;                          // +0x168
    unsigned long                  LightCount;                           // +0x16c
    unsigned long                  AllocatedLights;                      // +0x170
    unsigned long                  AllocatedLightSize;                   // +0x174
    CSimpleMemoryPool              LightPool;                            // +0x178
    CArray<C4DVector>              LightGlobals;                         // +0x194
    CArray<C4DVector>              LightAttenuations;                    // +0x1a0
    CRGBFloatColour                AmbientColour;                        // +0x1ac
    CRGBFloatColour                FogColour;                            // +0x1bc
    CRGBColour                     TextureFactor;                        // +0x1cc
    CRenderManager*                RenderManager;                        // +0x1d0
    IDirect3DDevice9*              D3DDevice;                            // +0x1d4
    IDirect3DVertexShader9*        CurrentVertexShader;                  // +0x1d8
    IDirect3DVertexDeclaration9*   CurrentVertexShaderVertexDeclairation;   // +0x1dc (original spelling)
    CPixelShader                   CurrentPixelShader;                   // +0x1e0
    bool                           WorldMatrixIsIdentity;                // +0x1e8
    unsigned char                  _pad_0x1e9[0x7];                      // +0x1e9 (CMatrix4x4 alignment; Ego_r +0x1FC _padding_)
    CMatrix4x4                     WorldMatrix;                          // +0x1f0
    CMatrix4x4                     ViewMatrix;                           // +0x230
    CMatrix4x4                     ProjectionMatrix;                     // +0x270
    CMatrix4x4                     ViewProjectionMatrix;                 // +0x2b0
    CMatrix4x4                     CombinedProjectionMatrix;             // +0x2f0
    CMatrix4x4                     TextureTransforms[1];                 // +0x330
    C4DVector                      FogTransform;                         // +0x370
    C3DVector                      CameraPos;                            // +0x380
    long                           TextureTransformCount;                // +0x38c
    bool                           VertexShadersEnabled;                 // +0x390
    bool                           PixelShadersEnabled;                  // +0x391
    bool                           SWLightingEnable;                     // +0x392
    bool                           SoftwareVertexShaderEnable;           // +0x393
    bool                           SoftwareFixedFunctionEnable;          // +0x394
    bool                           FixedFunctionVertexMode;              // +0x395
    float                          MultisampleViewPortScale;             // +0x398
    CArray<CTexture>*              CycleTextures;                        // +0x39c
    unsigned long                  NextCycleTexture;                     // +0x3a0
    unsigned long                  CycleTextureStage;                    // +0x3a4
    CArray<CCountedPointer<CShaderResource> > ResourceManagers;          // +0x3a8
    CIndexedArray<CCharString>     PSConstNames;                         // +0x3b4 (CArray + STLport map, 0x18)
    CArray<C4DVector>              PSConstTable;                         // +0x3cc
    unsigned long                  UpdateFlags;                          // +0x3d8
    CArray<CPreTransposedBoneMatrix> BoneMatrices;                       // +0x3dc
};
#endif

FABLE_STATIC_ASSERT_AT(311, sizeof(CShaderRenderManager) == 0x3e8);

#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_INLINE_BLOCKDRAW
// Retail opt-in (chunk F2, row 0x00BCFB00 CEnginePrimitiveManagerAnimatedMeshesBase::RenderPrimitiveBlocksIndexBuffer): the bodies
// of two members retail expands there. ?SetBoneTransforms@CShaderRenderManager@@QAEXJJPBUCPreTransposedBoneMatrix@@@Z (Ego_r.pdb
// 0x00AE6440; no retail copy): three constant rows per matrix through the private SetVSConstants 0x0098B930. The six-argument
// ?DrawBuffersIndexed@..@@QAEXKKAAVCIndexBuffer@@KKW4EPrimitiveType@@@Z: the body the landed 0x00B8EB00 / 0x00BA7DB0 overloads expand
// (SetIndices, PT_NULL = the index buffer's own primitive type, RealiseRenderState 0x00A058C0, DrawIndexedPrimitive).
// The includer defines FABLE_RETAIL_CRENDERMANAGERCORE (engine/CRenderManager.h is included here for RealiseRenderState).
#include "engine/CIndexBuffer.h"
#include "engine/CRenderManager.h"
inline void CShaderRenderManager::SetBoneTransforms(long first_register, long count, const CPreTransposedBoneMatrix* matrices)
{
    SetVSConstants(first_register, matrices, count * 3);
}
inline void CShaderRenderManager::DrawBuffersIndexed(unsigned long min_vertex_index, unsigned long num_vertices, CIndexBuffer& index_buffer,
                                                     unsigned long start_index, unsigned long primitive_count, EPrimitiveType primitive_type)
{
    D3DDevice->SetIndices(index_buffer.PD3DIndexBuffer);
    if (primitive_type == PT_NULL)
        primitive_type = *reinterpret_cast<EPrimitiveType*>(index_buffer.PrimitiveType);
    RenderManager->RealiseRenderState();
    D3DDevice->DrawIndexedPrimitive(primitive_type, 0, min_vertex_index, num_vertices, start_index, primitive_count);
}
#endif

#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_INLINE_BUFFERDRAW
// Retail opt-in (wf8, row 0x00B903D0 CEnginePrimitiveManagerOcclusionBase::RenderUntexturedStaticMeshPrimitive; needs
// FABLE_RETAIL_CSHADERRENDERMANAGER_INLINE_BLOCKDRAW and FABLE_RETAIL_CVERTEXBUFFERWIN32): the bodies of three members retail expands
// there. FableWin.pdb ?IsFixedFunctionVertexMode@CShaderRenderManager@@QBE_NXZ (the +0x395 accessor),
// ?SelectVertexBuffer@CShaderRenderManager@@QAEXAAVCVertexBufferWin32@@@Z and the seven-argument
// ?DrawBuffersIndexed@..@@QAEXAAVCVertexBufferWin32@@KKAAVCIndexBuffer@@KKW4EPrimitiveType@@@Z (bodies as the landed out-of-line
// copy 0x00B8EB00: SetStreamSource, then the six-argument overload).
#include "engine/CVertexBufferWin32.h"
inline bool CShaderRenderManager::IsFixedFunctionVertexMode() const
{
    return FixedFunctionVertexMode;
}
inline void CShaderRenderManager::SelectVertexBuffer(CVertexBufferWin32& buffer)
{
    D3DDevice->SetStreamSource(0, buffer.PVertexBuffer, 0, buffer.Stride);
}
inline void CShaderRenderManager::DrawBuffersIndexed(CVertexBufferWin32& vertex_buffer, unsigned long min_vertex_index, unsigned long num_vertices,
                                                     CIndexBuffer& index_buffer, unsigned long start_index, unsigned long primitive_count,
                                                     EPrimitiveType primitive_type)
{
    SelectVertexBuffer(vertex_buffer);
    DrawBuffersIndexed(min_vertex_index, num_vertices, index_buffer, start_index, primitive_count, primitive_type);
}
#endif

#ifdef FABLE_RETAIL_CSHADERRENDERMANAGER_SETVERTEXSHADERCONSTANTSDIRECT_INLINE
// Opt-in (audit h3c2b, row 0x00B99300 CEnginePrimitiveManagerRepeatedStaticMeshes::ProcessLightingSW): the body of the PUBLIC inline
// ?SetVertexShaderConstantsDirect@CShaderRenderManager@@QAEXKPBXK@Z (FableWin.pdb 0x02E8EB50; Ego_d.pdb GPROC32, 33 debug bytes on ONE
// line, lib_shader_render_manager.h 195: the three arguments forwarded to one call; Ego_d parameter names index, data, count). Retail
// keeps its unreferenced COMDAT copy at 0x00B9C060 (`jmp 0x0098B930`, the only E9 to that target; this body compiles to those 5 bytes):
// outside callers of the private SetVSConstants 0x0098B930 (ProcessLightingSW 0x00B9953E / 0x00B99658, UploadShaderConstants
// 0x00B996DE / 0x00B996FC) are this wrapper expanded. Body only, no layout change.
inline void CShaderRenderManager::SetVertexShaderConstantsDirect(unsigned long index, const void* data, unsigned long count)
{
    SetVSConstants(index, data, count);
}
#endif
#ifdef FABLE_RETAIL_SHADER_DEVICE_GETTER_SPHERE_PASS31
// The editor calls this accessor immediately before the sphere-constant upload.
inline IDirect3DDevice9* CShaderRenderManager::GetD3DDevice() { return D3DDevice; }
#endif

#endif // FABLE_ENGINE_CSHADERRENDERMANAGER_H
