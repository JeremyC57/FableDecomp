// Flags: /O2 /Oy /W3
// Inline-budget: the four texture helpers must be visible for escape analysis.
// Declarations alone give 11384 bytes. Normal inline definitions emit selectable copies.
#define FABLE_RETAIL_ANIMATED_MESH_STATE_PASS33
#define FABLE_RETAIL_C3DMESHMATERIAL_FLAGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_FINDLOCALLIGHTS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_SETUPLOCALLIGHTS
// CEnginePrimitiveManagerAnimatedMeshesBase::RenderMeshPrimitive, retail PC 00BD3070.
// Leaf: ?RenderMeshPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@QAEXAAVCEngineSubPrimitiveAnimatedMesh@@W4ERenderPassType@@@Z
#define FABLE_RETAIL_MIPMAP_ORIGINAL_RADIUS_PASS32
#define FABLE_RETAIL_CMATRIX3X4_PARTICLE_POINT
#define FABLE_RETAIL_ANIMATED_RENDER_MODE_NAMES_PASS32
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_TEXTURE_BINDING
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#ifndef GAME_COMP_DEBUG
#define NDEBUG
#endif
#include <assert.h>
#include "fable_compiler.h"
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_PASS22_ANIMATED_MESH_RENDER
#define FABLE_RETAIL_CENGINESUBPRIMITIVEANIMATEDMESH_ACCESSORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEMESHBASE_ACCESSORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEMESHBASE_PUBLICMEMBERS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_GETTEXTUREDECAL
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETTEXTURE_INLINE
#define FABLE_RETAIL_CMANAGEDTEXTURE_TOUCHTEXTURE_GET
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_SATRGBATEXTURE
#define FABLE_RETAIL_C3DMESHMATERIAL_MAPBANKINDICES
#define FABLE_RETAIL_CGRAPHICINFO_TEXTURETYPE
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CARRAY_INDEX_ASSERT
#include "fable_assert.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/CEnginePrimitiveEnums.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_GETALPHAINCLUDINGDISTANCEFADE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_GETALPHAINCLUDINGDISTANCEFADE_FORCEINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERANIMATEDMESHESBASE_HELPERS_FORCEINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_GETTEXTUREDECAL_FORCEINLINE
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STATICBLOCKS_ORIGINAL_ACCESSORS
#define FABLE_RETAIL_C3DPRIMITIVE2_RENDER
#define FABLE_RETAIL_C3DPRIMITIVE2_ISDP3BUMP
#define FABLE_RETAIL_C3DPRIMITIVE2_VERTEXBUFFER
#define FABLE_RETAIL_C3DPRIMITIVE2_INDEXBUFFER
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CRGBCOLOUR_SETCHANNEL
#define FABLE_RETAIL_C3DPRIMITIVE2_GETVERTEXBUFFER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGEROCCLUSIONBASE_OCCLUSIONTEST
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP_FORCEINLINE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ANIMATEDMESH
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERANIMATEDMESHESBASE_HELPERS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ACCESSORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_ACCESSORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_ALPHABLENDSTATES
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_ANIMATEDMESH
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_GETMIPMAPSIZEMULTIPLIER_INLINE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_ALPHAMASKTEXTUREMODE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_OUTLINESTENCIL
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_SETTEXTUREFACTOR
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_APPLYPIXELSHADER_FORCEINLINE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_GETCURRENT2DALPHAMASKINFO_FORCEINLINE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_ALPHAMASKTEXTUREMODE_FORCEINLINE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_ALPHABLENDSTATES_FORCEINLINE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_SILHOUETTES
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_SHADERS
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_ALPHAMASK
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SPOTLIGHT
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_PEEKGLOBALSHADOWMODE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_FADEDSHADOW_MODE_CHECK
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SPOTLIGHT_REFLECTION
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_SETTERS_ALPHAFLOAT
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_OCCLUSIONTEST
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW
#define FABLE_RETAIL_CENGINESCREENEFFECTOUTLINEGLOW_DEPTHTRANSFORM
#define FABLE_RETAIL_CENGINEMESHEFFECT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT
#define FABLE_RETAIL_CGRAPHICINFO_GETWIDTH
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ISALPHA
#define FABLE_RETAIL_CGRAPHICINFO_GETTRANSPARENCYTYPE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CTOR_FORCEINLINE
#define FABLE_RETAIL_GFGETTOPBITINBYTE
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_C3DVECTOR_INITIALISE_SUB
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_GETASINT
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_CRGBFLOATCOLOUR_CTOR4_INITIALISE
#define FABLE_RETAIL_CRGBFLOATCOLOUR_INITIALISE_CTOR
#define FABLE_RETAIL_C4DVECTOR_INITIALISEFROMCOLOUR
#define FABLE_RETAIL_C3DMESHINFO_PEEKTEXTUREBANK_MEMBER
#define FABLE_RETAIL_C3DMESHMATERIAL_GETDECALID
#define FABLE_RETAIL_CRGBFLOATCOLOUR_GETCHANNEL
#define FABLE_RETAIL_CRENDERSTATEMANAGER
#define FABLE_RETAIL_CRENDERSTATEMANAGER_SETTEXTUREFACTOR_INLINE
#define FABLE_RETAIL_CRENDERSTATEMANAGER_COLOURWRITE4
#define FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
#define FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRENDERMANAGERCORE_FLUSHRENDER_FORCEINLINE
#define FABLE_RETAIL_CSHADERRENDERMANAGER_PSCONST_INDEX
#define FABLE_RETAIL_CSHADERRENDERMANAGER_ENABLED_INLINE
#define FABLE_RETAIL_CSHADERRENDERMANAGER_SELECTVERTEXBUFFER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_ZERORGBATEXTURE
#include "engine/CMatrix3x4.h"
#include "engine/C3DVector.h"
#include "engine/C4DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CRGBFloatColour.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/CEnginePrimitiveRenderUtil.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineInternalPrimitiveOcclusionBase.h"
#include "engine/CEngineInternalPrimitiveMeshBase.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
#include "engine/CEngineSubPrimitiveAnimatedMesh.h"
#include "engine/CEnginePrimitiveManagerOcclusionBase.h"
#include "engine/CEnginePrimitiveManagerMeshBase.h"
#include "engine/CEnginePrimitiveManagerAnimatedMeshesBase.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/CEnginePrimitiveTypeInfo.h"
#include "engine/CEnginePrimitive2DViewportManager.h"
#include "engine/C2DAlphaMaskInfo.h"
#include "engine/CGraphicInfo.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/C3DMeshMaterial.h"
#include "engine/C3DPrimitive2.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CEngineMeshEffect.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineShadowRenderer.h"
#include "engine/CEngineOcclusionManager.h"
#include "engine/CEngineScreenEffectOutlineGlow.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/GFFloatToLongFloor.h"
#include "engine/GFFastFloatToLong.h"
#include "engine/GFLimit.h"
#include "engine/GFGetNextPowerOfTwo.h"
#include "engine/CEnginePrimitiveRenderer.h"

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80
namespace NEngineInternal {
extern CRenderManager* GPRenderManager;                                  // 0x01436E18
extern CEngineResourceManager* GPResourceManager;                        // 0x01436E98
extern CEngineOcclusionManager* GPOcclusionManager;                      // 0x01436E5C
extern CEnginePrimitiveRendererSharedData* GPPrimitiveRendererSharedData; // 0x01436E78
extern CEngineLightingManager*             GPLightingManager;             // 0x01436E9C
extern CEngineCamera*                      GPCamera;                      // 0x01436EA0
extern CEngineShadowRenderer*              GPShadowRenderer;              // 0x01436E60
extern CEngineScreenEffectOutlineGlow*     GPScreenEffectOutlineGlow;     // 0x01436E3C
}
extern const float DELTA_NOTIONAL_ZERO;                                    // 0x0129BA3C

