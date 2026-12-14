#ifndef FABLE_ENGINE_CRENDERSTATEMANAGER_H
#define FABLE_ENGINE_CRENDERSTATEMANAGER_H
#include "fable_compiler.h"
#ifdef FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_CPP_INLINE
#define FABLE_PASS22_RENDERSTATE_INLINE inline
#else
#define FABLE_PASS22_RENDERSTATE_INLINE FABLE_FORCEINLINE
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER
// Retail branch: one model (merged 2026-11-03 from chunk 723b/723c, the water / sprite render passes, and Codex pass 13, row
// 0x009DA9F0 CRenderManager2D::Render2DDrawList; Codex's FABLE_RETAIL_RENDER2D_TYPES model and its FABLE_RETAIL_RENDERSTATE_EXPAND_SET
// opt-in are folded in). The polymorphic retail class with its nested PDB types and the inline state setters every render
// pass expands. RTTI CRenderStateManager : CBaseClassNonCopyable : CBaseClass (vtable 0x0129C978; ~CRenderStateManager 0x00A044B0
// stores it, clears CRenderStateCaptureBlock::StateManager 0x013CB508 and PD3DDevice, then chains to ~CBaseClassNonCopyable
// 0x0099A300). Members: Ego_r.pdb names and offsets (sizeof 0x3A3C, the same in retail: the CRenderManagerCore constructor
// 0x00A0AFE0 stores its own first member at +0x3A3C); the nested CStateInfo (0x14, U-keyed:
// ?SetRenderState@CRenderStateManager@@AAEXKAAUCStateInfo@1@@Z), CStateStackElement (8) and CDeviceState (0x120C) are typed
// here (Ego_r.pdb struct layouts); data private as in the PDB declarations.
// Functions: Ego_r.pdb / FableWin.pdb spellings; the inline ones are __forceinline (plain inline runs out of VC7.1's inline
// budget in a pass that expands a dozen of them, 0x00B70230 and 0x009DA9F0). Out of line in retail: RestoreCaptureBlock()
// 0x00A05840, RealiseRenderState() 0x00A058C0. Inline everywhere (no retail copy): StartCaptureBlock, SetRenderState (private),
// AddStateToUpdateList (private) and the public Set* state setters below, with the PDB parameter types; each enum setter maps the
// engine enum (engine/RenderStateEnums.h) through its private static D3D table. Table names: the PDB DATA records Codex pass 13
// cited (verify with cvdump; chunk 723's descriptive g_textureUVModeToD3D / D3DBlendOpTable / D3DAlphaTestFuncTable are these
// tables). SetRenderState reads CurrentBookmarkMask directly: a local copy schedules the mask load before the state's mask for a
// constant value (0x00B75A0D). Lane gap: the bookmark test / or operand order varies block by block in retail and no
// spelling moves it (0x00B70230 3 of 7 blocks, 0x00B761D0 6 of 8, 0x00B751F0 6 of 7 come out the other way).
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/RenderStateEnums.h"
struct IDirect3DDevice9;
enum _D3DRENDERSTATETYPE;                                                // d3d9types.h (MS forward enums)
enum _D3DTEXTURESTAGESTATETYPE;
enum _D3DSAMPLERSTATETYPE;

