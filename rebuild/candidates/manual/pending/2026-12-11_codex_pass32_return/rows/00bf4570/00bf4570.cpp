// Leaf: ?RenderForeground@CEngineLandscapePatch@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CSHADOWCLIPVOLUME_ORIGINAL_BOX_TEST_PASS32
// CEngineLandscapePatch::RenderForeground draws the textured foreground meshes and queues their water.
// Ego_r 00A39260 and FableWin 02DFA0A0. The retail extent through the five switch entries is 4880.
// Inferred: initialising current_render_mode before SetAlphaBlendEnable produces retail's mesh and mode
// registers. The editor stores the initial value immediately after this call.
// Inferred: the shader selection arguments use the LightCount member directly. The editor calls GetCount.
// FableWin 02CD32C1..02CD3314 calls GFLimit, subtracts and invokes GetSquaredMagnitude.
// FableWin 02DFB264..02DFB2EC uses GFSqr, both corner accessors and ClipPlanes[i].GetNormal().
// Inline-budget: ClipPatch is an ordinary in-class definition. Its out-of-line pick-any copy matches
// all 140 bytes at 00BF3860 and VC7.1 folds both capture updates when the body is visible.
// Inline-budget: plain inline for the distance and flush bodies emits 4456 bytes. With either
// inlined separately the lengths are 4776 and 4560. The shared opt-in expands both as retail does.
// Retail-asm: 0x00BF4E9D fld, 0x00BF4EA1 fistp (GFFloatToLongNear, engine/GFFloatToLongNear.h).
// Retail-asm: 0x00BF47A6..0x00BF47E0 `movss xmm0,[ecx+8] ; movhps xmm0,[ecx] ; movss xmm1,[ecx+14h] ; movhps xmm1,[ecx+0Ch] ; ... ; shufps xmm2,xmm2,0B0h ; addps xmm2,xmm3 ; shufps xmm2,xmm2,3 ; addss xmm2,xmm3 ; movss [esp+28h],xmm2` -- the inlined C3DBoundingBox::CalcShortestDistanceToPointSquared hand SSE kernel behind GEnableSIMD 0x013D2880 (shared helper GF_SSE_BOX_DISTANCE_SQUARED, engine/C3DBoundingBoxSSE.h; as landed 0x00BF4220 / 0x00BF7DF0 / 0x00B46280).
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX
#define FABLE_RETAIL_CPLANE_ACCESSORS
#define FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_FORCED_SUCCESS_SCOPE_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ORIGINAL_CASTTOBASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_FRONT_PASS22
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_TEXTURE_BINDING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_PASS22_STATE_ORIGINAL_CAPTURE_STORE_SEQUENCE
#define FABLE_RETAIL_PASS22_RESOURCE_ORIGINAL_SPECIAL_MEMBERS
#define FABLE_RETAIL_CGRAPHICFRAMEDATA_ORIGINAL_TEXTURE_GET_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CMATRIX3X4_DATA_UNION
#define FABLE_RETAIL_CRGBFLOATCOLOUR_ORIGINAL_FLOAT_CTORS
#define FABLE_RETAIL_CMATRIX3X4_ENUM_CTOR
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_GETFRAME_POINTER_GUARD_PASS22
#define FABLE_RETAIL_CGRAPHICFRAME_RELEASEDATA
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ORIGINAL_TOUCHFRAME_POINTER_GUARD_PASS22
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CMANAGEDTEXTURE_TOUCHTEXTURE_GET
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_CGRAPHICFRAME_CTOR
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_C4DVECTOR_INITIALISEFROMCOLOUR
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_FOREGROUND_SHADERS
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CSHADOWCLIPVOLUME_CLIPBOUNDINGBOX
#define FABLE_RETAIL_CSHADOWRENDERERSCENEDATA_COPY
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_PEEKSCENEDATA
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SPOTLIGHT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD_DIRECT
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_PEEKPRIMITIVECOLOURS
#define FABLE_RETAIL_CSHADERRENDERMANAGER_GETMAXIMUMLIGHTS
#define FABLE_RETAIL_CSHADERRENDERMANAGER_PSCONST_INDEX
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWFUNC
#define FABLE_RETAIL_CENGINESHADOWRENDERER_SHADOWFUNC_CTOR
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_FORCEINLINE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETUPSHADERSPOTLIGHT_NOARGS
#define FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
#include "fable_compiler.h"
#include "fable_assert.h"
#include "engine/CDataInputStream.h"
#include "engine/CRenderManager.h"
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CScopedShadersEnable.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineShadowRenderer.h"
#include "engine/CShadowRendererSceneData.h"
#include "engine/CShadowClipVolume.h"
#include "engine/CEnginePrimitiveThemeChannelDesc.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicFrame.h"
#include "engine/CMatrix3x4.h"
#include "engine/CRGBFloatColour.h"
#include "engine/C4DVector.h"
#include "engine/C3DVector.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineMap.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/RenderStateEnums.h"
#include "engine/C3DBoundingBoxSSE.h"