namespace {
// Descriptive: local conversion for the expanded SetTextureFactor. There is no retail entry for this helper.
// Inline-budget: plain inline loses nine leaf fields and changes the body size to 11160.
FABLE_FORCEINLINE CRGBColour PackTextureFactor(const CRGBFloatColour& colour)
{
    unsigned char r = (unsigned char)(colour.R * 255.0f);
    unsigned char g = (unsigned char)(colour.G * 255.0f);
    unsigned char b = (unsigned char)(colour.B * 255.0f);
    CRGBColour packed(r, g, b);
    packed.A = (unsigned char)(colour.A * 255.0f);
    return packed;
}
}

// Inline-budget: the fixed function path converts the three channels before alpha.
// Avoid emitting a noncanonical copy of CRGBFloatColour::GetRGBColour in this unit.
FABLE_FORCEINLINE void FABLE_FASTCALL CEnginePrimitiveRenderUtil::SetTextureFactor(const CRGBFloatColour& colour)
{
    if (NEngineInternal::GPShaderRenderManager->GetPixelShadersEnabled())
        NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(2, C4DVector(colour.R, colour.G, colour.B, colour.A));
    else {
        NEngineInternal::GPRenderManager->SetTextureFactor(PackTextureFactor(colour).IntValue);
    }
}

inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseOnly() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseOnly; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseColourTextureDiffuseAlpha() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseColourTextureDiffuseAlpha; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderOutlineSmoothFill() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFill; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderOutlineSmoothFillAlpha() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFillAlpha; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderOutlineSmoothFillDP3() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFillDP3; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderOutlineSmoothFillDP3Alpha() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFillDP3Alpha; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuse() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuse; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseFog() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFog; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseEnvFog() { return NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseEnvFog; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseFogShadow() { return *NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFogShadow; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseFogShadowOutputFactor() { return *NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFogShadowOutputFactor; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseEnvFogShadow() { return *NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseEnvFogShadow; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseDP3BumpFogShadow() { return *NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseDP3BumpFogShadow; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShaderDiffuseDP3BumpFogShadowOutputFactor() { return *NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseDP3BumpFogShadowOutputFactor; }
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShader2DDiffuse(EEnginePrimitiveBlendMode mode)
{
    if (mode == ENGINE_PRIMITIVE_BLEND_ADDITIVE || mode == ENGINE_PRIMITIVE_BLEND_ADDSMOOTH)
        return NEngineInternal::GPPrimitiveRendererSharedData->PixelShader2DDiffuseAdditiveAlpha;
    return NEngineInternal::GPPrimitiveRendererSharedData->PixelShader2DDiffuse;
}
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShader2DDiffuseEnv(EEnginePrimitiveBlendMode mode)
{
    if (mode == ENGINE_PRIMITIVE_BLEND_ADDITIVE || mode == ENGINE_PRIMITIVE_BLEND_ADDSMOOTH)
        return NEngineInternal::GPPrimitiveRendererSharedData->PixelShader2DDiffuseEnvAdditiveAlpha;
    return NEngineInternal::GPPrimitiveRendererSharedData->PixelShader2DDiffuseEnv;
}
inline const CPixelShader& __fastcall CEnginePrimitiveRenderUtil::GetPixelShader2DDiffuseDP3Bump(EEnginePrimitiveBlendMode mode)
{
    if (mode == ENGINE_PRIMITIVE_BLEND_ADDITIVE || mode == ENGINE_PRIMITIVE_BLEND_ADDSMOOTH)
        return NEngineInternal::GPPrimitiveRendererSharedData->PixelShader2DDiffuseDP3BumpAdditiveAlpha;
    return NEngineInternal::GPPrimitiveRendererSharedData->PixelShader2DDiffuseDP3Bump;
}
inline void __fastcall CEnginePrimitiveRenderUtil::SetWorldTransform(const CMatrix3x4& transform)
{
    if (NEngineInternal::GPShaderRenderManager->IsFixedFunctionVertexMode())
        NEngineInternal::GPRenderManager->SetWorldTransform(transform);
    else
        NEngineInternal::GPShaderRenderManager->SetWorldTransform(transform);
}
inline const CMatrix3x4& CEngineSubPrimitiveAnimatedMesh::PeekObjectTransform() const { return PeekParent()->PeekRenderInfo()->ObjectTransform; }
inline void CEnginePrimitiveManagerAnimatedMeshesBase::RenderPrimitiveBlocks(C3DPrimitive2& primitive, const CMatrix4x4* bone_transforms)
{
    RenderPrimitiveBlocksIndexBuffer(primitive, bone_transforms);
}
inline const CTexture* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetDiffuseTexture(const C3DMeshMaterial* material,
    CVectorMap<long,CCompositeSurfaceInfo,CKeyPairCompareLess<long,CCompositeSurfaceInfo> >* composite_surfaces,
    unsigned long mipmap_level,bool& failed,const CGraphicDataBank* graphic_bank,const bool block_on_load)
{
    long graphic_index=material->GetDiffuseMapBankIndex();
    if(graphic_index==0) return graphic_bank->GetBlankTexture(CGraphicDataBank::TEXTURE_TYPE_OPAQUE);
    if(composite_surfaces) {
        const CTexture* texture=GetComposedTexture(graphic_index,*composite_surfaces,mipmap_level,false,graphic_bank);
        if(texture) return texture;
    }
    const CGraphicInfoFrame* frame_info=graphic_bank->PeekGraphicInfoFrame(graphic_index,0);
    unsigned long get_flags=0;
    if(NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad() || block_on_load) get_flags=17;
    if(frame_info) {
        const CTexture* texture;
        if(frame_info->GetTexture(&texture,mipmap_level,get_flags)) return texture;
    }
    failed=true;
    return 0;
}
inline const CTexture* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetBumpTexture(const C3DMeshMaterial* material,
    CVectorMap<long,CCompositeSurfaceInfo,CKeyPairCompareLess<long,CCompositeSurfaceInfo> >* composite_surfaces,
    unsigned long mipmap_level,bool& failed,const CGraphicDataBank* graphic_bank,const bool block_on_load)
{
    long graphic_index=material->GetBumpMapBankIndex();
    if(graphic_index==0) return graphic_bank->GetBlankTexture(CGraphicDataBank::TEXTURE_TYPE_BUMP);
    if(composite_surfaces) {
        const CTexture* texture=GetComposedTexture(graphic_index,*composite_surfaces,mipmap_level,true,graphic_bank);
        if(texture) return texture;
    }
    const CGraphicInfoFrame* frame_info=graphic_bank->PeekGraphicInfoFrame(graphic_index,0);
    unsigned long get_flags=0;
    if(NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad() || block_on_load) get_flags=17;
    const CTexture* texture;
    if(frame_info->GetTexture(&texture,mipmap_level,get_flags)) return texture;
    return frame_info->GetBlankTexture();
}

inline const CTexture* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetReflectionTexture(const C3DMeshMaterial* material, unsigned long mipmap_level, bool& used_blank,
    const CGraphicDataBank* bank, bool block_on_load)
{
    long graphic_index=material->GetReflectionMapBankIndex();
    if(graphic_index==0) return bank->GetBlankTexture(CGraphicDataBank::TEXTURE_TYPE_OPAQUE);
    const CGraphicInfoFrame* frame_info=bank->PeekGraphicInfoFrame(graphic_index,0);
    unsigned long get_flags=0;
    if(NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad() || block_on_load) get_flags=1;
    const CTexture* texture;
    if(frame_info->GetTexture(&texture,mipmap_level,get_flags)) return texture;
    return frame_info->GetBlankTexture();
}
inline const CTexture* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::Get2DAlphaMaskTexture(unsigned long bank_index, unsigned long mipmap, bool& preloading,
    const CGraphicDataBank* bank, bool force)
{
    if(bank_index==0) return NEngineInternal::GPResourceManager->GetSatRGBATexture();
    const CGraphicInfoFrame* frame_info=bank->PeekGraphicInfoFrame(bank_index,0);
    unsigned long get_flags=(NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad() || force) ? 0x11 : 0;
    const CTexture* texture;
    if(frame_info->GetTexture(&texture,mipmap,get_flags)) return texture;
    return NEngineInternal::GPResourceManager->GetSatRGBATexture();
}
#ifdef GAME_COMP_DEBUG
inline bool FABLE_FASTCALL CEnginePrimitiveRenderUtil::GetShowPreloadColours()
{
    return NEngineInternal::GPPrimitiveRendererSharedData->ShowPreloadColours;
}
#endif
inline void FABLE_FASTCALL CEnginePrimitiveRenderUtil::FailIfXbox() { }

inline CEngineCamera& FABLE_FASTCALL CEnginePrimitiveRenderUtil::GetCurrentCamera()
{
    return *NEngineInternal::GPCamera;
}
inline void FABLE_FASTCALL CEnginePrimitiveRenderUtil::SetupLocalLights(const CEngineLocalLightArray& lights)
{
    NEngineInternal::GPLightingManager->SetupShaderPointLights(lights);
}

void CEnginePrimitiveManagerAnimatedMeshesBase::RenderMeshPrimitive(CEngineSubPrimitiveAnimatedMesh& subprim, ERenderPassType render_pass)
{
    CRenderStateScopedCaptureBlock capture_block;
    NEngineInternal::GPRenderManager->SetSpecularEnable(true);
    NEngineInternal::GPRenderManager->SetFogEnable(true);
    CEngineInternalPrimitiveAnimatedMesh* parent_prim = subprim.GetParent();
    const C3DMesh2& mesh = subprim.GetParent()->PeekMesh();
    unsigned long lod = parent_prim->GetLOD();
    C3DPrimitive2* mesh_prim = subprim.MeshPrimitive;
    unsigned long material_index = mesh_prim->GetMaterialIndex();
    const C3DMeshMaterial* material = mesh.GetMaterial(material_index);
    CVectorMap<long,CCompositeSurfaceInfo,CKeyPairCompareLess<long,CCompositeSurfaceInfo> >* composite_surfaces = 0;
    CEngineTextureDecal* texture_decal = 0;
    CEngineInternalPrimitiveMorphInfo* morph_info = parent_prim->GetMorphInfo();
    if (morph_info) {
        composite_surfaces = &morph_info->CompositeSurfaces;
        texture_decal = morph_info->GetTextureDecal(material->GetDiffuseMapBankIndex(), material->GetDecalID());
    }
    const CGraphicDataBank* graphic_bank = parent_prim->MeshInfo->PeekTextureBank();
    const CTexture* textures[4];
    unsigned long no_textures = 0;
    unsigned long mipmap_level = CEnginePrimitiveManagerMeshBase::GetAppropriateMipmap(GetCurrentCamera().PeekCameraPos(), subprim.PeekObjectTransform(),
                                                                                       *mesh_prim, subprim.GetScale(), material, graphic_bank);
    bool failed = false;
    bool enable_sphere_mapping = false;
    const bool block_on_load = (parent_prim->EnginePrimitiveFlags & 0x80) != 0;
    unsigned long render_flags = subprim.PeekRenderFlags();
    SetupAlphaBlendingStatesFromRenderFlags(render_flags, render_pass, subprim.PeekAlpha(), subprim.PeekParent()->AlphaRef);
    if (render_flags & 0x80)
        SetupStencilMask(parent_prim->MeshEffect.Get(), render_flags, render_pass);
    CRGBColour tint = parent_prim->TintColour;
#ifdef GAME_COMP_DEBUG
    if (GetShowPreloadColours()) {
        tint = parent_prim->PreloadStat == 0 ? CRGBColour(255, 0, 0) :
               parent_prim->PreloadStat == 2 ? CRGBColour(255, 255, 0) :
               parent_prim->PreloadStat == 3 ? CRGBColour(0, 128, 255) : tint;
    }
#endif
    bool needs_colour_output_factor = (tint.GetAsInt() & 0xffffff) != 0xffffff;
    if (texture_decal)
        needs_colour_output_factor = true;
    bool abort_render = false;
    if (render_pass == RENDER_PASS_COMBINED) {
        NEngineInternal::GPLightingManager->SetCurrentEnvironmentThemeChannel(parent_prim->ThemeChannelDesc);
        const CEngineLocalLightArray& lights = subprim.PeekParent()->PeekLights();
        switch (subprim.GetRenderMode()) {
        case RENDER_MODE_TEXTURE:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 1;
            ApplyPalSkinVertexShader(lights.LightCount, 0);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuse);
            break;
        case RENDER_MODE_TEXTURE_SPOT_LIGHT:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 1;
            ApplyPalSkinVertexShaderSpotLight(lights.LightCount);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuse);
            NEngineInternal::GPLightingManager->SetupShaderSpotLight();
            FailIfXbox();
            break;
        case RENDER_MODE_TEXTURE_FOG:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 1;
            ApplyPalSkinVertexShader(lights.LightCount, 0);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFog);
            NEngineInternal::GPLightingManager->SetEnableFadedShadowFactor(true);
            break;
        case RENDER_MODE_TEXTURE_DISABLED_BUMP_FOG:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 1;
            ApplyPalSkinVertexShader(lights.LightCount, 0);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFog);
            NEngineInternal::GPLightingManager->SetEnableFadedShadowFactor(true);
            break;
        case RENDER_MODE_TEXTURE_ENV:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            textures[1] = NEngineInternal::GPResourceManager->GetZeroRGBATexture();
            textures[2] = GetReflectionTexture(material, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 3;
            enable_sphere_mapping = true;
            ApplyPalSkinVertexShaderEnv(lights.LightCount);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseEnvFog);
            NEngineInternal::GPLightingManager->SetEnableFadedShadowFactor(true);
            FailIfXbox();
            break;
        case RENDER_MODE_TEXTURE_ENV_FOG:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            textures[1] = GetReflectionTexture(material, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 2;
            {
                const CRGBFloatColour& env_factor = NEngineInternal::GPLightingManager->ThemeChannels[NEngineInternal::GPLightingManager->CurrentThemeChannel.ChannelIndex0].ReflectionColour;
                NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(0, C4DVector(env_factor));
            }
            enable_sphere_mapping = true;
            ApplyPalSkinVertexShaderEnv(lights.LightCount);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseEnvFog);
            NEngineInternal::GPLightingManager->SetEnableFadedShadowFactor(true);
            break;
        case RENDER_MODE_TEXTURE_FOG_SHADOW:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 1;
            ApplyPalSkinVertexShaderShadow(lights.LightCount, 0);
            if (needs_colour_output_factor)
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFogShadowOutputFactor);
            else
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFogShadow);
            NEngineInternal::GPShadowRenderer->SetupShadowFuncRenderStates(1, parent_prim->PeekRenderInfo()->ObjectTransform,
                                                                 CEngineShadowRenderer::CColorBufferDepthPackParameters(4, 5, 0));
            break;
        case RENDER_MODE_TEXTURE_ENV_FOG_SHADOW:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            textures[1] = GetReflectionTexture(material, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 2;
            {
                const CRGBFloatColour& env_factor = NEngineInternal::GPLightingManager->ThemeChannels[NEngineInternal::GPLightingManager->CurrentThemeChannel.ChannelIndex0].ReflectionColour;
                NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(0, C4DVector(env_factor));
            }
            enable_sphere_mapping = true;
            ApplyPalSkinVertexShaderEnvShadow(lights.LightCount);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseEnvFogShadow);
            NEngineInternal::GPShadowRenderer->SetupShadowFuncRenderStates(2, parent_prim->PeekRenderInfo()->ObjectTransform,
                                                                 CEngineShadowRenderer::CColorBufferDepthPackParameters(4, 5, 0));
            break;
        case RENDER_MODE_TEXTURE_DP3_BUMP_FOG_SHADOW:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            textures[1] = GetBumpTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 2;
            ApplyPalSkinVertexShaderDP3BumpShadow(lights.LightCount);
            if (needs_colour_output_factor)
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseDP3BumpFogShadowOutputFactor);
            else
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseDP3BumpFogShadow);
            NEngineInternal::GPShadowRenderer->SetupShadowFuncRenderStates(3, parent_prim->PeekRenderInfo()->ObjectTransform,
                                                                 CEngineShadowRenderer::CColorBufferDepthPackParameters(4, 5, 0));
            break;
        case RENDER_MODE_TEXTURE_FOG_SPOT_SHADOW:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 1;
            ApplyPalSkinVertexShaderSpotShadow(lights.LightCount, 0);
            if (needs_colour_output_factor)
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFogShadowOutputFactor);
            else
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFogShadow);
            NEngineInternal::GPShadowRenderer->SetupShadowFuncRenderStates(1, parent_prim->PeekRenderInfo()->ObjectTransform,
                                                                 CEngineShadowRenderer::CColorBufferDepthPackParameters(4, 5, 0));
            NEngineInternal::GPLightingManager->SetupShaderSpotLight(parent_prim->PeekRenderInfo()->ObjectTransform);
            break;
        case RENDER_MODE_TEXTURE_ENV_FOG_SPOT_SHADOW:
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            textures[1] = GetReflectionTexture(material, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 2;
            {
                const CRGBFloatColour& env_factor = NEngineInternal::GPLightingManager->ThemeChannels[NEngineInternal::GPLightingManager->CurrentThemeChannel.ChannelIndex0].ReflectionColour;
                NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(0, C4DVector(env_factor));
            }
            enable_sphere_mapping = true;
            ApplyPalSkinVertexShaderEnvSpotShadow(lights.LightCount);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(*NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseEnvFogShadow);
            NEngineInternal::GPShadowRenderer->SetupShadowFuncRenderStates(2, parent_prim->PeekRenderInfo()->ObjectTransform,
                                                                 CEngineShadowRenderer::CColorBufferDepthPackParameters(4, 5, 0));
            NEngineInternal::GPLightingManager->SetupShaderSpotLight(parent_prim->PeekRenderInfo()->ObjectTransform);
            break;
        case RENDER_MODE_UNTEXTURED:
            ApplyPalSkinVertexShader(0, 0);
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseOnly);
            break;
        case RENDER_MODE_2D_TEXTURE: {
            const C2DAlphaMaskInfo* alpha_mask_info = GetCurrent2DAlphaMaskInfo();
            textures[0] = GetDiffuseTexture(material, composite_surfaces, 0, failed, graphic_bank, block_on_load);
            textures[1] = Get2DAlphaMaskTexture(alpha_mask_info->AlphaMaskBankIndex, 0, failed, alpha_mask_info->AlphaMaskBank, block_on_load);
            no_textures = 2;
            Set2DAlphaMaskTextureMode(1, alpha_mask_info->MaskObjectsOutsideAlphaMask, alpha_mask_info->FilterMask);
            Apply2DPalSkinVertexShader();
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(GetPixelShader2DDiffuse(ENGINE_PRIMITIVE_BLEND_SOLID));
            NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, C3DVector(alpha_mask_info->AlphaMaskPositionFactors.X, alpha_mask_info->AlphaMaskPositionFactors.Y, alpha_mask_info->AlphaMaskPositionFactors.Z), alpha_mask_info->AlphaMaskPositionFactors.W);
            SetTextureFactor(CRGBFloatColour(1.0f, 1.0f, 1.0f, subprim.GetAlphaAsFloat()));
            NEngineInternal::GPRenderManager->SetFogEnable(false);
            break;
        }
        case RENDER_MODE_2D_TEXTURE_ENV: {
            const C2DAlphaMaskInfo* alpha_mask_info = GetCurrent2DAlphaMaskInfo();
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, block_on_load);
            textures[1] = Get2DAlphaMaskTexture(alpha_mask_info->AlphaMaskBankIndex, 0, failed, alpha_mask_info->AlphaMaskBank, block_on_load);
            textures[2] = GetReflectionTexture(material, mipmap_level, failed, graphic_bank, block_on_load);
            no_textures = 3;
            if (!alpha_mask_info->FilterMask) {
                NEngineInternal::GPRenderManager->SetTextureFilterModeMag(1, TEXTURE_FILTER_POINT);
                NEngineInternal::GPRenderManager->SetTextureFilterModeMin(1, TEXTURE_FILTER_POINT);
                NEngineInternal::GPRenderManager->SetTextureMipMapMode(1, TEXTURE_MIPMAP_DISABLE);
            }
            NEngineInternal::GPRenderManager->SetTextureUVModeU(1, TEXTURE_UV_CLAMP);
            NEngineInternal::GPRenderManager->SetTextureUVModeV(1, TEXTURE_UV_CLAMP);
            const CRGBFloatColour& env_factor = NEngineInternal::GPLightingManager->ThemeChannels[NEngineInternal::GPLightingManager->CurrentThemeChannel.ChannelIndex0].ReflectionColour;
            NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(0, C4DVector(env_factor));
            enable_sphere_mapping = true;
            Apply2DPalSkinVertexShaderEnv();
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(GetPixelShader2DDiffuseEnv(ENGINE_PRIMITIVE_BLEND_SOLID));
            NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, C3DVector(alpha_mask_info->AlphaMaskPositionFactors.X, alpha_mask_info->AlphaMaskPositionFactors.Y, alpha_mask_info->AlphaMaskPositionFactors.Z), alpha_mask_info->AlphaMaskPositionFactors.W);
            NEngineInternal::GPRenderManager->SetFogEnable(false);
            break;
        }
        case RENDER_MODE_2D_TEXTURE_DP3_BUMP: {
            const C2DAlphaMaskInfo* alpha_mask_info = GetCurrent2DAlphaMaskInfo();
            textures[0] = GetDiffuseTexture(material, composite_surfaces, 0, failed, graphic_bank, block_on_load);
            textures[1] = GetBumpTexture(material, composite_surfaces, 0, failed, graphic_bank, block_on_load);
            textures[2] = textures[3] = Get2DAlphaMaskTexture(alpha_mask_info->AlphaMaskBankIndex, 0, failed, alpha_mask_info->AlphaMaskBank, block_on_load);
            no_textures = 4;
            Set2DAlphaMaskTextureMode(2, alpha_mask_info->MaskObjectsOutsideAlphaMask, alpha_mask_info->FilterMask);
            Apply2DPalSkinVertexShaderDP3Bump();
            NEngineInternal::GPShaderRenderManager->ApplyPixelShader(GetPixelShader2DDiffuseDP3Bump(ENGINE_PRIMITIVE_BLEND_SOLID));
            NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(0, C3DVector(alpha_mask_info->AlphaMaskPositionFactors.X, alpha_mask_info->AlphaMaskPositionFactors.Y, alpha_mask_info->AlphaMaskPositionFactors.Z), alpha_mask_info->AlphaMaskPositionFactors.W);
            NEngineInternal::GPRenderManager->SetFogEnable(false);
            break;
        }
        default:
            assert(!"Bad render mode!");
            assert(0);