#ifdef FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
// User declarations reconstructed in original PDB field-list order; generated special members remain implicit.
class CRenderStateManager : public CBaseClassNonCopyable {
public:
CRenderStateManager(unsigned long initFlags);
public:
virtual ~CRenderStateManager();
public:
void Init(IDirect3DDevice9* device);
public:
void RealiseRenderState();
public:
void SetDefaultRenderStates();
public:
void ForceResendRenderStatesToHardware();
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetPolyShadeMode(POLY_SHADE_MODE mode) { SetRenderState(D3DPolyShadeModeTable[mode], DeviceState.PolyShadeMode); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetPolyFillMode(POLY_FILL_MODE mode) { SetRenderState(D3DPolyFillModeTable[mode], DeviceState.PolyFillMode); }
public:
void SetColourWriteEnable(bool,bool,bool,bool);
public:
void SetColourWriteEnable(bool);
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetZBufferWriteEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.ZBufferWriteEnable); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetZBufferTestFunc(ZBUFFER_FUNC func) { SetRenderState(D3DZBufferFuncModeTable[func], DeviceState.ZBufferFunc); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetZBufferEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.ZBufferEnable); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetPolyCullMode(POLY_CULL_MODE mode) { SetRenderState(D3DPolyCullModeTable[mode], DeviceState.PolyCullMode); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetSourceAlphaBlendMode(ALPHA_BLEND_MODE mode) { SetRenderState(D3DAlphaBlendModeTable[mode], DeviceState.SourceAlphaBlendMode); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetDestAlphaBlendMode(ALPHA_BLEND_MODE mode) { SetRenderState(D3DAlphaBlendModeTable[mode], DeviceState.DestAlphaBlendMode); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetAlphaBlendEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.AlphaBlendEnable); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetAlphaTestEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.AlphaTestEnable); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetAlphaTestFunc(ALPHA_TEST_FUNC func) { SetRenderState(D3DAlphaFuncModeTable[func], DeviceState.AlphaTestFunc); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetAlphaRef(unsigned long ref) { SetRenderState(ref, DeviceState.AlphaRef); }
public:
void SetVertexBlending(VERTEX_BLEND_MODE);
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetFogEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.FogEnable); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetDitherEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.DitherEnable); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetFogStart(float start) { SetRenderState(*(unsigned long*)&start, DeviceState.FogStart); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetFogEnd(float end) { SetRenderState(*(unsigned long*)&end, DeviceState.FogEnd); }
public:
void SetFogDensity(float);
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetFogColour(unsigned long colour) { SetRenderState(colour, DeviceState.FogColour); }
public:
void SetFogMode(FOG_MODE);
public:
void SetFogVertexMode(FOG_MODE);
public:
void SetTextureFactor(unsigned long);
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetSpecularEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.SpecularEnable); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetLightingEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.LightingEnable); }
public:
void SetNormalizeNormals(bool);
public:
void SetAmbientMaterialColourSource(MATERIAL_COLOUR_SOURCE);
public:
void SetDiffuseMaterialColourSource(MATERIAL_COLOUR_SOURCE);
public:
void SetSpecularMaterialColourSource(MATERIAL_COLOUR_SOURCE);
public:
void SetPointSpriteEnable(bool);
public:
void SetPointScaleEnable(bool);
public:
void SetPointSize(float);
public:
void SetPointSizeMin(float);
public:
void SetPointSizeMax(float);
public:
void SetPointScaleConstantFactor(float);
public:
void SetPointScaleDistanceFactor(float);
public:
void SetPointScaleDistanceSqrFactor(float);
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetBlendOp(BLEND_OP blend_op) { SetRenderState(D3DBlendOpModeTable[blend_op], DeviceState.BlendOpMode); }
public:
void SetTextureCoordWrapUVW(long,bool,bool,bool);
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureMipMapMode(long stage, TEXTURE_MIPMAP_MODE mode) { SetRenderState(D3DTextureMipMapModeTable[mode], DeviceState.TextureMipMapMode[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureUVModeU(long stage, TEXTURE_UV_MODE mode) { SetRenderState(D3DTextureUVModeTable[mode], DeviceState.TextureUVModeU[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureUVModeV(long stage, TEXTURE_UV_MODE mode) { SetRenderState(D3DTextureUVModeTable[mode], DeviceState.TextureUVModeV[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureUVModeW(long stage, TEXTURE_UV_MODE mode) { SetRenderState(D3DTextureUVModeTable[mode], DeviceState.TextureUVModeW[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureFilterModeMag(long stage, TEXTURE_FILTER_MODE mode) { SetRenderState(D3DTextureFilterModeTable[mode], DeviceState.TextureFilterModeMag[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureFilterModeMin(long stage, TEXTURE_FILTER_MODE mode) { SetRenderState(D3DTextureFilterModeTable[mode], DeviceState.TextureFilterModeMin[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureMipmapLODBias(long stage, float bias) { SetRenderState(*(unsigned long*)&bias, DeviceState.TextureMipmapLODBias[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureOperation(long stage, TEXTURE_OP_MODE mode) { SetRenderState(D3DTextureOperationModeTable[mode], DeviceState.TextureOperation[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureAlphaOperation(long stage, TEXTURE_OP_MODE mode) { SetRenderState(D3DTextureOperationModeTable[mode], DeviceState.TextureAlphaOperation[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureArgument1(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureArgument1[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureArgument2(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureArgument2[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureAlphaArgument1(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureAlphaArgument1[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureAlphaArgument2(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureAlphaArgument2[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureMaxAnisotropy(long stage, long anisotropy) { SetRenderState(anisotropy, DeviceState.TextureMaxAnisotropy[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureCoordIndex(long stage, long index) { SetRenderState(index, DeviceState.TextureCoordIndex[stage]); }
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetTextureTransformMode(long stage, TEXTURE_TRANSFORM_MODE mode) { SetRenderState(D3DTextureTransformModeTable[mode], DeviceState.TextureTransformMode[stage]); }
public:
void SetTextureBorderColour(long,unsigned long);
public:
void SetTextureBumpEnvMatrix(long,float,float,float,float);
public:
void SetStencilEnable(bool);
public:
void SetStencilOpFail(STENCIL_OP_MODE);
public:
void SetStencilOpZFail(STENCIL_OP_MODE);
public:
void SetStencilOpPass(STENCIL_OP_MODE);
public:
void SetStencilFunc(STENCIL_FUNC);
public:
void SetStencilRef(unsigned long);
public:
void SetStencilMask(unsigned long);
public:
void SetStencilWriteMask(unsigned long);
public:
void SetDepthOffset(float);
public:
void SetSlopeScaledDepthOffset(float);
public:
FABLE_PASS22_RENDERSTATE_INLINE void SetClippingEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.ClippingEnable); }
public:
void SetSoftwareVertexProcessing(bool);
public:
void SetShadowFunc(SHADOW_FUNC);
public:
void SetSolidOffsetEnable(bool);
public:
bool IsSoftwareProcessingEnabled();
public:
void SetStippleEnable(bool);
public:
void SetStipplePattern(unsigned long *);
public:
void SetMultiSampleMode(MULTI_SAMPLE_MODE);
public:
void SetMultiSampleModeRenderTarget(MULTI_SAMPLE_MODE);
public:
void SetTextureColourSign(long,TEXTURE_COLOUR_SIGN);
public:
void SetBlendColour(unsigned long);
public:
#ifdef FABLE_RETAIL_PASS22_STATE_ORIGINAL_CAPTURE_STORE_SEQUENCE
// Original018B2101 store, debug block-id store omitted,018B211B..2A increment,018B2248 shift.
FABLE_PASS22_RENDERSTATE_INLINE void StartCaptureBlock(void* block_id)
    {
        StateStack[StateStackSize].State = &BookmarkDummyState;
        ++StateStackSize;
        CurrentBookmarkMask <<= 1;
    }
#else
FABLE_PASS22_RENDERSTATE_INLINE void StartCaptureBlock(void* block)
    {
        StateStack[StateStackSize++].State = &BookmarkDummyState;
        CurrentBookmarkMask <<= 1;
    }
#endif
public:
void RestoreCaptureBlock();
public:
enum { STATE_STACK_SIZE=1024, STATE_UPDATE_LIST_SIZE=256 };
public:
struct CStateInfo {
        enum STATE_TYPE { STATE_TYPE_NULL=0, STATE_TYPE_RENDER_STATE=1, STATE_TYPE_TEXTURE_STAGE_STATE=2, STATE_TYPE_SAMPLER_STAGE_STATE=3, STATE_TYPE_BOOKMARK=4 };
        CStateInfo();
        unsigned long CurrentState;
        unsigned long DesiredState;
        unsigned long BookmarkMask;
        union {
            _D3DTEXTURESTAGESTATETYPE TextureStageStateParam;
            _D3DRENDERSTATETYPE RenderStateParam;
            _D3DSAMPLERSTATETYPE SamplerStageStateParam;
        };
        bool DirtyListFlag;
        unsigned char StateType;
        unsigned char TextureStage;
    };
private:
FABLE_PASS22_RENDERSTATE_INLINE void SetRenderState(unsigned long value,CStateInfo& state_info)
    {
        if(state_info.DesiredState==value) return;
        if((state_info.BookmarkMask & CurrentBookmarkMask)==0) {
            state_info.BookmarkMask|=CurrentBookmarkMask;
            StateStack[StateStackSize].State=&state_info;
            StateStack[StateStackSize].Value=state_info.DesiredState;
            ++StateStackSize;
        }
        state_info.DesiredState=value;
        AddStateToUpdateList(state_info);
    }
private:
FABLE_PASS22_RENDERSTATE_INLINE void AddStateToUpdateList(CStateInfo& state_info)
    {
        if(!state_info.DirtyListFlag) {
            state_info.DirtyListFlag=true;
            StateUpdateList[StateUpdateListSize]=&state_info;
            ++StateUpdateListSize;
        }
    }
private:
void SetupRenderStates();
private:
void SetupRenderState(CStateInfo &,_D3DRENDERSTATETYPE);
private:
void SetupTextureStageState(CStateInfo &,_D3DTEXTURESTAGESTATETYPE,long);
private:
void SetupSamplerStageState(CStateInfo &,_D3DSAMPLERSTATETYPE,long);
private:
void CheckDeviceStateMatchesCache();
private:
IDirect3DDevice9* PD3DDevice;
private:
static unsigned long D3DTextureUVModeTable[4];
private:
static unsigned long D3DTextureFilterModeTable[3];
private:
static unsigned long D3DTextureMipMapModeTable[3];
private:
static unsigned long D3DTextureOperationModeTable[24];
private:
static unsigned long D3DTextureArgumentModeTable[20];
private:
static unsigned long D3DStencilOperationModeTable[8];
private:
static unsigned long D3DPolyShadeModeTable[2];
private:
static unsigned long D3DPolyFillModeTable[3];
private:
static unsigned long D3DPolyCullModeTable[3];
private:
static unsigned long D3DAlphaBlendModeTable[13];
private:
static unsigned long D3DAlphaFuncModeTable[8];
private:
static unsigned long D3DZBufferFuncModeTable[8];
private:
static unsigned long D3DStencilFuncModeTable[8];
private:
static unsigned long D3DVertexBlendModeTable[4];
private:
static unsigned long D3DShadowFuncModeTable[8];
private:
static unsigned long D3DTextureTransformModeTable[10];
private:
static unsigned long D3DMaterialColourSourceTable[3];
private:
static unsigned long D3DFogTableMode[4];
private:
static unsigned long D3DBlendOpModeTable[5];
private:
static _D3DRENDERSTATETYPE D3DTextureCoordWrapStageTable[8];
public:
class CDeviceState {
    public:
        CStateInfo PolyShadeMode;
        CStateInfo PolyFillMode;
        CStateInfo ColourWriteEnable;
        CStateInfo ZBufferWriteEnable;
        CStateInfo ZBufferEnable;
        CStateInfo ZBufferFunc;
        CStateInfo PolyCullMode;
        CStateInfo AlphaTestFunc;
        CStateInfo AlphaBlendEnable;
        CStateInfo AlphaTestEnable;
        CStateInfo AlphaRef;
        CStateInfo VertexBlendMode;
        CStateInfo SoftwareVertexProcessing;
        CStateInfo SourceAlphaBlendMode;
        CStateInfo DestAlphaBlendMode;
        CStateInfo FogEnable;
        CStateInfo FogColour;
        CStateInfo FogStart;
        CStateInfo FogEnd;
        CStateInfo FogDensity;
        CStateInfo FogMode;
        CStateInfo FogVertexMode;
        CStateInfo TextureFactor;
        CStateInfo SpecularEnable;
        CStateInfo AntialiasingOn;
        CStateInfo DitherEnable;
        CStateInfo ClippingEnable;
        CStateInfo LightingEnable;
        CStateInfo NormalizeNormals;
        CStateInfo AmbientMaterialColourSource;
        CStateInfo DiffuseMaterialColourSource;
        CStateInfo SpecularMaterialColourSource;
        CStateInfo PointSpriteEnable;
        CStateInfo PointScaleEnable;
        CStateInfo PointSize;
        CStateInfo PointSizeMin;
        CStateInfo PointSizeMax;
        CStateInfo PointScaleConstantFactor;
        CStateInfo PointScaleDistanceFactor;
        CStateInfo PointScaleDistanceSqrFactor;
        CStateInfo ShadowFunc;
        CStateInfo SolidOffsetEnable;
        CStateInfo DepthOffset;
        CStateInfo DepthOffsetSlope;
        CStateInfo StencilEnable;
        CStateInfo StencilOpFail;
        CStateInfo StencilOpZFail;
        CStateInfo StencilOpPass;
        CStateInfo StencilFunc;
        CStateInfo StencilRef;
        CStateInfo StencilMask;
        CStateInfo StencilWriteMask;
        CStateInfo StippleEnable;
        CStateInfo BlendOpMode;
        CStateInfo BlendColour;
        CStateInfo TextureCoordWrapMode[8];
        CStateInfo TextureMaxAnisotropy[8];
        CStateInfo TextureMipmapLODBias[8];
        CStateInfo TextureMipMapMode[8];
        CStateInfo TextureUVModeU[8];
        CStateInfo TextureUVModeV[8];
        CStateInfo TextureUVModeW[8];
        CStateInfo TextureFilterModeMin[8];
        CStateInfo TextureFilterModeMag[8];
        CStateInfo TextureOperation[8];
        CStateInfo TextureAlphaOperation[8];
        CStateInfo TextureArgument1[8];
        CStateInfo TextureArgument2[8];
        CStateInfo TextureAlphaArgument1[8];
        CStateInfo TextureAlphaArgument2[8];
        CStateInfo TextureCoordIndex[8];
        CStateInfo TextureTransformMode[8];
        CStateInfo TextureBorderColour[8];
        CStateInfo TextureBumpEnvMat00[8];
        CStateInfo TextureBumpEnvMat01[8];
        CStateInfo TextureBumpEnvMat10[8];
        CStateInfo TextureBumpEnvMat11[8];
    };
public:
struct CStateStackElement {
        CStateInfo* State;
        unsigned long Value;
    };
private:
CStateStackElement StateStack[STATE_STACK_SIZE];
private:
CStateInfo* StateUpdateList[STATE_UPDATE_LIST_SIZE];
private:
CStateInfo* AllStatesList[256];
private:
long StateStackSize;
private:
long StateUpdateListSize;
private:
long AllStatesListSize;
private:
unsigned long CurrentBookmarkMask;
private:
CDeviceState DeviceState;
private:
CStateInfo BookmarkDummyState;
private:
unsigned long InitFlags;
};

#else
class CRenderStateManager : public CBaseClassNonCopyable {
public:
    struct CStateInfo {                                                  // 0x14 bytes (Ego_r.pdb)
        CStateInfo();                                                    // ??0CStateInfo@CRenderStateManager@@QAE@XZ
        unsigned long CurrentState;                                      // +0x00
        unsigned long DesiredState;                                      // +0x04
        unsigned long BookmarkMask;                                      // +0x08
        union {                                                          // +0x0c CStateInfo_u_12: the D3D render/stage/sampler state id
            _D3DTEXTURESTAGESTATETYPE TextureStageStateParam;
            _D3DRENDERSTATETYPE       RenderStateParam;
            _D3DSAMPLERSTATETYPE      SamplerStageStateParam;
        };
        bool          DirtyListFlag;                                     // +0x10
        unsigned char StateType;                                         // +0x11
        unsigned char TextureStage;                                      // +0x12
    };
    struct CStateStackElement {                                          // 8 bytes (Ego_r.pdb)
        CStateInfo*   State;                                             // +0x00
        unsigned long Value;                                             // +0x04
    };
    class CDeviceState {                                                 // 0x120C bytes (Ego_r.pdb)
    public:
        CDeviceState();                                                  // ??0CDeviceState@CRenderStateManager@@QAE@XZ
        CStateInfo PolyShadeMode;               // +0x000
        CStateInfo PolyFillMode;                // +0x014
        CStateInfo ColourWriteEnable;           // +0x028
        CStateInfo ZBufferWriteEnable;          // +0x03c
        CStateInfo ZBufferEnable;               // +0x050
        CStateInfo ZBufferFunc;                 // +0x064
        CStateInfo PolyCullMode;                // +0x078
        CStateInfo AlphaTestFunc;               // +0x08c
        CStateInfo AlphaBlendEnable;            // +0x0a0
        CStateInfo AlphaTestEnable;             // +0x0b4
        CStateInfo AlphaRef;                    // +0x0c8
        CStateInfo VertexBlendMode;             // +0x0dc
        CStateInfo SoftwareVertexProcessing;    // +0x0f0
        CStateInfo SourceAlphaBlendMode;        // +0x104
        CStateInfo DestAlphaBlendMode;          // +0x118
        CStateInfo FogEnable;                   // +0x12c
        CStateInfo FogColour;                   // +0x140
        CStateInfo FogStart;                    // +0x154
        CStateInfo FogEnd;                      // +0x168
        CStateInfo FogDensity;                  // +0x17c
        CStateInfo FogMode;                     // +0x190
        CStateInfo FogVertexMode;               // +0x1a4
        CStateInfo TextureFactor;               // +0x1b8
        CStateInfo SpecularEnable;              // +0x1cc
        CStateInfo AntialiasingOn;              // +0x1e0
        CStateInfo DitherEnable;                // +0x1f4
        CStateInfo ClippingEnable;              // +0x208
        CStateInfo LightingEnable;              // +0x21c
        CStateInfo NormalizeNormals;            // +0x230
        CStateInfo AmbientMaterialColourSource; // +0x244
        CStateInfo DiffuseMaterialColourSource; // +0x258
        CStateInfo SpecularMaterialColourSource; // +0x26c
        CStateInfo PointSpriteEnable;           // +0x280
        CStateInfo PointScaleEnable;            // +0x294
        CStateInfo PointSize;                   // +0x2a8
        CStateInfo PointSizeMin;                // +0x2bc
        CStateInfo PointSizeMax;                // +0x2d0
        CStateInfo PointScaleConstantFactor;    // +0x2e4
        CStateInfo PointScaleDistanceFactor;    // +0x2f8
        CStateInfo PointScaleDistanceSqrFactor; // +0x30c
        CStateInfo ShadowFunc;                  // +0x320
        CStateInfo SolidOffsetEnable;           // +0x334
        CStateInfo DepthOffset;                 // +0x348
        CStateInfo DepthOffsetSlope;            // +0x35c
        CStateInfo StencilEnable;               // +0x370
        CStateInfo StencilOpFail;               // +0x384
        CStateInfo StencilOpZFail;              // +0x398
        CStateInfo StencilOpPass;               // +0x3ac
        CStateInfo StencilFunc;                 // +0x3c0
        CStateInfo StencilRef;                  // +0x3d4
        CStateInfo StencilMask;                 // +0x3e8
        CStateInfo StencilWriteMask;            // +0x3fc
        CStateInfo StippleEnable;               // +0x410
        CStateInfo BlendOpMode;                 // +0x424
        CStateInfo BlendColour;                 // +0x438
        CStateInfo TextureCoordWrapMode[8];     // +0x44c
        CStateInfo TextureMaxAnisotropy[8];     // +0x4ec
        CStateInfo TextureMipmapLODBias[8];     // +0x58c
        CStateInfo TextureMipMapMode[8];        // +0x62c
        CStateInfo TextureUVModeU[8];           // +0x6cc
        CStateInfo TextureUVModeV[8];           // +0x76c
        CStateInfo TextureUVModeW[8];           // +0x80c
        CStateInfo TextureFilterModeMin[8];     // +0x8ac
        CStateInfo TextureFilterModeMag[8];     // +0x94c
        CStateInfo TextureOperation[8];         // +0x9ec
        CStateInfo TextureAlphaOperation[8];    // +0xa8c
        CStateInfo TextureArgument1[8];         // +0xb2c
        CStateInfo TextureArgument2[8];         // +0xbcc
        CStateInfo TextureAlphaArgument1[8];    // +0xc6c
        CStateInfo TextureAlphaArgument2[8];    // +0xd0c
        CStateInfo TextureCoordIndex[8];        // +0xdac
        CStateInfo TextureTransformMode[8];     // +0xe4c
        CStateInfo TextureBorderColour[8];      // +0xeec
        CStateInfo TextureBumpEnvMat00[8];      // +0xf8c
        CStateInfo TextureBumpEnvMat01[8];      // +0x102c
        CStateInfo TextureBumpEnvMat10[8];      // +0x10cc
        CStateInfo TextureBumpEnvMat11[8];      // +0x116c
    };

    CRenderStateManager(unsigned long initFlags);                        // 0x00A05970 ??0CRenderStateManager@@QAE@K@Z
    virtual ~CRenderStateManager();                                      // slot 0  0x00A044B0 ??1CRenderStateManager@@UAE@XZ
    void Init(IDirect3DDevice9* device);                                 // ?Init@CRenderStateManager@@QAEXPAUIDirect3DDevice9@@@Z
    void ForceResendRenderStatesToHardware();                            // 0x00A044E0
    void SetDefaultRenderStates();                                       // 0x00A059E0 ?SetDefaultRenderStates@CRenderStateManager@@QAEXXZ
    void RealiseRenderState();                                           // 0x00A058C0 ?RealiseRenderState@CRenderStateManager@@QAEXXZ
    void RestoreCaptureBlock();                                          // 0x00A05840 ?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ
    // ?StartCaptureBlock@CRenderStateManager@@QAEXPAX@Z: push the bookmark marker and open a new bookmark bit (the block
    // argument is not stored in retail: 0x00B70230 writes only StateStack[n].State).
    FABLE_FORCEINLINE void StartCaptureBlock(void* block)
    {
        StateStack[StateStackSize++].State = &BookmarkDummyState;
        CurrentBookmarkMask <<= 1;
    }

    // Public state setters (Ego_r.pdb / FableWin.pdb spellings and parameter types), inline in retail. A bool setter passes
    // `enable ? 1 : 0` (0x009DA9F0 SetZBufferEnable(zbuffer): `xor ecx,ecx ; test dl,dl ; setne cl`, not movzx).
    FABLE_FORCEINLINE void SetPolyCullMode(POLY_CULL_MODE mode) { SetRenderState(D3DPolyCullModeTable[mode], DeviceState.PolyCullMode); }
    FABLE_FORCEINLINE void SetPolyFillMode(POLY_FILL_MODE mode) { SetRenderState(D3DPolyFillModeTable[mode], DeviceState.PolyFillMode); }
    FABLE_FORCEINLINE void SetPolyShadeMode(POLY_SHADE_MODE mode) { SetRenderState(D3DPolyShadeModeTable[mode], DeviceState.PolyShadeMode); }
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_ORIGINAL_FORMALS_PASS22
    FABLE_FORCEINLINE void SetZBufferWriteEnable(bool enabled) { SetRenderState(enabled ? 1 : 0, DeviceState.ZBufferWriteEnable); }
#else
#ifdef FABLE_RETAIL_ANIMATED_MESH_STATE_PASS33
    FABLE_FORCEINLINE void SetZBufferWriteEnable(bool enable) { SetRenderState(enable, DeviceState.ZBufferWriteEnable); }
#else
    FABLE_FORCEINLINE void SetZBufferWriteEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.ZBufferWriteEnable); }
#endif
#endif
    FABLE_FORCEINLINE void SetZBufferEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.ZBufferEnable); }
    FABLE_FORCEINLINE void SetZBufferTestFunc(ZBUFFER_FUNC func) { SetRenderState(D3DZBufferFuncModeTable[func], DeviceState.ZBufferFunc); }
#ifdef FABLE_RETAIL_ANIMATED_MESH_STATE_PASS33
    FABLE_FORCEINLINE void SetAlphaBlendEnable(bool enable) { SetRenderState(enable, DeviceState.AlphaBlendEnable); }
#else
    FABLE_FORCEINLINE void SetAlphaBlendEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.AlphaBlendEnable); }
#endif
    FABLE_FORCEINLINE void SetSourceAlphaBlendMode(ALPHA_BLEND_MODE mode) { SetRenderState(D3DAlphaBlendModeTable[mode], DeviceState.SourceAlphaBlendMode); }
    FABLE_FORCEINLINE void SetDestAlphaBlendMode(ALPHA_BLEND_MODE mode) { SetRenderState(D3DAlphaBlendModeTable[mode], DeviceState.DestAlphaBlendMode); }
#ifdef FABLE_RETAIL_ANIMATED_MESH_STATE_PASS33
    FABLE_FORCEINLINE void SetAlphaTestEnable(bool enable) { SetRenderState(enable, DeviceState.AlphaTestEnable); }
#else
    FABLE_FORCEINLINE void SetAlphaTestEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.AlphaTestEnable); }
#endif
    FABLE_FORCEINLINE void SetAlphaTestFunc(ALPHA_TEST_FUNC func) { SetRenderState(D3DAlphaFuncModeTable[func], DeviceState.AlphaTestFunc); }
    FABLE_FORCEINLINE void SetAlphaRef(unsigned long ref) { SetRenderState(ref, DeviceState.AlphaRef); }
    FABLE_FORCEINLINE void SetBlendOp(BLEND_OP op) { SetRenderState(D3DBlendOpModeTable[op], DeviceState.BlendOpMode); }
#ifdef FABLE_RETAIL_ANIMATED_MESH_STATE_PASS33
    FABLE_FORCEINLINE void SetFogEnable(bool enable) { SetRenderState(enable, DeviceState.FogEnable); }
#else
    FABLE_FORCEINLINE void SetFogEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.FogEnable); }
#endif
#ifdef FABLE_RETAIL_ANIMATED_MESH_STATE_PASS33
    FABLE_FORCEINLINE void SetSpecularEnable(bool enable) { SetRenderState(enable, DeviceState.SpecularEnable); }
#else
    FABLE_FORCEINLINE void SetSpecularEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.SpecularEnable); }
#endif
    FABLE_FORCEINLINE void SetClippingEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.ClippingEnable); }
    FABLE_FORCEINLINE void SetTextureFilterModeMin(long stage, TEXTURE_FILTER_MODE mode) { SetRenderState(D3DTextureFilterModeTable[mode], DeviceState.TextureFilterModeMin[stage]); }
    FABLE_FORCEINLINE void SetTextureFilterModeMag(long stage, TEXTURE_FILTER_MODE mode) { SetRenderState(D3DTextureFilterModeTable[mode], DeviceState.TextureFilterModeMag[stage]); }
    FABLE_FORCEINLINE void SetTextureMipMapMode(long stage, TEXTURE_MIPMAP_MODE mode) { SetRenderState(D3DTextureMipMapModeTable[mode], DeviceState.TextureMipMapMode[stage]); }
    FABLE_FORCEINLINE void SetTextureUVModeU(long stage, TEXTURE_UV_MODE mode) { SetRenderState(D3DTextureUVModeTable[mode], DeviceState.TextureUVModeU[stage]); }
    FABLE_FORCEINLINE void SetTextureUVModeV(long stage, TEXTURE_UV_MODE mode) { SetRenderState(D3DTextureUVModeTable[mode], DeviceState.TextureUVModeV[stage]); }
    FABLE_FORCEINLINE void SetTextureUVModeW(long stage, TEXTURE_UV_MODE mode) { SetRenderState(D3DTextureUVModeTable[mode], DeviceState.TextureUVModeW[stage]); }
    FABLE_FORCEINLINE void SetTextureCoordIndex(long stage, long index) { SetRenderState(index, DeviceState.TextureCoordIndex[stage]); }
    // Texture stage colour / alpha operation and argument setters (?SetTextureOperation@CRenderStateManager@@QAEXJW4TEXTURE_OP_MODE@@@Z,
    // ?SetTextureArgument1@CRenderStateManager@@QAEXJW4TEXTURE_ARG_MODE@@@Z, ...): FableWin.pdb has the out-of-line debug copies, Ego_r.pdb
    // none (inline in release); the CEngineStateBlock* Apply bodies 0x00B573A0.. expand them through D3DTextureOperationModeTable
    // 0x01396E70 / D3DTextureArgumentModeTable 0x01396EE8.
    FABLE_FORCEINLINE void SetTextureOperation(long stage, TEXTURE_OP_MODE mode) { SetRenderState(D3DTextureOperationModeTable[mode], DeviceState.TextureOperation[stage]); }
    FABLE_FORCEINLINE void SetTextureAlphaOperation(long stage, TEXTURE_OP_MODE mode) { SetRenderState(D3DTextureOperationModeTable[mode], DeviceState.TextureAlphaOperation[stage]); }
    FABLE_FORCEINLINE void SetTextureArgument1(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureArgument1[stage]); }
    FABLE_FORCEINLINE void SetTextureArgument2(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureArgument2[stage]); }
    FABLE_FORCEINLINE void SetTextureAlphaArgument1(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureAlphaArgument1[stage]); }
    FABLE_FORCEINLINE void SetTextureAlphaArgument2(long stage, TEXTURE_ARG_MODE mode) { SetRenderState(D3DTextureArgumentModeTable[mode], DeviceState.TextureAlphaArgument2[stage]); }
    // More public setters with no out-of-line copy in Ego_r.pdb (FableWin.pdb has the debug bodies), expanded by
    // CEngine::SetDefaultRenderStates 0x00B24850: fog colour / range (a float's bits are the D3D value: retail spills the constant
    // to a stack slot and reloads it as a dword, 0x00B24E7E), dither, lighting, anisotropy and the texture transform flags
    // (D3DTextureTransformModeTable 0x01396FCC).
    FABLE_FORCEINLINE void SetFogColour(unsigned long colour) { SetRenderState(colour, DeviceState.FogColour); }
    FABLE_FORCEINLINE void SetFogStart(float start) { SetRenderState(*(unsigned long*)&start, DeviceState.FogStart); }
    FABLE_FORCEINLINE void SetFogEnd(float end) { SetRenderState(*(unsigned long*)&end, DeviceState.FogEnd); }
    FABLE_FORCEINLINE void SetDitherEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.DitherEnable); }
    FABLE_FORCEINLINE void SetLightingEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.LightingEnable); }
    FABLE_FORCEINLINE void SetTextureMaxAnisotropy(long stage, long anisotropy) { SetRenderState(anisotropy, DeviceState.TextureMaxAnisotropy[stage]); }
    #ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_DEFAULT_TRANSFORM
    // Retail opt-in (Codex pass 21): original setter signature and fields from FableWin; native00b25426 inline site.
    FABLE_FORCEINLINE void SetTextureTransformMode(long stage, TEXTURE_TRANSFORM_MODE mode) { SetRenderState(D3DTextureTransformModeTable[mode], (DeviceState.TextureTransformMode[stage])); }
#else
    FABLE_FORCEINLINE void SetTextureTransformMode(long stage, TEXTURE_TRANSFORM_MODE mode) { SetRenderState(D3DTextureTransformModeTable[mode], DeviceState.TextureTransformMode[stage]); }
#endif
    // ?SetTextureMipmapLODBias@CRenderStateManager@@QAEXJM@Z: the float's bits are the D3D value (0x00B705DE: the bias is copied
    // to a stack slot and reloaded as a dword).
    FABLE_FORCEINLINE void SetTextureMipmapLODBias(long stage, float bias) { SetRenderState(*(unsigned long*)&bias, DeviceState.TextureMipmapLODBias[stage]); }

    // The rest of the PDB interface (out of line).
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_COLOURWRITE4
    // Chunk 773 (row 0x00F38A10 CSurfaceCompositor::SetBlendMode): ?SetColourWriteEnable@CRenderStateManager@@QAEX_N000@Z is in
    // FableWin.pdb only (debug copy); Ego_r.pdb and retail Fable.exe have no out-of-line copy, and 0x00F38F71 expands it with the
    // folded D3DRS_COLORWRITEENABLE mask 7 (red | green | blue) straight into SetRenderState on ColourWriteEnable (+0x28).
    FABLE_FORCEINLINE void SetColourWriteEnable(bool red, bool green, bool blue, bool alpha)
    {
        SetRenderState((red ? 1 : 0) | (green ? 2 : 0) | (blue ? 4 : 0) | (alpha ? 8 : 0), DeviceState.ColourWriteEnable);
    }
#else
    void SetColourWriteEnable(bool,bool,bool,bool);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
    // Retail opt-in (chunk 892, row 0x00BF01E0 CEnginePrimitiveRenderUtil::SetupOutlineSmoothAlphaStencilMaskStates):
    // ?SetColourWriteEnable@CRenderStateManager@@QAEX_N@Z has no out-of-line copy in retail; 0x00BF02A9.. expands it into
    // SetRenderState on ColourWriteEnable (+0x28; value 0 for false). The true value 0xF (all four channels) is the landed
    // 0x00B8D420's spelling `value ? 15 : 0`.
#ifdef FABLE_RETAIL_ANIMATED_MESH_STATE_PASS33
    FABLE_FORCEINLINE void SetColourWriteEnable(bool enable) { SetRenderState(15 * enable, DeviceState.ColourWriteEnable); }
#else
    FABLE_FORCEINLINE void SetColourWriteEnable(bool enable) { SetRenderState(enable ? 15 : 0, DeviceState.ColourWriteEnable); }
#endif
#else
    void SetColourWriteEnable(bool);
#endif
    void SetVertexBlending(VERTEX_BLEND_MODE);
    void SetFogDensity(float);
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETFOGMODE_INLINE
    // NF45 opt-in (row 0x00B47630 CEngineLightingManager::SetupDefaultFogStates): Ego_r.pdb / FableWin.pdb
    // ?SetFogMode@CRenderStateManager@@QAEXW4FOG_MODE@@@Z expanded in place: SetRenderState on FogMode (+0x190, core +0x29A8) through
    // D3DFogTableMode 0x01396F58 ({0, 3, 1, 2} = D3DFOG_NONE, LINEAR, EXP, EXP2; reloc_bindings.tsv binds it from 0x00A059E0).
    FABLE_FORCEINLINE void SetFogMode(FOG_MODE mode) { SetRenderState(D3DFogTableMode[mode], DeviceState.FogMode); }
#else
    void SetFogMode(FOG_MODE);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETFOGVERTEXMODE_INLINE
    // NF45 opt-in (row 0x00B47630): ?SetFogVertexMode@CRenderStateManager@@QAEXW4FOG_MODE@@@Z expanded in place: SetRenderState on
    // FogVertexMode (+0x1A4, core +0x29BC) through the same D3DFogTableMode.
    FABLE_FORCEINLINE void SetFogVertexMode(FOG_MODE mode) { SetRenderState(D3DFogTableMode[mode], DeviceState.FogVertexMode); }
#else
    void SetFogVertexMode(FOG_MODE);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETTEXTUREFACTOR_INLINE
    // NF45 opt-in (rows 0x00B90700 / 0x00B90CD0 CEnginePrimitiveManagerOcclusionBase): Ego_r.pdb / FableWin.pdb
    // ?SetTextureFactor@CRenderStateManager@@QAEXK@Z expanded in place: SetRenderState on TextureFactor (+0x1B8, core +0x29D0) with the
    // colour as given.
    FABLE_FORCEINLINE void SetTextureFactor(unsigned long factor) { SetRenderState(factor, DeviceState.TextureFactor); }
#else
    void SetTextureFactor(unsigned long);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETNORMALIZENORMALS_INLINE
    // NF45 opt-in (row 0x00B32300 CEnginePrimitiveRenderer::InitialiseGlobalLights): Ego_r.pdb / FableWin.pdb
    // ?SetNormalizeNormals@CRenderStateManager@@QAEX_N@Z expanded in place (0x00B32446..: SetRenderState on NormalizeNormals +0x230,
    // core +0x2A48, value 1 for true), as the other bool setters.
    FABLE_FORCEINLINE void SetNormalizeNormals(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.NormalizeNormals); }
#else
    void SetNormalizeNormals(bool);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETAMBIENTMATERIALCOLOURSOURCE_INLINE
    // NF45 opt-in (row 0x00B32300): ?SetAmbientMaterialColourSource@CRenderStateManager@@QAEXW4MATERIAL_COLOUR_SOURCE@@@Z expanded in
    // place: SetRenderState on AmbientMaterialColourSource (+0x244, core +0x2A5C) through D3DMaterialColourSourceTable 0x01396FF4.
    FABLE_FORCEINLINE void SetAmbientMaterialColourSource(MATERIAL_COLOUR_SOURCE source) { SetRenderState(D3DMaterialColourSourceTable[source], DeviceState.AmbientMaterialColourSource); }
#else
    void SetAmbientMaterialColourSource(MATERIAL_COLOUR_SOURCE);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETDIFFUSEMATERIALCOLOURSOURCE_INLINE
    // NF45 opt-in (row 0x00B32300): ?SetDiffuseMaterialColourSource@CRenderStateManager@@QAEXW4MATERIAL_COLOUR_SOURCE@@@Z expanded in
    // place: SetRenderState on DiffuseMaterialColourSource (+0x258, core +0x2A70) through D3DMaterialColourSourceTable 0x01396FF4.
    FABLE_FORCEINLINE void SetDiffuseMaterialColourSource(MATERIAL_COLOUR_SOURCE source) { SetRenderState(D3DMaterialColourSourceTable[source], DeviceState.DiffuseMaterialColourSource); }
#else
    void SetDiffuseMaterialColourSource(MATERIAL_COLOUR_SOURCE);
#endif
    void SetSpecularMaterialColourSource(MATERIAL_COLOUR_SOURCE);
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_POINTSPRITE_INLINE
    // Retail opt-in (chunk 2031, row 0x00B54E30 CEngineWeatherRenderer::RenderSnow): FableWin.pdb ?SetPointSpriteEnable@CRenderStateManager@@QAEX_N@Z
    // and ?SetPointScaleEnable@CRenderStateManager@@QAEX_N@Z (no Ego_r.pdb copy, no retail out-of-line copy): RenderSnow expands both into
    // SetRenderState on PointSpriteEnable (+0x280, core +0x2A98, 0x00B55063..0x00B550CC) and PointScaleEnable (+0x294, core +0x2AAC,
    // 0x00B550D1..0x00B5512A), value 1 for true, as the other bool setters.
    FABLE_FORCEINLINE void SetPointSpriteEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.PointSpriteEnable); }
    FABLE_FORCEINLINE void SetPointScaleEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.PointScaleEnable); }
#else
    void SetPointSpriteEnable(bool);
    void SetPointScaleEnable(bool);
#endif
    void SetPointSize(float);
    void SetPointSizeMin(float);
    void SetPointSizeMax(float);
    void SetPointScaleConstantFactor(float);
    void SetPointScaleDistanceFactor(float);
    void SetPointScaleDistanceSqrFactor(float);
    void SetTextureCoordWrapUVW(long,bool,bool,bool);
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_BORDERCOLOUR
    // Opt-in (wfE5, row 0x00BBAC60; re-applied from chunk 888): Ego_r.pdb / FableWin.pdb ?SetTextureBorderColour@CRenderStateManager@@QAEXJK@Z
    // has no out-of-line copy in retail Fable.exe; 0x00BBB611 expands it into SetRenderState on TextureBorderColour[stage] (+0x3704).
    FABLE_FORCEINLINE void SetTextureBorderColour(long stage, unsigned long colour) { SetRenderState(colour, DeviceState.TextureBorderColour[stage]); }
#else
    void SetTextureBorderColour(long,unsigned long);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_DISPLACEMENT_INLINE
    // Retail opt-in (row 0x00B87870 ApplyDisplacement): ?SetTextureBumpEnvMatrix@CRenderStateManager@@QAEXJMMMM@Z has no retail / Ego_r
    // out-of-line copy (FableWin debug 0x02D54210); 0x00B87FA4.. expands it per stage as Mat00, Mat10, Mat01, Mat11 from the 1st..4th
    // float params in order (proved by the home-slot order of the two 0.0f args): the matrix is passed column by column (parameter
    // names descriptive; the PDB extracts carry no parameter names).
    FABLE_FORCEINLINE void SetTextureBumpEnvMatrix(long stage, float m00, float m10, float m01, float m11)
    {
        SetRenderState(*(unsigned long*)&m00, DeviceState.TextureBumpEnvMat00[stage]);
        SetRenderState(*(unsigned long*)&m10, DeviceState.TextureBumpEnvMat10[stage]);
        SetRenderState(*(unsigned long*)&m01, DeviceState.TextureBumpEnvMat01[stage]);
        SetRenderState(*(unsigned long*)&m11, DeviceState.TextureBumpEnvMat11[stage]);
    }
#else
    void SetTextureBumpEnvMatrix(long,float,float,float,float);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_STENCIL_INLINE
    // Retail opt-in (chunk 792, rows 0x00B5A3F0 CEngineScreenEffectColourFilter::ApplyColourFilter / 0x00B5AF80 RenderColorFilteredQuad):
    // ?SetStencilEnable@CRenderStateManager@@QAEX_N@Z, ?SetStencilFunc@CRenderStateManager@@QAEXW4STENCIL_FUNC@@@Z,
    // ?SetStencilRef@CRenderStateManager@@QAEXK@Z, ?SetStencilMask@CRenderStateManager@@QAEXK@Z (Ego_r.pdb / FableWin.pdb name sets) have
    // no out-of-line copy in retail Fable.exe: both rows expand them into SetRenderState on StencilEnable +0x370 (0x00B5AB01, value 1),
    // StencilFunc +0x3C0 (0x00B5AB6D, D3DStencilFuncModeTable 0x01396E18 [STENCIL_FUNC_EQUAL] = D3DCMP_EQUAL), StencilMask +0x3E8
    // (0x00B5ABDA, immediate 2) and StencilRef +0x3D4 (0x00B5AC46, immediate 0). The default branch keeps the declarations.
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_ORIGINAL_FORMALS_PASS22
    FABLE_FORCEINLINE void SetStencilEnable(bool on) { SetRenderState(on ? 1 : 0, DeviceState.StencilEnable); }
#else
    FABLE_FORCEINLINE void SetStencilEnable(bool enable) { SetRenderState(enable ? 1 : 0, DeviceState.StencilEnable); }
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_ORIGINAL_FORMALS_PASS22
    FABLE_FORCEINLINE void SetStencilFunc(STENCIL_FUNC mode) { SetRenderState(D3DStencilFuncModeTable[mode], DeviceState.StencilFunc); }
#else
    FABLE_FORCEINLINE void SetStencilFunc(STENCIL_FUNC func) { SetRenderState(D3DStencilFuncModeTable[func], DeviceState.StencilFunc); }
#endif
    FABLE_FORCEINLINE void SetStencilRef(unsigned long ref) { SetRenderState(ref, DeviceState.StencilRef); }
    FABLE_FORCEINLINE void SetStencilMask(unsigned long mask) { SetRenderState(mask, DeviceState.StencilMask); }
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_DISPLACEMENT_INLINE
    // Retail opt-in (row 0x00B87870): ?SetStencilOpFail / ?SetStencilOpZFail@CRenderStateManager@@QAEXW4STENCIL_OP_MODE@@@Z have no retail copy
    // (FableWin debug 0x02DBB250 / 0x02DBB290); expanded at 0x00B87C5C / 0x00B87CC8.
    FABLE_FORCEINLINE void SetStencilOpFail(STENCIL_OP_MODE mode) { SetRenderState(D3DStencilOperationModeTable[mode], DeviceState.StencilOpFail); }
    FABLE_FORCEINLINE void SetStencilOpZFail(STENCIL_OP_MODE mode) { SetRenderState(D3DStencilOperationModeTable[mode], DeviceState.StencilOpZFail); }
#else
    void SetStencilOpFail(STENCIL_OP_MODE);
    void SetStencilOpZFail(STENCIL_OP_MODE);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
    // Opt-in (chunk 892, row 0x00BF01E0): ?SetStencilOpPass@CRenderStateManager@@QAEXW4STENCIL_OP_MODE@@@Z has no out-of-line copy
    // in retail; 0x00BF01E0 expands it into SetRenderState on StencilOpPass (+0x3AC) through D3DStencilOperationModeTable 0x01396F38
    // ({1..8} = D3DSTENCILOP_KEEP .. DECR; [STENCIL_OP_MODE_REPLACE] = 0x01396F40).
    FABLE_FORCEINLINE void SetStencilOpPass(STENCIL_OP_MODE mode) { SetRenderState(D3DStencilOperationModeTable[mode], DeviceState.StencilOpPass); }
#else
    void SetStencilOpPass(STENCIL_OP_MODE);
#endif
#else
    void SetStencilEnable(bool);
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_DISPLACEMENT_INLINE
    // Retail opt-in (row 0x00B87870): ?SetStencilOpFail / ?SetStencilOpZFail@CRenderStateManager@@QAEXW4STENCIL_OP_MODE@@@Z have no retail copy
    // (FableWin debug 0x02DBB250 / 0x02DBB290); expanded at 0x00B87C5C / 0x00B87CC8.
    FABLE_FORCEINLINE void SetStencilOpFail(STENCIL_OP_MODE mode) { SetRenderState(D3DStencilOperationModeTable[mode], DeviceState.StencilOpFail); }
    FABLE_FORCEINLINE void SetStencilOpZFail(STENCIL_OP_MODE mode) { SetRenderState(D3DStencilOperationModeTable[mode], DeviceState.StencilOpZFail); }
#else
    void SetStencilOpFail(STENCIL_OP_MODE);
    void SetStencilOpZFail(STENCIL_OP_MODE);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
    // Opt-in (chunk 892, row 0x00BF01E0): ?SetStencilOpPass@CRenderStateManager@@QAEXW4STENCIL_OP_MODE@@@Z has no out-of-line copy
    // in retail; 0x00BF01E0 expands it into SetRenderState on StencilOpPass (+0x3AC) through D3DStencilOperationModeTable 0x01396F38
    // ({1..8} = D3DSTENCILOP_KEEP .. DECR; [STENCIL_OP_MODE_REPLACE] = 0x01396F40).
    FABLE_FORCEINLINE void SetStencilOpPass(STENCIL_OP_MODE mode) { SetRenderState(D3DStencilOperationModeTable[mode], DeviceState.StencilOpPass); }
#else
    void SetStencilOpPass(STENCIL_OP_MODE);
#endif
    void SetStencilFunc(STENCIL_FUNC);
    void SetStencilRef(unsigned long);
    void SetStencilMask(unsigned long);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
    // Opt-in (chunk 892, row 0x00BF01E0): ?SetStencilWriteMask@CRenderStateManager@@QAEXK@Z has no out-of-line copy in retail; the
    // row expands it into SetRenderState on StencilWriteMask (+0x3FC) with the value as given.
    FABLE_FORCEINLINE void SetStencilWriteMask(unsigned long mask) { SetRenderState(mask, DeviceState.StencilWriteMask); }
#else
    void SetStencilWriteMask(unsigned long);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETDEPTHOFFSET_INLINE
    // NF45 opt-in (row 0x00B4F510 CEngineShadowRenderer::PreLayerRender): Ego_r.pdb / FableWin.pdb ?SetDepthOffset@CRenderStateManager@@QAEXM@Z
    // expanded in place: SetRenderState on DepthOffset (+0x348, core +0x2B60) with the float's bits, as SetFogStart / SetTextureMipmapLODBias.
    FABLE_FORCEINLINE void SetDepthOffset(float offset) { SetRenderState(*(unsigned long*)&offset, DeviceState.DepthOffset); }
#else
    void SetDepthOffset(float);
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETSLOPESCALEDDEPTHOFFSET_INLINE
    // NF45 opt-in (row 0x00B4F510): ?SetSlopeScaledDepthOffset@CRenderStateManager@@QAEXM@Z expanded in place: SetRenderState on
    // DepthOffsetSlope (+0x35C, core +0x2B74) with the float's bits.
    FABLE_FORCEINLINE void SetSlopeScaledDepthOffset(float offset) { SetRenderState(*(unsigned long*)&offset, DeviceState.DepthOffsetSlope); }
#else
    void SetSlopeScaledDepthOffset(float);
#endif
    void SetSoftwareVertexProcessing(bool);
    void SetShadowFunc(SHADOW_FUNC);
    void SetSolidOffsetEnable(bool);
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_ISSOFTWAREPROCESSINGENABLED_INLINE
    // NF151 opt-in (row 0x00988020 CShaderRenderManager::ApplyVertexShader): FableWin.pdb ?IsSoftwareProcessingEnabled@CRenderStateManager@@QAE_NXZ
    // (0x03031E10, inline; no Ego_r.pdb or Fable.exe copy) expanded in place: the SoftwareVertexProcessing state's current value
    // (core +0x2908 = DeviceState +0x2818 + 0xF0, CStateInfo::CurrentState) tested non-zero (`mov edx,[ecx+2908h] ; test edx,edx ; setne dl`,
    // 0x00988042). Body only, no layout change.
    bool IsSoftwareProcessingEnabled() { return DeviceState.SoftwareVertexProcessing.CurrentState != 0; }
#else
    bool IsSoftwareProcessingEnabled();
#endif
    void SetStippleEnable(bool);
    void SetStipplePattern(unsigned long *);
    void SetMultiSampleMode(MULTI_SAMPLE_MODE);
    void SetMultiSampleModeRenderTarget(MULTI_SAMPLE_MODE);
    void SetTextureColourSign(long,TEXTURE_COLOUR_SIGN);
    void SetBlendColour(unsigned long);

private:
    // The engine-enum -> D3D value tables the enum setters index (.data), private statics (?<Name>@CRenderStateManager@@0PAKA).
    static unsigned long D3DTextureUVModeTable[4];                       // 0x01396DC8 {1..4} = D3DTADDRESS_WRAP, MIRROR, CLAMP, BORDER
    static unsigned long D3DTextureFilterModeTable[3];                   // 0x01396E58
    static unsigned long D3DTextureMipMapModeTable[3];                   // 0x01396E64
    static unsigned long D3DTextureOperationModeTable[24];                // 0x01396E70 {1..24} = D3DTOP_DISABLE .. DOTPRODUCT3
    static unsigned long D3DTextureArgumentModeTable[20];                 // 0x01396EE8 {1, 0, 2, 3, 4, 0x11..} = D3DTA_CURRENT, DIFFUSE, TEXTURE ..
    static unsigned long D3DStencilOperationModeTable[8];                // 0x01396F38 {1..8} = D3DSTENCILOP_KEEP .. DECR (chunk 892)
    static unsigned long D3DPolyShadeModeTable[2];                       // 0x01396F9C
    static unsigned long D3DPolyFillModeTable[3];                        // 0x01396FA4
    static unsigned long D3DPolyCullModeTable[3];                        // 0x01396FB0 {3, 2, 1} = D3DCULL_CCW, CW, NONE
    static unsigned long D3DAlphaBlendModeTable[13];                     // 0x01396F68 {1..13} = D3DBLEND_ZERO .. BOTHINVSRCALPHA
    static unsigned long D3DAlphaFuncModeTable[8];                       // 0x01396DD8 {1..8} = D3DCMP_NEVER .. ALWAYS (723: D3DAlphaTestFuncTable)
    static unsigned long D3DZBufferFuncModeTable[8];                     // 0x01396DF8
    static unsigned long D3DStencilFuncModeTable[8];                     // 0x01396E18 {1..8} = D3DCMP_NEVER .. ALWAYS (chunk 792)
    static unsigned long D3DVertexBlendModeTable[4];
    static unsigned long D3DShadowFuncModeTable[8];
    static unsigned long D3DTextureTransformModeTable[10];               // 0x01396FCC {0..4, 0x100..0x104} = D3DTTFF_DISABLE .. COUNT4|PROJECTED
    static unsigned long D3DMaterialColourSourceTable[3];
    static unsigned long D3DFogTableMode[4];
    static unsigned long D3DBlendOpModeTable[5];                         // 0x01396ED0 {1..5} = D3DBLENDOP_ADD .. MAX (723: D3DBlendOpTable)
    static _D3DRENDERSTATETYPE D3DTextureCoordWrapStageTable[8];
    // ?SetRenderState@CRenderStateManager@@AAEXKAAUCStateInfo@1@@Z: skip an unchanged value; otherwise bookmark the old value once per
    // capture block (the state's mask bit), store the new one and queue the state for RealiseRenderState.
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_ORIGINAL_FORMALS_PASS22
// Original donor guard and formal names; outline-only alternative preserves existing profiles.
    FABLE_FORCEINLINE void SetRenderState(unsigned long value, CStateInfo& state_info)
    {
        if (state_info.DesiredState == value) return;
        if ((state_info.BookmarkMask & CurrentBookmarkMask) == 0) {
            state_info.BookmarkMask |= CurrentBookmarkMask;
            StateStack[StateStackSize].State = &state_info;
            StateStack[StateStackSize].Value = state_info.DesiredState;
            ++StateStackSize;
        }
        state_info.DesiredState = value;
        AddStateToUpdateList(state_info);
    }
#else
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_EARLY_RETURN
    FABLE_FORCEINLINE void SetRenderState(unsigned long value, CStateInfo& state_info)
    {
        if (state_info.DesiredState == value) return;
        {
            if ((state_info.BookmarkMask & CurrentBookmarkMask) == 0) {
                state_info.BookmarkMask |= CurrentBookmarkMask;
                StateStack[StateStackSize].State = &state_info;
                StateStack[StateStackSize].Value = state_info.DesiredState;
                ++StateStackSize;
            }
            state_info.DesiredState = value;
            AddStateToUpdateList(state_info);
        } }
#elif defined(FABLE_RETAIL_CRENDERSTATEMANAGER_SETRENDERSTATE_DESIRED)
    // Nested opt-in (chunk 2048, rows 0x00B64FA0 RenderClouds / 0x00B64550 RenderSunFlare / 0x00B65A20 RenderOuterSky): the state's desired
    // value read into a named local for the unchanged test. Code-identical to the default text; the extra named symbol per expansion is
    // what decides the bookmark test / or operand order of the twelve expansions in RenderClouds (the GOTCHAS "lane gap": a c2 record-id
    // tie). FITTED (FableWin.pdb's debug SetRenderState, 213 instructions, carries assert code: its size proves nothing here).
    // + FABLE_RETAIL_CRENDERSTATEMANAGER_SETRENDERSTATE_BOOKMARK (bwf2 row 0x00B5FAB0 CaptureBackBuffer): the state's bookmark mask read
    // into a named local for the bookmark test as well (code-identical; one more named symbol per expansion; FITTED by the count ruler).
    // Retail bytes that need it (with ADDSTATE_DIRTY): row 0x00B5FAB0's loop-top SetAlphaBlendEnable(false) at 0x00B60665
    // mov edi,[eax+0x2814] (CurrentBookmarkMask -> edi) / 0x00B6066B mov edx,[ecx+8] (BookmarkMask -> edx) / test edi,edx; without the
    // two opt-ins VC7.1 swaps the registers (mask -> edx, flags -> edi). No PDB local record: `bookmark_mask` is a made-up name.
    FABLE_FORCEINLINE void SetRenderState(unsigned long value, CStateInfo& state)
    {
        const unsigned long desired_state = state.DesiredState;
        if (desired_state != value) {
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_SETRENDERSTATE_BOOKMARK
            const unsigned long bookmark_mask = state.BookmarkMask;
            if ((bookmark_mask & CurrentBookmarkMask) == 0) {
#else
            if ((state.BookmarkMask & CurrentBookmarkMask) == 0) {
#endif
                state.BookmarkMask |= CurrentBookmarkMask;
                StateStack[StateStackSize].State = &state;
                StateStack[StateStackSize].Value = state.DesiredState;
                ++StateStackSize;
            }
            state.DesiredState = value;
            AddStateToUpdateList(state);
        }
    }
#else
    FABLE_FORCEINLINE void SetRenderState(unsigned long value, CStateInfo& state)
    {
        if (state.DesiredState != value) {
            if ((state.BookmarkMask & CurrentBookmarkMask) == 0) {
                state.BookmarkMask |= CurrentBookmarkMask;
                StateStack[StateStackSize].State = &state;
                StateStack[StateStackSize].Value = state.DesiredState;
                ++StateStackSize;
            }
            state.DesiredState = value;
            AddStateToUpdateList(state);
        }
    }
#endif
#endif
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_ORIGINAL_FORMALS_PASS22
    // Actual FableWin formal name; no fitted local snapshot.
    FABLE_FORCEINLINE void AddStateToUpdateList(CStateInfo& state_info)
    {
        if (!state_info.DirtyListFlag) {
            state_info.DirtyListFlag = true;
            StateUpdateList[StateUpdateListSize] = &state_info;
            ++StateUpdateListSize;
        }
    }
#else
    // ?AddStateToUpdateList@CRenderStateManager@@AAEXAAUCStateInfo@1@@Z
    FABLE_FORCEINLINE void AddStateToUpdateList(CStateInfo& state)
    {
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_ADDSTATE_DIRTY
        // Opt-in (row 0x00B5FAB0 CaptureBackBuffer): the dirty flag read into a named local for the test. Code-identical; one more
        // named symbol per expansion (the record-count tie of the expanded setters, see SETRENDERSTATE_DESIRED). FITTED.
        // Retail bytes that need it: row 0x00B5FAB0 0x00B60665 mov edi,[eax+0x2814] / 0x00B6066B mov edx,[ecx+8] (registers swap
        // without it, see SETRENDERSTATE_BOOKMARK). No PDB local record: `dirty` is a made-up name.
        const bool dirty = state.DirtyListFlag;
        if (!dirty) {
#else
        if (!state.DirtyListFlag) {
#endif
            state.DirtyListFlag = true;
            StateUpdateList[StateUpdateListSize] = &state;
            ++StateUpdateListSize;
        }
    }
#endif
    void SetupRenderStates();
    void SetupRenderState(CStateInfo &,_D3DRENDERSTATETYPE);
    void SetupTextureStageState(CStateInfo &,_D3DTEXTURESTAGESTATETYPE,long);
    void SetupSamplerStageState(CStateInfo &,_D3DSAMPLERSTATETYPE,long);
    void CheckDeviceStateMatchesCache();

    IDirect3DDevice9*  PD3DDevice;                                       // +0x04
    CStateStackElement StateStack[1024];                                 // +0x08
    CStateInfo*        StateUpdateList[256];                             // +0x2008
    CStateInfo*        AllStatesList[256];                               // +0x2408
    long               StateStackSize;                                   // +0x2808
    long               StateUpdateListSize;                              // +0x280c
    long               AllStatesListSize;                                // +0x2810
    unsigned long      CurrentBookmarkMask;                              // +0x2814
    CDeviceState       DeviceState;                                      // +0x2818
    CStateInfo         BookmarkDummyState;                               // +0x3a24
    unsigned long      InitFlags;                                        // +0x3a38
};
#endif

FABLE_STATIC_ASSERT_AT(457, sizeof(CRenderStateManager) == 0x3a3c);
#else // generated flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CRenderStateManager = 0x3a3c.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

struct CStateInfo;
struct IDirect3DDevice9;

#pragma pack(push, 1)
class CRenderStateManager {
public:
#ifdef FABLE_RETAIL_CRENDERSTATEMANAGER_FORCERESEND
    // NF378 add-only opt-in (flattened layout; row 0x00A044E0 and its binder 0x00A07900): Ego_r.pdb / FableWin.pdb
    // ?ForceResendRenderStatesToHardware@CRenderStateManager@@QAEXXZ (public, out of line; the declaration the retail class carries).
    // Declaration only: no layout change.
    void ForceResendRenderStatesToHardware();                            // 0x00A044E0
#endif
    void*             __vftable;                             // +0x00 vptr, or first dword of a flattened base subobject
    IDirect3DDevice9* PD3DDevice;                            // +0x04
    unsigned char     StateStack[0x2000];                    // +0x08 CStateStackElement[1024]
    CStateInfo*       StateUpdateList[256];                  // +0x2008
    CStateInfo*       AllStatesList[256];                    // +0x2408
    long              StateStackSize;                        // +0x2808
    long              StateUpdateListSize;                   // +0x280c
    long              AllStatesListSize;                     // +0x2810
    unsigned long     CurrentBookmarkMask;                   // +0x2814
    unsigned char     DeviceState[0x120c];                   // +0x2818 CDeviceState
    unsigned char     BookmarkDummyState[0x14];              // +0x3a24 CStateInfo
    unsigned long     InitFlags;                             // +0x3a38
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(488, sizeof(CRenderStateManager) == 0x3a3c);
FABLE_STATIC_ASSERT_AT(489, offsetof(CRenderStateManager, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(490, offsetof(CRenderStateManager, PD3DDevice) == 0x4);
FABLE_STATIC_ASSERT_AT(491, offsetof(CRenderStateManager, StateStack) == 0x8);
FABLE_STATIC_ASSERT_AT(492, offsetof(CRenderStateManager, StateUpdateList) == 0x2008);
FABLE_STATIC_ASSERT_AT(493, offsetof(CRenderStateManager, AllStatesList) == 0x2408);
FABLE_STATIC_ASSERT_AT(494, offsetof(CRenderStateManager, StateStackSize) == 0x2808);
FABLE_STATIC_ASSERT_AT(495, offsetof(CRenderStateManager, StateUpdateListSize) == 0x280c);
FABLE_STATIC_ASSERT_AT(496, offsetof(CRenderStateManager, AllStatesListSize) == 0x2810);
FABLE_STATIC_ASSERT_AT(497, offsetof(CRenderStateManager, CurrentBookmarkMask) == 0x2814);
FABLE_STATIC_ASSERT_AT(498, offsetof(CRenderStateManager, DeviceState) == 0x2818);
FABLE_STATIC_ASSERT_AT(499, offsetof(CRenderStateManager, BookmarkDummyState) == 0x3a24);
FABLE_STATIC_ASSERT_AT(500, offsetof(CRenderStateManager, InitFlags) == 0x3a38);

#endif // FABLE_RETAIL_CRENDERSTATEMANAGER
#endif // FABLE_ENGINE_CRENDERSTATEMANAGER_H

#undef FABLE_PASS22_RENDERSTATE_INLINE
