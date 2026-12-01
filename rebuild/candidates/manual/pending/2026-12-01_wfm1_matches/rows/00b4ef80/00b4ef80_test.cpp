#define FABLE_RETAIL_CMATRIX3X4_DATA_UNION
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
#include "engine/CMatrix3x4.h"
#include "engine/CMatrix4x4.h"


#include <assert.h>
#include <stdio.h>
#include <string.h>

struct SpotlightFixture {
    struct Scene {
        CMatrix4x4 WorldToShadowBufferMatrix;
        CMatrix3x4 SpotLightFalloffMatrix;
    } SceneData;
    CMatrix3x4 basis;
    const CEngineLightingManagerSpotlightParams* input;
    int calls;
    CMatrix3x4 CalcLocalWorldToBaseShadowSpace(const C3DVector& direction, float width, float length) {
        assert(calls == 0 && &direction == &input->Vector);
        assert(width == input->ConeWidth && length == input->Radius * 2.0f);
        calls = 1;
        return basis;
    }
    void BuildDerivedShadowMatriciesFromWorldToShadowMatrix() { assert(calls == 1); calls = 2; }
    void CalcSpotLightClipVolume(const CEngineLightingManagerSpotlightParams& params) {
        assert(calls == 2 && &params == input); calls = 3;
    }
    void SetShadowClipVolumesToNeverShadow() { assert(calls == 0); calls = 4; }
    void UpdateSpotLightShadowSpace(const CEngineLightingManagerSpotlightParams& spot_params);
};
void SpotlightFixture::UpdateSpotLightShadowSpace(const CEngineLightingManagerSpotlightParams& spot_params)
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

int main() {
    for (int active = 0; active != 2; ++active) {
        for (int seed = 0; seed != 16; ++seed) {
            for (int camera = 0; camera != 8; ++camera) {
                SpotlightFixture f;
                CEngineLightingManagerSpotlightParams params;
                f.calls = 0;
                f.input = &params;
                params.Active = active != 0;
                params.Pos = C3DVector((float)(camera - 4), (float)((camera + seed) % 5), (float)(3-camera));
                params.Vector = C3DVector(0.0f, 1.0f, -1.0f);
                params.Radius = (float)seed * 0.5f;
                params.ConeWidth = (float)(camera+1) * 0.25f;
                const float position[] = {params.Pos.X, params.Pos.Y, params.Pos.Z};
                for (int i=0; i!=4; ++i) {
                    for (int j=0; j!=3; ++j) {
                        f.basis.Data[i][j] = (float)((i*7+j*3+seed*5)%17 - 8) * 0.25f;
                        f.SceneData.SpotLightFalloffMatrix.Data[i][j] = 89.0f;
                    }
                    for (int q=0; q!=4; ++q)
                        f.SceneData.WorldToShadowBufferMatrix.Data[i][q] = -71.0f;
                }
                f.UpdateSpotLightShadowSpace(params);
                assert(f.calls == (active ? 3 : 4));
                for (int row=0; row!=4; ++row) {
                    float transformed[3];
                    for (int col=0; col!=3; ++col) {
                        float x=f.basis.Data[row][col];
                        if (row == 3) for (int axis=0; axis!=3; ++axis)
                            x -= position[axis] * f.basis.Data[axis][col];
                        transformed[col] = x;
                        assert(f.SceneData.SpotLightFalloffMatrix.Data[row][col] == (active ? x : 89.0f));
                    }
                    const float depth_slope = 1.111111164093017578125f;
                    const float offset = -0.111111111938953399658203125f;
                    float depth=(float)((double)transformed[2] * depth_slope + (row==3 ? offset : 0.0f));
                    float expected[4] = {(transformed[0]+transformed[2])*0.5f,
                                         (transformed[1]+transformed[2])*0.5f, depth, transformed[2]};
                    for (int k=0; k!=4; ++k)
                        assert(f.SceneData.WorldToShadowBufferMatrix.Data[row][k] == (active ? expected[k] : -71.0f));
                }
            }
        }
    }
    puts("00b4ef80_TEST PASS");
    return 0;
}