#ifdef _MSC_VER
            __assume(0);
#else
            return;
#endif
        }
        NEngineInternal::GPLightingManager->SetSelfIlluminationAmbient(material->GetSelfIllumination());
        NEngineInternal::GPLightingManager->UpdateGlobalLightingStates();
        SetupLocalLights(lights);
        tint.SetA(subprim.PeekAlpha());
        SetTextureFactor(CRGBFloatColour(tint));
        abort_render = failed;
    } else if (render_pass == RENDER_PASS_Z_WRITE) {
        no_textures = 0;
        if (material->GetDiffuseMapBankIndex() != 0 && graphic_bank->PeekGraphicInfoFrame(material->GetDiffuseMapBankIndex(), 0)->IsAlpha()) {
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, false);
            no_textures = 1;
        }
        ApplyPalSkinVertexShader(0, 0);
        NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseFog);
        abort_render = failed;
        SetTextureFactor(CRGBFloatColour(1.0f, 1.0f, 1.0f, 1.0f));
    } else if (render_pass == RENDER_PASS_OUTLINE_SMOOTH_STENCIL) {
        SetupOutlineSmoothStencilStates(static_cast<const CEngineMeshEffectOutline&>(*parent_prim->MeshEffect), parent_prim->Scale);
        NEngineInternal::GPShaderRenderManager->ApplyVertexShader(mesh_prim->IsDP3Bump() ? VertexShaderPalSkinDP3BumpOutline : VertexShaderPalSkinOutline, true);
        NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseOnly);
    } else if (render_pass == RENDER_PASS_OUTLINE_SMOOTH_ALPHA_STENCIL_MASK) {
        SetupOutlineSmoothAlphaStencilMaskStates(static_cast<const CEngineMeshEffectOutline&>(*parent_prim->MeshEffect));
        no_textures = 0;
        if (material->GetDiffuseMapBankIndex() != 0) {
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, false);
            no_textures = 1;
        }
        NEngineInternal::GPShaderRenderManager->ApplyVertexShader(mesh_prim->IsDP3Bump() ? VertexShaderPalSkinDP3BumpOutline : VertexShaderPalSkinOutline, true);
        NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseColourTextureDiffuseAlpha);
        abort_render = failed;
    } else if (render_pass == RENDER_PASS_OUTLINE_SMOOTH_FILL) {
        no_textures = 0;
        const CEngineMeshEffectOutline& effect = static_cast<const CEngineMeshEffectOutline&>(*parent_prim->MeshEffect);
        NEngineInternal::GPShaderRenderManager->ApplyVertexShader(mesh_prim->IsDP3Bump() ? VertexShaderPalSkinDP3BumpOutlineSmoothFill : VertexShaderPalSkinOutlineSmoothFill, true);
        NEngineInternal::GPScreenEffectOutlineGlow->SetupDepthBufferTransform(parent_prim->PeekRenderInfo()->ObjectTransform);
        long depth_buffer_stage = mesh_prim->IsDP3Bump() ? 2 : 1;
        if (material->GetDiffuseMapBankIndex() != 0 && material->IsTransparent()) {
            textures[0] = GetDiffuseTexture(material, composite_surfaces, mipmap_level, failed, graphic_bank, false);
            no_textures = 1;
            if (mesh_prim->IsDP3Bump())
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFillDP3Alpha);
            else
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFillAlpha);
            SetupOutlineSmoothFillStates(effect, parent_prim->Scale, true, depth_buffer_stage);
            abort_render = failed;
        } else {
            if (mesh_prim->IsDP3Bump())
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFillDP3);
            else
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderOutlineSmoothFill);
            SetupOutlineSmoothFillStates(effect, parent_prim->Scale, false, depth_buffer_stage);
        }
    } else if (render_pass == RENDER_PASS_OUTLINE_STENCIL) {
        SetupOutlineStencilStates(static_cast<const CEngineMeshEffectOutline&>(*parent_prim->MeshEffect), parent_prim->Scale);
        NEngineInternal::GPShaderRenderManager->ApplyVertexShader(mesh_prim->IsDP3Bump() ? VertexShaderPalSkinDP3BumpOutline : VertexShaderPalSkinOutline, true);
        NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseOnly);
    } else if (render_pass == RENDER_PASS_OUTLINE_FILL) {
        SetupOutlineFillStates(static_cast<const CEngineMeshEffectOutline&>(*parent_prim->MeshEffect), parent_prim->Scale);
        NEngineInternal::GPShaderRenderManager->ApplyVertexShader(mesh_prim->IsDP3Bump() ? VertexShaderPalSkinDP3BumpOutline : VertexShaderPalSkinOutline, true);
        NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPPrimitiveRendererSharedData->PixelShaderDiffuseOnly);
    } else {
        assert(!"Unknown render pass");
    }
    if (abort_render) {
        NEngineInternal::GPRenderManager->FlushRender();
        NEngineInternal::GPLightingManager->RestoreDefaultPrimitiveParameters();
        return;
    }
    unsigned long occlusion_handle;
    PrepareOcclusionTest(*parent_prim, render_pass, occlusion_handle);
    if (occlusion_handle != (unsigned long)-1)
        NEngineInternal::GPOcclusionManager->StartOcclusionTest();
    CEnginePrimitiveRenderUtil::SetWorldTransform(subprim.PeekObjectTransform());
    NEngineInternal::GPShaderRenderManager->SelectVertexBuffer(*mesh_prim->GetVertexBuffer());
    unsigned long flags = 0x10b;
    if (enable_sphere_mapping)
        flags = 0x12b;
    NEngineInternal::GPRenderManager->RealiseRenderState();
    NEngineInternal::GPShaderRenderManager->PrepareForRender(flags);
    const CMatrix4x4* bone_transforms = subprim.GetParent()->GetBoneTransformations();
    {
        for (long c_stage = 0; c_stage < no_textures; ++c_stage)
            NEngineInternal::GPRenderManager->AttachTextureToStage(c_stage, textures[c_stage]);
    }
    RenderPrimitiveBlocks(*mesh_prim, bone_transforms);
    if (occlusion_handle != (unsigned long)-1)
        NEngineInternal::GPOcclusionManager->EndOcclusionTest(occlusion_handle);
    if (texture_decal) {
        float distance = parent_prim->PeekRenderInfo()->Distance * TextureOverlayFadeDistandeFactor;
        long prim_alpha = parent_prim->GetAlphaIncludingDistanceFade(distance);
        if (prim_alpha > 0) {
            CArray<const CTexture*> decal_textures;
            if (GetOverlaidTextures(*texture_decal, decal_textures, mipmap_level, graphic_bank)) {
                long no_overlays = texture_decal->OverlaidBlends.size();
                for (long c_overlay = 0; c_overlay < no_overlays; ++c_overlay) {
                    const CCompositeBlendDesc& blend = texture_decal->OverlaidBlends[c_overlay];
                    SetupOverlayAlphaBlendingStates(prim_alpha, blend.DiffuseColour);
                    NEngineInternal::GPRenderManager->AttachTextureToStage(0, decal_textures[c_overlay]);
                    NEngineInternal::GPRenderManager->RealiseRenderState();
                    NEngineInternal::GPShaderRenderManager->PrepareForRender(flags);
                    RenderPrimitiveBlocks(*mesh_prim, bone_transforms);
                }
            }
        }
    }
    {
        for (long c_stage = 0; c_stage < no_textures; ++c_stage)
            NEngineInternal::GPRenderManager->AttachTextureToStage(c_stage, 0);
    }
    NEngineInternal::GPLightingManager->RestoreDefaultPrimitiveParameters();
    NEngineInternal::GPRenderManager->FlushRender();
}