namespace NEngineInternal {
    extern CRenderManager* GPRenderManager;                    // 0x01436E18
    extern CShaderRenderManager* GPShaderRenderManager;        // 0x01436E14
    extern CEngineLandscapeRenderer* GPLandscapeRenderer;      // 0x01436EA8
    extern CEngineLightingManager* GPLightingManager;          // 0x01436E9C
    extern CEngineShadowRenderer* GPShadowRenderer;            // 0x01436E60
    extern CEngineCamera* GPCamera;                            // 0x01436EA0
}

enum EForegroundRenderMode {                                   // FableWin.pdb W4EForegroundRenderMode@@ (global)
    FOREGROUND_RENDER_MODE_NULL = 0,
    FOREGROUND_RENDER_MODE_STANDARD = 1,
    FOREGROUND_RENDER_MODE_SPOT_LIGHT = 2,
    FOREGROUND_RENDER_MODE_SHADOWED = 3,
    FOREGROUND_RENDER_MODE_BUMP_SHADOWED = 4,
    FOREGROUND_RENDER_MODE_SPOT_SHADOWED = 5
};

#include "engine/CLandscapeLayerMesh.h"
#include "engine/CEngineLandscapeMap.h"

void CEngineLandscapePatch::RenderForeground()
{
    // FableWin 02DFA0D4 reads this bit directly.
    if (!ForegroundCanDraw)
        return;
    FABLE_RETAIL_ASSERT(TexturesLoaded && ForegroundNeeded);
    CRenderStateScopedCaptureBlock block;
    CScopedShadersEnable enable_shaders(true, true);
    if (!ClipPatch())
        return;
    C3DVector map_world_pos = Map->PeekEngineMap()->PeekWorldPosition();
    CEngineLocalLightArray* light_list = NEngineInternal::GPLightingManager->GetLightsInArea(BoundingBox,
        NEngineInternal::GPShaderRenderManager->GetMaximumLights() - 1, CEnginePrimitiveThemeChannelDesc());
    NEngineInternal::GPLightingManager->SetupShaderPointLights(*light_list);
    NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(4, NEngineInternal::GPLandscapeRenderer->GetSettings().ForegroundFadeTransform);
    CMatrix3x4 world_matt(MATRIX34_INIT_IDENTITY);
    world_matt.SetTranslateOnly(NEngineInternal::GPCamera->PeekCameraPos());
    NEngineInternal::GPShaderRenderManager->SetWorldTransform(world_matt);
    long bump_map_texture_stage = 2;
    EForegroundRenderMode non_bumped_render_mode;
    EForegroundRenderMode bumped_render_mode;
    if (NEngineInternal::GPShadowRenderer->PeekSceneData().RecieverClipVolume.ClipBoundingBox(BoundingBox)) {
        if (NEngineInternal::GPLightingManager->PeekGlobalShadowMode() == 2) {
            NEngineInternal::GPLightingManager->SetupShaderSpotLight();
            bumped_render_mode = FOREGROUND_RENDER_MODE_SPOT_SHADOWED;
            non_bumped_render_mode = FOREGROUND_RENDER_MODE_SPOT_SHADOWED;
        } else {
            non_bumped_render_mode = FOREGROUND_RENDER_MODE_SHADOWED;
            if (NEngineInternal::GPLandscapeRenderer->GetSettings().BumpMappingEnabled)
                bumped_render_mode = FOREGROUND_RENDER_MODE_BUMP_SHADOWED;
            else
                bumped_render_mode = FOREGROUND_RENDER_MODE_SHADOWED;
        }
        bump_map_texture_stage = 3;
        NEngineInternal::GPShadowRenderer->SetupShadowFuncRenderStates(2, CEngineShadowRenderer::CColorBufferDepthPackParameters(4, 7, 5));
    } else {
        non_bumped_render_mode = FOREGROUND_RENDER_MODE_STANDARD;
        bumped_render_mode = FOREGROUND_RENDER_MODE_STANDARD;
        NEngineInternal::GPLightingManager->SetEnableFadedShadowFactor(true);
    }
    NEngineInternal::GPRenderManager->SetTextureUVModeU(bump_map_texture_stage, TEXTURE_UV_WRAP);
    NEngineInternal::GPRenderManager->SetTextureUVModeV(bump_map_texture_stage, TEXTURE_UV_WRAP);
    float uv_localisation_offset_table[5];
    uv_localisation_offset_table[0] = (float)(long)(BoundingBox.PeekMinCoord().X / 8.0f);
    uv_localisation_offset_table[1] = (float)(long)(BoundingBox.PeekMinCoord().Y / 8.0f);
    uv_localisation_offset_table[2] = -uv_localisation_offset_table[0];
    uv_localisation_offset_table[3] = -uv_localisation_offset_table[1];
    uv_localisation_offset_table[4] = (float)(long)(BoundingBox.PeekMinCoord().Z / 8.0f);
    CLandscapeLayerMesh* mesh = LayerMeshList;
    NEngineInternal::GPRenderManager->SetZBufferWriteEnable(false);
    NEngineInternal::GPRenderManager->SetAlphaTestEnable(true);
    NEngineInternal::GPRenderManager->SetAlphaTestFunc(ALPHA_TEST_GREATER);
    NEngineInternal::GPRenderManager->SetAlphaRef(1);
    NEngineInternal::GPRenderManager->SetSourceAlphaBlendMode(ALPHA_BLEND_SRC_ALPHA);
    NEngineInternal::GPRenderManager->SetDestAlphaBlendMode(ALPHA_BLEND_ONE);
    EForegroundRenderMode current_render_mode = FOREGROUND_RENDER_MODE_NULL;
    NEngineInternal::GPRenderManager->SetAlphaBlendEnable(true);
    LANDSCAPE_TEXTURE_MAPPING_DIRECTION current_mapping_dir = (LANDSCAPE_TEXTURE_MAPPING_DIRECTION)-1;
    enum EBaseVectorState { BASE_VECTOR_STATE_NULL, BASE_VECTOR_STATE_TOP, BASE_VECTOR_STATE_SIDE };
    EBaseVectorState current_base_vector_state = BASE_VECTOR_STATE_NULL;
    for (long pass = 0; mesh; pass++) {
        NEngineInternal::GPLightingManager->SetSelfIlluminationAmbient(GFFloatToLongNear(mesh->PeekSelfIllumination() * 100.0f));
        NEngineInternal::GPLightingManager->UpdateGlobalLightingStates();
        CRGBFloatColour main_light_colour = NEngineInternal::GPLightingManager->PeekPrimitiveDiffuseColour();
        EForegroundRenderMode old_render_mode = current_render_mode;
        current_render_mode = mesh->PeekBumpMap() ? bumped_render_mode : non_bumped_render_mode;
        if (current_render_mode != old_render_mode) {
            switch (current_render_mode) {
            case FOREGROUND_RENDER_MODE_SPOT_SHADOWED:
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPLandscapeRenderer->GetForegroundShadowedPixelShader());
                NEngineInternal::GPShaderRenderManager->ApplyVertexShader(
                    NEngineInternal::GPLandscapeRenderer->GetForegroundSpotShadowedVertexShader(light_list->LightCount), false);
                break;
            case FOREGROUND_RENDER_MODE_BUMP_SHADOWED:
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPLandscapeRenderer->GetForegroundBumpShadowedPixelShader());
                NEngineInternal::GPShaderRenderManager->ApplyVertexShader(
                    NEngineInternal::GPLandscapeRenderer->GetForegroundBumpShadowedVertexShader(light_list->LightCount), false);
                NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(5, C4DVector(main_light_colour));
                break;
            case FOREGROUND_RENDER_MODE_SHADOWED:
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPLandscapeRenderer->GetForegroundShadowedPixelShader());
                NEngineInternal::GPShaderRenderManager->ApplyVertexShader(
                    NEngineInternal::GPLandscapeRenderer->GetForegroundShadowedVertexShader(light_list->LightCount), false);
                break;
            case FOREGROUND_RENDER_MODE_STANDARD:
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPLandscapeRenderer->GetForegroundPixelShader());
                NEngineInternal::GPShaderRenderManager->ApplyVertexShader(
                    NEngineInternal::GPLandscapeRenderer->GetForegroundVertexShader(light_list->LightCount), false);
                break;
            case FOREGROUND_RENDER_MODE_SPOT_LIGHT:
                NEngineInternal::GPShaderRenderManager->ApplyPixelShader(NEngineInternal::GPLandscapeRenderer->GetForegroundPixelShader());
                NEngineInternal::GPShaderRenderManager->ApplyVertexShader(
                    NEngineInternal::GPLandscapeRenderer->GetForegroundSpotLightVertexShader(light_list->LightCount), false);
                break;
            default:
                // Retail 0x00BF4F15 `lea eax,[ebp-1] ; jmp [eax*4+0x00BF586C]`: no range check (no cmp/ja), the unreachable default
                // (ruling RN-FIX8-1; as the landed 0x00A75B70 / CPersistContext.h switches).
                FABLE_RETAIL_ASSERT(false);
