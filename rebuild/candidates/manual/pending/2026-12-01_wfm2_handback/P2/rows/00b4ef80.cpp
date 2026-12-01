// 00b4ef80 CEngineShadowRenderer::UpdateSpotLightShadowSpace
// Leaf: ?UpdateSpotLightShadowSpace@CEngineShadowRenderer@@AAEXABUCEngineLightingManagerSpotlightParams@@@Z
// Bracket: grouping the complete zoffset expression restores the addition order in both inlined matrix products.
// Flags: /d2inlT314
// Inline-budget: /d2inlT314 -- the flag the landed Option S owner 0x00B4B8B0 (same class, Engine_Shadow_Renderer2.obj) carries for the same residue (its line
//   measures PostMultiply's score as 313). Retail expands PreTranslate, the
//   matrix conversion and both PostMultiply calls here (186-byte body, retail 0x00B507E0). Smallest N that matches: 314, 313 does not (DIFFER 990 v 1028; wfm2 P2).
//   /d2inlS174 (173 does not) is the other device that matches; pass 30 carried /Gr /d2inlS300.
#define FABLE_RETAIL_MATRIX_POST_MULTIPLY_PASS30
#define FABLE_RETAIL_SHADOW_TRANSFORMS_PASS30
#define FABLE_RETAIL_MATRIX_IDENTITY_ROW_ORDER_PASS30
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_UPDATESCENE
#define FABLE_RETAIL_CENGINESHADOWRENDERER_UPDATESPACE
#define FABLE_RETAIL_CENGINESHADOWRENDERER_PACKED_VECTORS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CALCLOCALWORLD
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CLIPVOLUMES_PASS22
#define FABLE_RETAIL_SPOTLIGHT_MATRIX_BUILD_PASS30
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_CMATRIX4X4_SHADOWSPACE
#define FABLE_RETAIL_CMATRIX3X4_PRETRANSLATE_PASS23
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineShadowRenderer.h"

void CEngineShadowRenderer::UpdateSpotLightShadowSpace(const CEngineLightingManagerSpotlightParams& spot_params)
{
    if (spot_params.Active) {
        CMatrix3x4 base_shadow_space = CalcLocalWorldToBaseShadowSpace(
            spot_params.Vector, spot_params.ConeWidth, 2.0f * spot_params.Radius);
        SceneData.SpotLightFalloffMatrix = base_shadow_space;
        SceneData.SpotLightFalloffMatrix.PreTranslate(-spot_params.Pos);

        float buffer_start_factor = 0.1f;
        float zoffset = (buffer_start_factor / (buffer_start_factor - 1.0));
        CMatrix4x4 perspective_tansform;
        perspective_tansform.Initialise(1, 0, 0, 0,
                                       0, 1, 0, 0,
                                       0, 0, 1-zoffset, 1,
                                       0, 0, zoffset, 0);
        SceneData.WorldToShadowBufferMatrix.SetIdentity();
        SceneData.WorldToShadowBufferMatrix.PostTranslate(-spot_params.Pos);
        SceneData.WorldToShadowBufferMatrix.PostMultiply(base_shadow_space);
        SceneData.WorldToShadowBufferMatrix.PostMultiply(perspective_tansform);
        SceneData.WorldToShadowBufferMatrix.PostScale(C3DVector(0.5f, 0.5f, 1));
        SceneData.WorldToShadowBufferMatrix.PostTranslate(C3DVector(0.5f, 0.5f, 0));
        BuildDerivedShadowMatriciesFromWorldToShadowMatrix();
        CalcSpotLightClipVolume(spot_params);
    } else {
        SetShadowClipVolumesToNeverShadow();
    }
}
