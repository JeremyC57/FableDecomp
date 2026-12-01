// 00b4ef80 CEngineShadowRenderer::UpdateSpotLightShadowSpace -- behaviour test (wfm2 P2, 2026-12-01).
// The row's source is pasted verbatim below and runs on the real engine/CEngineShadowRenderer.h object; only its four out-of-line
// callees are instrumented stubs. (The pass 30 fixture ran a retyped copy on a local SpotlightFixture struct; its 256 cases and
// expected values are kept.) Access is opened for the test only: the leaf is a private member.
#define private public
#define protected public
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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check(bool ok, int line) { if (!ok) { printf("00b4ef80 check failed at line %d\n", line); exit(1); } }
#define CHECK(x) check((x), __LINE__)

static CEngineShadowRenderer* g_self;
static const CEngineLightingManagerSpotlightParams* g_input;
static CMatrix3x4 g_basis;
static int g_calls;

CMatrix3x4 CEngineShadowRenderer::CalcLocalWorldToBaseShadowSpace(const C3DVector& light_vector, float shadow_box_width, float shadow_box_length)
{
    CHECK(this == g_self && g_calls == 0 && &light_vector == &g_input->Vector);
    CHECK(shadow_box_width == g_input->ConeWidth && shadow_box_length == g_input->Radius * 2.0f);
    g_calls = 1;
    return g_basis;
}
void CEngineShadowRenderer::BuildDerivedShadowMatriciesFromWorldToShadowMatrix() { CHECK(this == g_self && g_calls == 1); g_calls = 2; }
void CEngineShadowRenderer::CalcSpotLightClipVolume(const CEngineLightingManagerSpotlightParams& params)
{
    CHECK(this == g_self && g_calls == 2 && &params == g_input); g_calls = 3;
}
void CEngineShadowRenderer::SetShadowClipVolumesToNeverShadow() { CHECK(this == g_self && g_calls == 0); g_calls = 4; }

int main()
{
    const unsigned int size = sizeof(CEngineShadowRenderer);
    unsigned char* memory = (unsigned char*)malloc(size);
    unsigned char* before = (unsigned char*)malloc(size);
    CHECK(memory != 0 && before != 0);
    CHECK(sizeof(CMatrix3x4) == 12 * sizeof(float) && sizeof(CMatrix4x4) == 16 * sizeof(float));
    int cases = 0;
    for (int active = 0; active != 2; ++active) {
        for (int seed = 0; seed != 16; ++seed) {
            for (int camera = 0; camera != 8; ++camera) {
                // No constructor runs: the row touches SceneData's two matrices only, and every other byte must survive.
                memset(memory, 0xA5, size);
                CEngineShadowRenderer* f = (CEngineShadowRenderer*)memory;
                float* falloff = (float*)&f->SceneData.SpotLightFalloffMatrix;      // [4][3]
                float* buffer = (float*)&f->SceneData.WorldToShadowBufferMatrix;    // [4][4]
                float* basis = (float*)&g_basis;                                    // [4][3]
                CEngineLightingManagerSpotlightParams params;
                g_self = f; g_input = &params; g_calls = 0;
                params.Active = active != 0;
                params.Pos = C3DVector((float)(camera - 4), (float)((camera + seed) % 5), (float)(3 - camera));
                params.Vector = C3DVector(0.0f, 1.0f, -1.0f);
                params.Radius = (float)seed * 0.5f;
                params.ConeWidth = (float)(camera + 1) * 0.25f;
                const float position[] = {params.Pos.X, params.Pos.Y, params.Pos.Z};
                int i;
                for (i = 0; i != 4; ++i) {
                    for (int j = 0; j != 3; ++j) {
                        basis[i * 3 + j] = (float)((i * 7 + j * 3 + seed * 5) % 17 - 8) * 0.25f;
                        falloff[i * 3 + j] = 89.0f;
                    }
                    for (int q = 0; q != 4; ++q)
                        buffer[i * 4 + q] = -71.0f;
                }
                memcpy(before, memory, size);
                f->UpdateSpotLightShadowSpace(params);
                ++cases;
                CHECK(g_calls == (active ? 3 : 4));
                for (int row = 0; row != 4; ++row) {
                    float transformed[3];
                    for (int col = 0; col != 3; ++col) {
                        float x = basis[row * 3 + col];
                        if (row == 3) for (int axis = 0; axis != 3; ++axis)
                            x -= position[axis] * basis[axis * 3 + col];
                        transformed[col] = x;
                        CHECK(falloff[row * 3 + col] == (active ? x : 89.0f));
                    }
                    const float depth_slope = 1.111111164093017578125f;
                    const float offset = -0.111111111938953399658203125f;
                    float depth = (float)((double)transformed[2] * depth_slope + (row == 3 ? offset : 0.0f));
                    float expected[4] = {(transformed[0] + transformed[2]) * 0.5f,
                                         (transformed[1] + transformed[2]) * 0.5f, depth, transformed[2]};
                    for (int k = 0; k != 4; ++k)
                        CHECK(buffer[row * 4 + k] == (active ? expected[k] : -71.0f));
                }
                // Everything outside the two matrices is untouched.
                const unsigned char* lo1 = (const unsigned char*)falloff; const unsigned char* hi1 = lo1 + sizeof(CMatrix3x4);
                const unsigned char* lo2 = (const unsigned char*)buffer;  const unsigned char* hi2 = lo2 + sizeof(CMatrix4x4);
                for (unsigned int b = 0; b != size; ++b) {
                    const unsigned char* p = memory + b;
                    if ((p >= lo1 && p < hi1) || (p >= lo2 && p < hi2)) continue;
                    CHECK(memory[b] == before[b]);
                }
            }
        }
    }
    CHECK(cases == 256);
    free(before); free(memory);
    puts("00b4ef80_TEST PASS");
    return 0;
}