#ifdef _MSC_VER
                __assume(0);
#elif defined(__GNUC__)
                __builtin_unreachable();
#endif
            }
            NEngineInternal::GPShaderRenderManager->SetPixelShaderConstant(6, C4DVector(NEngineInternal::GPLightingManager->PeekPrimitiveFogColour()));
        }
        if (mesh->PeekMappingDirection() != current_mapping_dir) {
            current_mapping_dir = mesh->PeekMappingDirection();
            NEngineInternal::GPRenderManager->AttachTextureToStage(0, &NEngineInternal::GPLandscapeRenderer->GetForegroundBlendTable(mesh->PeekMappingDirection()));
            long localisation_index_u = MappingDirectionToUVLocalisationTableIndexForU[mesh->PeekMappingDirection()];
            long localisation_index_v = MappingDirectionToUVLocalisationTableIndexForV[mesh->PeekMappingDirection()];
            NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(2, PositionToTextureUVTransformU[mesh->PeekMappingDirection()],
                                                                               uv_localisation_offset_table[localisation_index_u]);
            NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(3, PositionToTextureUVTransformV[mesh->PeekMappingDirection()],
                                                                               uv_localisation_offset_table[localisation_index_v]);
        }
        if (current_render_mode == FOREGROUND_RENDER_MODE_BUMP_SHADOWED) {
            EBaseVectorState new_state = current_mapping_dir ? BASE_VECTOR_STATE_SIDE : BASE_VECTOR_STATE_TOP;
            if (new_state != current_base_vector_state) {
                current_base_vector_state = new_state;
                C3DVector base_v_vector;
                if (new_state == BASE_VECTOR_STATE_TOP)
                    base_v_vector.Initialise(0.0f, 1.0f, 0.0f);
                else
                    base_v_vector.Initialise(0.0f, 0.0f, -1.0f);
                NEngineInternal::GPShaderRenderManager->SetUserVertexShaderConstant(1, base_v_vector, 0.0f);
            }
            long mip = NEngineInternal::GPLandscapeRenderer->GetForgroundTextureLODNeeded(mesh->PeekBumpMapIndex());
            CGraphicFrame bump_graphic;
            if (!mesh->PeekBumpMap()->GetFrame(bump_graphic, mip, 0)) {
                ForegroundCanDraw = false;
                break;
            }
            NEngineInternal::GPRenderManager->AttachTextureToStage(bump_map_texture_stage, bump_graphic.GetTexture());
        }
        long mip = NEngineInternal::GPLandscapeRenderer->GetForgroundTextureLODNeeded(mesh->PeekForegroundTextureIndex());
        CGraphicFrame foreground_graphic;
        if (!mesh->PeekForegroundTexture()->GetFrame(foreground_graphic, mip, 0)) {
            ForegroundCanDraw = false;
            break;
        }
        NEngineInternal::GPRenderManager->AttachTextureToStage(1, foreground_graphic.GetTexture());
        NEngineInternal::GPRenderManager->SelectVertexBuffer(0, mesh->GetForegroundVertexBuffer());
        NEngineInternal::GPRenderManager->SelectIndexBuffer(mesh->GetIndexBuffer(), 0);
        NEngineInternal::GPShaderRenderManager->PrepareForRender(0x215);
        NEngineInternal::GPRenderManager->DrawCurrentBuffersIndexed(0, mesh->PeekVertexCount(), 0, mesh->PeekPolyCountIncDegenerates());
        mesh = mesh->GetNext();
    }
    NEngineInternal::GPLightingManager->RestoreDefaultPrimitiveParameters();
    NEngineInternal::GPRenderManager->FlushRender();
    NEngineInternal::GPLightingManager->DisablePointLights();
    RenderForegroundWater();
}
