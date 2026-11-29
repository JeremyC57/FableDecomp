#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define FABLE_RETAIL_C3DVECTOR_CROSS_XYZ_GROUP
#define FABLE_RETAIL_CMATRIX3X4_POSTSCALE_XYZ
#define FABLE_RETAIL_SHADOW_MATRIX_FULL_CTOR_PASS31
// Leaf: ?CalcLocalWorldToBaseShadowSpace@CEngineShadowRenderer@@AAE?AVCMatrix3x4@@ABVC3DVector@@MM@Z
// Option S owner 00B4B8B0. Both entries belong to Engine_Shadow_Renderer2.obj in Ego_r and FableWin.
// Flags: /d2inlT314
// Inline-budget: The three PostMultiply calls expand in the retail leaf. The matrix helper's measured score is 313.
#ifndef _MSC_VER
#define FABLE_RETAIL_STLP_HOST_TAGS_PASS23
#include "engine/D3D9StateTypes.h"
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEngineRenderEnums.h"
#endif
#include "fable_compiler.h"
#ifdef _MSC_VER
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#endif
#include "fable_assert.h"
#define FABLE_RETAIL_CMATRIX3X4_TRANSPOSE
#define FABLE_RETAIL_SUMMONER_ORB_LIMIT_UPPER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINESHADOWRENDERER
#define FABLE_RETAIL_CENGINESHADOWRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINESHADOWRENDERER_UPDATESCENE
#define FABLE_RETAIL_CENGINESHADOWRENDERER_UPDATESPACE
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CALCLOCALWORLD
#define FABLE_RETAIL_CENGINESHADOWRENDERER_CLIPVOLUMES_PASS22
#define FABLE_RETAIL_SPOTLIGHT_MATRIX_BUILD_PASS30
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_MATRIX_POST_MULTIPLY_PASS30
#define FABLE_RETAIL_SHADOW_TRANSFORMS_PASS30
#define FABLE_RETAIL_CMATRIX4X4_SHADOWSPACE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_GLOBAL_LIGHTING_PASS23
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY_FLOATS
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_CMATRIX3X4_INVERSE_NO_TRANSLATE_PASS23
#define FABLE_RETAIL_CMATRIX3X4_SETINVERSE_DONOR_PASS26
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_ROTATE
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_SHADOW_ACCURATE_MAGNITUDE_PASS31
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#include <math.h>
#include "rebuild_abi.h"
#include "engine/GFSqr.h"
#include "engine/C2DVector.h"
#include "engine/CMatrix4x4.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CRenderTarget.h"
#include "engine/CShadowClipVolume.h"
#include "engine/CShadowRendererSceneData.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEngineShadowRenderer.h"
#include "engine/GFLimit.h"
#include "engine/CAnimSet.h"
#include "stlport/fable_containers.h"

// The original VC6 for-scope compatibility wrapper is visible at each loop in the debug build.
#define SHADOW_SCOPED_FOR if (false) {} else for

namespace NEngineInternal { extern CEngineLightingManager* GPLightingManager; }   // 0x01436E9C

CMatrix3x4 CEngineShadowRenderer::CalcLocalWorldToBaseShadowSpace(const C3DVector& light_vector, float shadow_box_width, float shadow_box_length)
{
    C3DVector pvec;
    C3DVector shadow_light_vector = light_vector;
    if (fabs(shadow_light_vector.X) > fabs(shadow_light_vector.Y))
        pvec.Initialise(0.0f, 1.0f, 0.0f);
    else
        pvec.Initialise(1.0f, 0.0f, 0.0f);
    C3DVector shadow_world_y = pvec ^ shadow_light_vector;
    C3DVector shadow_world_x = shadow_world_y ^ shadow_light_vector;
    shadow_world_x.AccurateNormalise();
    shadow_world_y.AccurateNormalise();
    CMatrix3x4 local_world_to_shadow;
    local_world_to_shadow.Set(shadow_world_x.X, shadow_world_y.X, shadow_light_vector.X,
                              shadow_world_x.Y, shadow_world_y.Y, shadow_light_vector.Y,
                              shadow_world_x.Z, shadow_world_y.Z, shadow_light_vector.Z,
                              0.0f, 0.0f, 0.0f);
    local_world_to_shadow.PostScale(C3DVector(2.0f / shadow_box_width, 2.0f / shadow_box_width, 2.0f / shadow_box_length));
    return local_world_to_shadow;
}

void CEngineShadowRenderer::UpdateShadowSpace(const CEngineCamera& camera)
{
    C3DVector shadow_light_vector = NEngineInternal::GPLightingManager->PeekDiffuseVector();
    shadow_light_vector.AccurateNormalise();
    SceneData.ShadowLightVector = shadow_light_vector;

    CMatrix3x4 local_world_to_base_shadow_space = CalcLocalWorldToBaseShadowSpace(shadow_light_vector, MaxShadowDistance * 2.0f, 512.0f);

    CMatrix3x4 view_mat = CameraViewMatrix;
    view_mat.SetTranslateOnly(0.0f, 0.0f, 0.0f);
    CMatrix3x4 view_to_world;
    view_to_world.SetInverse(view_mat);

    const int sub_divs = 4;
    const int point_count = (sub_divs + 1) * (sub_divs + 1) + 1;

    C3DVector frustrum_points[5] = {
        C3DVector(0.0f, 0.0f, 0.0f),
        C3DVector(-MaxShadowDistance, -MaxShadowDistance, MaxShadowDistance),
        C3DVector(MaxShadowDistance, -MaxShadowDistance, MaxShadowDistance),
        C3DVector(-MaxShadowDistance, MaxShadowDistance, MaxShadowDistance),
        C3DVector(MaxShadowDistance, MaxShadowDistance, MaxShadowDistance)
    };
    SHADOW_SCOPED_FOR (long pt0 = 0; pt0 < 5; pt0++)
    {
        view_to_world.TransformPoint(frustrum_points[pt0]);
    }

    C3DVector world00 = frustrum_points[1];
    C3DVector world10 = frustrum_points[2];
    C3DVector world01 = frustrum_points[3];
    C3DVector world11 = frustrum_points[4];

    C3DVector world_space_control_points[point_count];
    world_space_control_points[0] = frustrum_points[0];
    long new_point_id = 1;
    SHADOW_SCOPED_FOR (long y = 0; y <= sub_divs; y++)
    {
        SHADOW_SCOPED_FOR (long x = 0; x <= sub_divs; x++)
        {
            float weightx0 = (float)x / sub_divs;
            float weighty0 = (float)y / sub_divs;

            float weightx1 = 1.0f - weightx0;
            float weighty1 = 1.0f - weighty0;

            float weight00 = weightx0 * weighty0;
            float weight10 = weightx1 * weighty0;
            float weight01 = weightx0 * weighty1;
            float weight11 = weightx1 * weighty1;

            float total_weight = weight00 + weight10 + weight01 + weight11;

            weight00 /= total_weight;
            weight10 /= total_weight;
            weight01 /= total_weight;
            weight11 /= total_weight;

            C3DVector new_pos = world00 * weight00 + world10 * weight10 + world01 * weight01 + world11 * weight11;
            new_pos.AccurateNormalise();
            new_pos *= MaxShadowDistance;
            world_space_control_points[new_point_id] = new_pos;
            new_point_id++;
        }
    }

    C3DVector shadow_space_control_points[point_count];
    SHADOW_SCOPED_FOR (long pt0 = 0; pt0 < point_count; pt0++)
    {
        C3DVector pos = world_space_control_points[pt0];
        local_world_to_base_shadow_space.TransformPoint(pos);
        shadow_space_control_points[pt0] = pos;
    }

    C3DVector shadow_space_corner_control_points[4] = {
        shadow_space_control_points[1],
        shadow_space_control_points[5],
        shadow_space_control_points[21],
        shadow_space_control_points[25]
    };

    C2DVector new_shadow_space_y = shadow_space_control_points[13] - shadow_space_control_points[0];
    new_shadow_space_y.AccurateNormalise();
    C2DVector new_shadow_space_x;
    new_shadow_space_x = C2DVector(new_shadow_space_y.Y, -new_shadow_space_y.X);

    CMatrix4x4 new_shadow_transform;
    new_shadow_transform.Initialise(new_shadow_space_x.X, new_shadow_space_y.X, 0.0f, 0.0f,
                                    new_shadow_space_x.Y, new_shadow_space_y.Y, 0.0f, 0.0f,
                                    0.0f, 0.0f, 1.0f, 0.0f,
                                    0.0f, 0.0f, 0.0f, 1.0f);

    float min_y = 1e30f;
    float max_y = -1e30f;
    SHADOW_SCOPED_FOR (long n = 0; n < 4; n++)
    {
        C3DVector corner_point = shadow_space_corner_control_points[n];
        new_shadow_transform.PerspectiveTransformPoint(corner_point);
        GFLimitUpper(min_y, corner_point.Y);
        GFLimitLower(max_y, corner_point.Y);
    }

    if (min_y < 0.0f)
    {
        if (max_y > 0.0f)
        {
            min_y = 0.0f;
            max_y = 0.0f;
        }
        else
        {
            new_shadow_transform.PostScale(C3DVector(-1.0f, -1.0f, 1.0f));
            SWAP(min_y, max_y);
            min_y = -min_y;
            max_y = -max_y;
        }
    }

    bool transform_setup_for_perspective_shadows = false;
    if (PerspectiveShadowsEnabled)
    {
        float perspective_interp_range_start = PerspectiveInterpStart;
        float perspective_interp_range_end = PerspectiveInterpEnd;
        float perspective_interp = (min_y - perspective_interp_range_start) / (perspective_interp_range_end - perspective_interp_range_start);
        GFLimit(perspective_interp, 0, 1);

        if (perspective_interp > 0.0f)
        {
            float frustrum_forground_width = ForegroundBufferSpan / MaxShadowDistance;
            float frustrum_background_width = 1.0f;
            float max_frustrum_background_width = (1.0f - perspective_interp) * frustrum_forground_width + perspective_interp * frustrum_background_width;
            float perspective_shift = frustrum_forground_width / (max_frustrum_background_width - frustrum_forground_width);
            float max_projected_range_x = frustrum_forground_width / perspective_shift;
            float scale = 1.0f;
            SHADOW_SCOPED_FOR (long n = 0; n < 4; n++)
            {
                C3DVector corner_point = shadow_space_corner_control_points[n];
                new_shadow_transform.PerspectiveTransformPoint(corner_point);
                C3DVector projected_corner_point = corner_point / (perspective_shift + corner_point.Y);
                if (fabs(projected_corner_point.X) > max_projected_range_x)
                {
                    float clipped_projected_y = projected_corner_point.Y * max_projected_range_x / fabs(projected_corner_point.X);
                    float clipped_uniform_y = perspective_shift * clipped_projected_y / (1.0f - clipped_projected_y);
                    float frustrum_ratio = clipped_uniform_y / corner_point.Y;
                    GFLimitUpper(scale, frustrum_ratio);
                }
            }
            SHADOW_SCOPED_FOR (long n = 0; n < point_count; n++)
            {
                shadow_space_control_points[n] *= scale;
            }
            SceneData.ShadowFadeEnd = scale * MaxShadowDistance;

            float frustrum_reduction_factor = 1.0f + perspective_shift;
            CMatrix4x4 perspective_transform;
            perspective_transform.Initialise(frustrum_reduction_factor, 0.0f, 0.0f, 0.0f,
                                             0.0f, frustrum_reduction_factor, 0.0f, 1.0f,
                                             0.0f, 0.0f, frustrum_reduction_factor, 0.0f,
                                             0.0f, 0.0f, 0.0f, perspective_shift);
            new_shadow_transform.PostMultiply(perspective_transform);
            transform_setup_for_perspective_shadows = true;
        }
    }

    if (!transform_setup_for_perspective_shadows)
    {
        new_shadow_space_x = shadow_space_control_points[15] - shadow_space_control_points[11];
        new_shadow_space_y = shadow_space_control_points[23] - shadow_space_control_points[3];
        if (new_shadow_space_x.GetSquaredMagnitude() > new_shadow_space_y.GetSquaredMagnitude())
            new_shadow_space_y = C2DVector(-new_shadow_space_x.Y, new_shadow_space_x.X);
        else
            new_shadow_space_x = C2DVector(new_shadow_space_y.Y, -new_shadow_space_y.X);

        new_shadow_transform.Initialise(new_shadow_space_x.X, new_shadow_space_y.X, 0.0f, 0.0f,
                                        new_shadow_space_x.Y, new_shadow_space_y.Y, 0.0f, 0.0f,
                                        0.0f, 0.0f, 1.0f, 0.0f,
                                        0.0f, 0.0f, 0.0f, 1.0f);

        if (PerspectiveShadowsEnabled)
        {
            float end_frustrum_width = (frustrum_points[2] - frustrum_points[1]).GetAccurateMagnitude();
            float diag = sqrt(GFSqr(end_frustrum_width / 2.0f) + GFSqr(MaxShadowDistance));
            float diag_to_center_ratio = MaxShadowDistance / diag;
            float sub_center_distance = diag_to_center_ratio * MaxShadowDistance;
            float reduced_frust_width = sub_center_distance / MaxShadowDistance * end_frustrum_width;
            float new_shadow_distance = ForegroundBufferSpan / reduced_frust_width * MaxShadowDistance / 0.5f;
            SceneData.ShadowFadeEnd = new_shadow_distance;
            SHADOW_SCOPED_FOR (long n = 0; n < point_count; n++)
            {
                shadow_space_control_points[n] *= SceneData.ShadowFadeEnd / MaxShadowDistance;
            }
        }
        else
        {
            SceneData.ShadowFadeEnd = MaxShadowDistance;
        }
    }

    if (SceneData.ShadowFadeStart < 0.0f)
        SceneData.ShadowFadeStart = 0.0f;
    else if (SceneData.ShadowFadeStart > SceneData.ShadowFadeEnd * 0.9)
        SceneData.ShadowFadeStart = (float)(SceneData.ShadowFadeEnd * 0.9);

    new_shadow_transform.PostScale(C3DVector(0.5f, 0.5f, 0.5f));
    new_shadow_transform.PostTranslate(C3DVector(0.5f, 0.5f, 0.5f));

    float new_shadow_minx = 1e30f;
    float new_shadow_maxx = -1e30f;
    float new_shadow_miny = 1e30f;
    float new_shadow_maxy = -1e30f;
    SHADOW_SCOPED_FOR (long n = 0; n < point_count; n++)
    {
        C3DVector rotated_point = shadow_space_control_points[n];
        new_shadow_transform.PerspectiveTransformPoint(rotated_point);
        GFLimitLower(new_shadow_maxx, rotated_point.X);
        GFLimitUpper(new_shadow_minx, rotated_point.X);
        GFLimitLower(new_shadow_maxy, rotated_point.Y);
        GFLimitUpper(new_shadow_miny, rotated_point.Y);
    }

    FABLE_RETAIL_ASSERT(new_shadow_maxx > new_shadow_minx);
    FABLE_RETAIL_ASSERT(new_shadow_maxy > new_shadow_miny);

    new_shadow_transform.PostTranslate(C3DVector(-new_shadow_minx, -new_shadow_miny, 0.0f));
    new_shadow_transform.PostScale(C3DVector(1.0f / (new_shadow_maxx - new_shadow_minx), 1.0f / (new_shadow_maxy - new_shadow_miny), 1.0f));

    SceneData.WorldToShadowBufferMatrix = CMatrix4x4(MATRIX34_INIT_IDENTITY);
    SceneData.WorldToShadowBufferMatrix.PostTranslate(-SceneData.CameraPos);
    SceneData.WorldToShadowBufferMatrix.PostMultiply(CMatrix4x4(local_world_to_base_shadow_space));
    SceneData.WorldToShadowBufferMatrix.PostMultiply(new_shadow_transform);

    BuildDerivedShadowMatriciesFromWorldToShadowMatrix();
    CalcClipVolume(camera);
}


#include "engine/CEngineCamera.h"

struct Case {
    float light_x, light_y, light_z;
    bool perspective;
    float interp_start, interp_end, fade, expected_end, expected_start;
    float matrix[16];
    float base_matrix[12];
};
// Expected row-vector transforms are computed in double precision from the
// 25 normalized far directions and the origin, then cropped to their XY bounds.
static const Case cases[] = {
    {0.0f, 3.0f, 4.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {-0.0707106781f, 0.0f, 0.0f, 0.0f, 0.0f, -0.0707106781f, 0.001171875f, 0.0f, 0.0f, 0.0530330086f, 0.0015625f, 0.0f, 0.641421356f, -0.140165043f, 0.501953125f, 1.0f},
     {-0.1f, 0.0f, 0.0f, 0.0f, -0.08f, 0.00234375f, 0.0f, 0.06f, 0.003125f, 0.0f, 0.0f, 0.0f}},
    {0.0f, 3.0f, 4.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {-0.0707106781f, 0.0f, 0.0f, 0.0f, 0.0f, -0.0707106781f, 0.001171875f, 0.0f, 0.0f, 0.0530330086f, 0.0015625f, 0.0f, 0.641421356f, -0.140165043f, 0.501953125f, 1.0f},
     {-0.1f, 0.0f, 0.0f, 0.0f, -0.08f, 0.00234375f, 0.0f, 0.06f, 0.003125f, 0.0f, 0.0f, 0.0f}},
    {0.0f, 3.0f, 4.0f, true, -0.3f, 2.5f, 10.0f, 3.40571788f, 3.06514609f,
     {-0.514454638f, 0.0f, 0.0f, 0.0f, -0.04f, -0.554454638f, -0.03609375f, -0.08f, 0.03f, 0.415840979f, 0.0352083333f, 0.06f, 2.04557594f, -1.74539462f, 1.02317708f, 2.03333333f},
     {-0.1f, 0.0f, 0.0f, 0.0f, -0.08f, 0.00234375f, 0.0f, 0.06f, 0.003125f, 0.0f, 0.0f, 0.0f}},
    {0.0f, 3.0f, 4.0f, true, -2.0f, -0.5f, 2.0f, 2.9862945f, 2.0f,
     {-0.0625f, 0.0f, 0.0f, 0.0f, -0.04f, -0.129196002f, -0.0385351563f, -0.08f, 0.03f, 0.0968970016f, 0.031953125f, 0.06f, 0.1f, -0.416281499f, -0.0225585938f, -0.05f},
     {-0.1f, 0.0f, 0.0f, 0.0f, -0.08f, 0.00234375f, 0.0f, 0.06f, 0.003125f, 0.0f, 0.0f, 0.0f}},
    {0.0f, 3.0f, 4.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {-0.25f, 0.0f, 0.0f, 0.0f, 0.0f, -0.25f, 0.001171875f, 0.0f, 0.0f, 0.1875f, 0.0015625f, 0.0f, 1.0f, -0.8125f, 0.501953125f, 1.0f},
     {-0.1f, 0.0f, 0.0f, 0.0f, -0.08f, 0.00234375f, 0.0f, 0.06f, 0.003125f, 0.0f, 0.0f, 0.0f}},
    {4.0f, 1.0f, 2.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {-0.0447213595f, 0.0136363636f, 0.00170482727f, 0.0f, 0.0f, -0.0681818182f, 0.000426206817f, 0.0f, 0.0894427191f, 0.00681818182f, 0.000852413634f, 0.0f, 0.0f, 0.215909091f, 0.497016552f, 1.0f},
     {0.0195180015f, 0.0447213595f, 0.00340965453f, -0.0975900073f, 0.0f, 0.000852413634f, 0.00975900073f, -0.0894427191f, 0.00170482727f, 0.0f, 0.0f, 0.0f}},
    {4.0f, 1.0f, 2.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {-0.0447213595f, 0.0136363636f, 0.00170482727f, 0.0f, 0.0f, -0.0681818182f, 0.000426206817f, 0.0f, 0.0894427191f, 0.00681818182f, 0.000852413634f, 0.0f, 0.0f, 0.215909091f, 0.497016552f, 1.0f},
     {0.0195180015f, 0.0447213595f, 0.00340965453f, -0.0975900073f, 0.0f, 0.000852413634f, 0.00975900073f, -0.0894427191f, 0.00170482727f, 0.0f, 0.0f, 0.0f}},
    {4.0f, 1.0f, 2.0f, true, -0.3f, 2.5f, 10.0f, 3.07319757f, 2.76587781f,
     {-0.105280796f, -0.23112126f, -0.0171432001f, -0.0423404899f, 0.329832906f, -0.057780315f, -0.00428580001f, -0.0105851225f, 0.0456451396f, 0.491132678f, 0.047000293f, 0.0899735411f, 1.8454537f, -0.202231103f, 0.655499945f, 1.32509455f},
     {0.0195180015f, 0.0447213595f, 0.00340965453f, -0.0975900073f, 0.0f, 0.000852413634f, 0.00975900073f, -0.0894427191f, 0.00170482727f, 0.0f, 0.0f, 0.0f}},
    {4.0f, 1.0f, 2.0f, true, -2.0f, -0.5f, 2.0f, 4.63776917f, 2.0f,
     {-0.0408360785f, -0.0652996808f, -0.0190392109f, -0.0423404899f, 0.0622076256f, -0.0163249202f, -0.00475980272f, -0.0105851225f, 0.0505683441f, 0.138761822f, 0.0460522876f, 0.0899735411f, 0.35823562f, -0.0571372207f, 0.102746726f, 0.212952071f},
     {0.0195180015f, 0.0447213595f, 0.00340965453f, -0.0975900073f, 0.0f, 0.000852413634f, 0.00975900073f, -0.0894427191f, 0.00170482727f, 0.0f, 0.0f, 0.0f}},
    {4.0f, 1.0f, 2.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {-0.158113883f, 0.048211826f, 0.00170482727f, 0.0f, 0.0f, -0.24105913f, 0.000426206817f, 0.0f, 0.316227766f, 0.024105913f, 0.000852413634f, 0.0f, 0.0f, -0.3891615f, 0.497016552f, 1.0f},
     {0.0195180015f, 0.0447213595f, 0.00340965453f, -0.0975900073f, 0.0f, 0.000852413634f, 0.00975900073f, -0.0894427191f, 0.00170482727f, 0.0f, 0.0f, 0.0f}},
    {1.2f, -3.0f, 1.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {-0.063187919f, 0.0f, 0.000692944214f, 0.0f, -0.0227476508f, -0.0319438282f, -0.00173236054f, 0.0f, 0.00758255027f, -0.0958314847f, 0.000577453512f, 0.0f, 0.502921704f, 1.0f, 0.492839576f, 1.0f},
     {-0.093494699f, 0.0f, 0.00138588843f, -0.0336580916f, -0.0316227766f, -0.00346472107f, 0.0112193639f, -0.0948683298f, 0.00115490702f, 0.0f, 0.0f, 0.0f}},
    {1.2f, -3.0f, 1.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {-0.063187919f, 0.0f, 0.000692944214f, 0.0f, -0.0227476508f, -0.0319438282f, -0.00173236054f, 0.0f, 0.00758255027f, -0.0958314847f, 0.000577453512f, 0.0f, 0.502921704f, 1.0f, 0.492839576f, 1.0f},
     {-0.093494699f, 0.0f, 0.00138588843f, -0.0336580916f, -0.0316227766f, -0.00346472107f, 0.0112193639f, -0.0948683298f, 0.00115490702f, 0.0f, 0.0f, 0.0f}},
    {1.2f, -3.0f, 1.0f, true, -0.3f, 2.5f, 10.0f, 2.99238453f, 2.69314608f,
     {0.258189878f, -0.0527258667f, -0.00402689463f, -0.0109803955f, 0.119552373f, 0.131814667f, 0.0100672366f, 0.0274509888f, 0.0488292652f, 0.45871504f, 0.0489841399f, 0.0955294411f, 0.361695938f, 0.0421806934f, 0.545130622f, 1.12050284f},
     {-0.093494699f, 0.0f, 0.00138588843f, -0.0336580916f, -0.0316227766f, -0.00346472107f, 0.0112193639f, -0.0948683298f, 0.00115490702f, 0.0f, 0.0f, 0.0f}},
    {1.2f, -3.0f, 1.0f, true, -2.0f, -0.5f, 2.0f, 5.1904695f, 2.0f,
     {0.0573752417f, -0.016392489f, -0.0046240175f, -0.0109803955f, 0.0403370621f, 0.0409812226f, 0.0115600437f, 0.0274509888f, 0.0521608963f, 0.142614655f, 0.0484865375f, 0.0955294411f, 0.0906045733f, 0.0131139912f, 0.120441629f, 0.258784316f},
     {-0.093494699f, 0.0f, 0.00138588843f, -0.0336580916f, -0.0316227766f, -0.00346472107f, 0.0112193639f, -0.0948683298f, 0.00115490702f, 0.0f, 0.0f, 0.0f}},
    {1.2f, -3.0f, 1.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {-0.22340303f, 0.0f, 0.000692944214f, 0.0f, -0.0804250908f, -0.112938488f, -0.00173236054f, 0.0f, 0.0268083636f, -0.338815464f, 0.000577453512f, 0.0f, 0.631093793f, 1.0f, 0.492839576f, 1.0f},
     {-0.093494699f, 0.0f, 0.00138588843f, -0.0336580916f, -0.0316227766f, -0.00346472107f, 0.0112193639f, -0.0948683298f, 0.00115490702f, 0.0f, 0.0f, 0.0f}},
    {2.5f, 1.0f, -3.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {0.0707106781f, 0.0113636364f, 0.0012112767f, 0.0f, 0.0f, -0.0693181818f, 0.000484510682f, 0.0f, 0.0589255651f, -0.0136363636f, -0.00145353205f, 0.0f, -0.117013588f, 0.373863636f, 0.500484511f, 1.0f},
     {0.0158810204f, -0.076822128f, 0.00242255341f, -0.0968742246f, 0.0f, 0.000969021364f, -0.0190572245f, -0.06401844f, -0.00290706409f, 0.0f, 0.0f, 0.0f}},
    {2.5f, 1.0f, -3.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {0.0707106781f, 0.0113636364f, 0.0012112767f, 0.0f, 0.0f, -0.0693181818f, 0.000484510682f, 0.0f, 0.0589255651f, -0.0136363636f, -0.00145353205f, 0.0f, -0.117013588f, 0.373863636f, 0.500484511f, 1.0f},
     {0.0158810204f, -0.076822128f, 0.00242255341f, -0.0968742246f, 0.0f, 0.000969021364f, -0.0190572245f, -0.06401844f, -0.00290706409f, 0.0f, 0.0f, 0.0f}},
    {2.5f, 1.0f, -3.0f, true, -0.3f, 2.5f, 10.0f, 2.71024474f, 2.43922027f,
     {-0.188244305f, 0.566931633f, 0.038586597f, 0.069098016f, 0.568350369f, 0.226772653f, 0.0154346388f, 0.0276392064f, 0.0325798687f, 0.548033912f, 0.0285522676f, 0.0667947488f, 3.18706868f, -0.617163913f, 1.10724512f, 2.21126017f},
     {0.0158810204f, -0.076822128f, 0.00242255341f, -0.0968742246f, 0.0f, 0.000969021364f, -0.0190572245f, -0.06401844f, -0.00290706409f, 0.0f, 0.0f, 0.0f}},
    {2.5f, 1.0f, -3.0f, true, -2.0f, -0.5f, 2.0f, 3.15727782f, 2.0f,
     {0.00375445902f, 0.105622128f, 0.0360631039f, 0.069098016f, 0.0776531397f, 0.0422488513f, 0.0144252415f, 0.0276392064f, 0.0290130958f, 0.102101391f, 0.0315804593f, 0.0667947488f, 0.305027887f, -0.10316776f, 0.0645690576f, 0.127926838f},
     {0.0158810204f, -0.076822128f, 0.00242255341f, -0.0968742246f, 0.0f, 0.000969021364f, -0.0190572245f, -0.06401844f, -0.00290706409f, 0.0f, 0.0f, 0.0f}},
    {2.5f, 1.0f, -3.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {0.25f, 0.0401765217f, 0.0012112767f, 0.0f, 0.0f, -0.245076782f, 0.000484510682f, 0.0f, 0.208333333f, -0.048211826f, -0.00145353205f, 0.0f, -0.625f, -0.176462473f, 0.500484511f, 1.0f},
     {0.0158810204f, -0.076822128f, 0.00242255341f, -0.0968742246f, 0.0f, 0.000969021364f, -0.0190572245f, -0.06401844f, -0.00290706409f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, -3.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {0.0707106781f, -0.0107142857f, -0.00104398923f, 0.0f, 0.0f, -0.0696428571f, 0.000521994613f, 0.0f, -0.0471404521f, -0.0160714286f, -0.00156598384f, 0.0f, 0.739052429f, 0.435714286f, 0.505219946f, 1.0f},
     {-0.0148249863f, -0.0832050294f, -0.00208797845f, -0.0963624112f, 0.0f, 0.00104398923f, -0.0222374795f, 0.0554700196f, -0.00313196768f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, -3.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {0.0707106781f, -0.0107142857f, -0.00104398923f, 0.0f, 0.0f, -0.0696428571f, 0.000521994613f, 0.0f, -0.0471404521f, -0.0160714286f, -0.00156598384f, 0.0f, 0.739052429f, 0.435714286f, 0.505219946f, 1.0f},
     {-0.0148249863f, -0.0832050294f, -0.00208797845f, -0.0963624112f, 0.0f, 0.00104398923f, -0.0222374795f, 0.0554700196f, -0.00313196768f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, -3.0f, true, -0.3f, 2.5f, 10.0f, 2.62203277f, 2.35982949f,
     {-0.30337678f, -0.557843773f, -0.0393368224f, -0.0717137166f, -0.515103871f, 0.278921887f, 0.0196684112f, 0.0358568583f, 0.0305498962f, 0.464869811f, 0.0246607691f, 0.0597614305f, 0.223686308f, 2.05057098f, 1.27968478f, 2.52456991f},
     {-0.0148249863f, -0.0832050294f, -0.00208797845f, -0.0963624112f, 0.0f, 0.00104398923f, -0.0222374795f, 0.0554700196f, -0.00313196768f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, -3.0f, true, -2.0f, -0.5f, 2.0f, -53.5075385f, -48.1567847f,
     {-0.00676382831f, -0.0165997441f, -0.0371618448f, -0.0717137166f, 0.00222421441f, 0.00829987207f, 0.0185809224f, 0.0358568583f, 0.00525062368f, 0.0138331201f, 0.0279232354f, 0.0597614305f, 0.0369146109f, 0.0936110649f, 0.227143221f, 0.441236577f},
     {-0.0148249863f, -0.0832050294f, -0.00208797845f, -0.0963624112f, 0.0f, 0.00104398923f, -0.0222374795f, 0.0554700196f, -0.00313196768f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, -3.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {0.25f, -0.0378807204f, -0.00104398923f, 0.0f, 0.0f, -0.246224683f, 0.000521994613f, 0.0f, -0.166666667f, -0.0568210806f, -0.00156598384f, 0.0f, 0.5f, 0.00105133041f, 0.505219946f, 1.0f},
     {-0.0148249863f, -0.0832050294f, -0.00208797845f, -0.0963624112f, 0.0f, 0.00104398923f, -0.0222374795f, 0.0554700196f, -0.00313196768f, 0.0f, 0.0f, 0.0f}},
    {-3.0f, -4.0f, 1.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {-0.0507670064f, 0.0f, -0.00114911798f, 0.0f, 0.0358355339f, -0.0248451997f, -0.00153215731f, 0.0f, -0.00895888349f, -0.099380799f, 0.000383039326f, 0.0f, 0.769723636f, 1.0248452f, 0.497318725f, 1.0f},
     {-0.080860754f, 0.0f, -0.00229823596f, 0.0570781793f, -0.0242535625f, -0.00306431461f, -0.0142695448f, -0.09701425f, 0.000766078653f, 0.0f, 0.0f, 0.0f}},
    {-3.0f, -4.0f, 1.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {-0.0507670064f, 0.0f, -0.00114911798f, 0.0f, 0.0358355339f, -0.0248451997f, -0.00153215731f, 0.0f, -0.00895888349f, -0.099380799f, 0.000383039326f, 0.0f, 0.769723636f, 1.0248452f, 0.497318725f, 1.0f},
     {-0.080860754f, 0.0f, -0.00229823596f, 0.0570781793f, -0.0242535625f, -0.00306431461f, -0.0142695448f, -0.09701425f, 0.000766078653f, 0.0f, 0.0f, 0.0f}},
    {-3.0f, -4.0f, 1.0f, true, -0.3f, 2.5f, 10.0f, 2.86365333f, 2.57728799f,
     {0.204811074f, 0.0532202491f, 0.00359762193f, 0.0117669681f, -0.141420085f, 0.0709603321f, 0.00479682924f, 0.0156892908f, 0.0487528822f, 0.443502076f, 0.0497909878f, 0.0980580676f, -0.390805223f, -0.337061577f, 0.452020197f, 0.914707751f},
     {-0.080860754f, 0.0f, -0.00229823596f, 0.0570781793f, -0.0242535625f, -0.00306431461f, -0.0142695448f, -0.09701425f, 0.000766078653f, 0.0f, 0.0f, 0.0f}},
    {-3.0f, -4.0f, 1.0f, true, -2.0f, -0.5f, 2.0f, 5.35480975f, 2.0f,
     {0.0568506032f, 0.017369408f, 0.00444708658f, 0.0117669681f, -0.0306493968f, 0.0231592107f, 0.00592944877f, 0.0156892908f, 0.0479542227f, 0.144745067f, 0.0495078329f, 0.0980580676f, -0.131343861f, -0.110006251f, 0.0843863402f, 0.175475869f},
     {-0.080860754f, 0.0f, -0.00229823596f, 0.0570781793f, -0.0242535625f, -0.00306431461f, -0.0142695448f, -0.09701425f, 0.000766078653f, 0.0f, 0.0f, 0.0f}},
    {-3.0f, -4.0f, 1.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {-0.179488473f, 0.0f, -0.00114911798f, 0.0f, 0.126697745f, -0.0878410461f, -0.00153215731f, 0.0f, -0.0316744363f, -0.351364184f, 0.000383039326f, 0.0f, 1.32246876f, 1.08784105f, 0.497318725f, 1.0f},
     {-0.080860754f, 0.0f, -0.00229823596f, 0.0570781793f, -0.0242535625f, -0.00306431461f, -0.0142695448f, -0.09701425f, 0.000766078653f, 0.0f, 0.0f, 0.0f}},
    {3.0f, 3.25f, 2.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {-0.0518724728f, 0.0f, 0.00120709266f, 0.0f, 0.0347300676f, -0.0526133642f, 0.00130768372f, 0.0f, 0.0213723493f, 0.0854967168f, 0.000804728442f, 0.0f, 0.563169483f, -0.243336809f, 0.500704137f, 1.0f},
     {-0.0786153379f, 0.0f, 0.00241418532f, 0.0526351619f, -0.0524097426f, 0.00261536744f, 0.0323908688f, 0.0851658317f, 0.00160945688f, 0.0f, 0.0f, 0.0f}},
    {3.0f, 3.25f, 2.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {-0.0518724728f, 0.0f, 0.00120709266f, 0.0f, 0.0347300676f, -0.0526133642f, 0.00130768372f, 0.0f, 0.0213723493f, 0.0854967168f, 0.000804728442f, 0.0f, 0.563169483f, -0.243336809f, 0.500704137f, 1.0f},
     {-0.0786153379f, 0.0f, 0.00241418532f, 0.0526351619f, -0.0524097426f, 0.00261536744f, 0.0323908688f, 0.0851658317f, 0.00160945688f, 0.0f, 0.0f, 0.0f}},
    {3.0f, 3.25f, 2.0f, true, -0.3f, 2.5f, 10.0f, 2.68785169f, 2.41906652f,
     {-0.277016889f, -0.179279243f, -0.0110414953f, -0.0279465621f, 0.227736292f, -0.19421918f, -0.0119616199f, -0.0302754422f, 0.0454538586f, 0.584525031f, 0.0475132422f, 0.0911174367f, 1.90454413f, -0.808624084f, 0.653084517f, 1.30274862f},
     {-0.0786153379f, 0.0f, 0.00241418532f, 0.0526351619f, -0.0524097426f, 0.00261536744f, 0.0323908688f, 0.0851658317f, 0.00160945688f, 0.0f, 0.0f, 0.0f}},
    {3.0f, 3.25f, 2.0f, true, -2.0f, -0.5f, 2.0f, 4.92917526f, 2.0f,
     {-0.0603142899f, -0.0423854105f, -0.0124644152f, -0.0279465621f, 0.0280034318f, -0.0459175281f, -0.0135031165f, -0.0302754422f, 0.0449658583f, 0.138194099f, 0.0465646289f, 0.0911174367f, 0.28304638f, -0.191175862f, 0.0628548521f, 0.123949361f},
     {-0.0786153379f, 0.0f, 0.00241418532f, 0.0526351619f, -0.0524097426f, 0.00261536744f, 0.0323908688f, 0.0851658317f, 0.00160945688f, 0.0f, 0.0f, 0.0f}},
    {3.0f, 3.25f, 2.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {-0.183396886f, 0.0f, 0.00120709266f, 0.0f, 0.122789332f, -0.186016333f, 0.00130768372f, 0.0f, 0.0755626656f, 0.302276541f, 0.000804728442f, 0.0f, 1.03620579f, -0.86032554f, 0.500704137f, 1.0f},
     {-0.0786153379f, 0.0f, 0.00241418532f, 0.0526351619f, -0.0524097426f, 0.00261536744f, 0.0323908688f, 0.0851658317f, 0.00160945688f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, 4.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {-0.0707106781f, -0.00706616501f, -0.000852413634f, 0.0f, 0.0f, -0.0706616501f, 0.000426206817f, 0.0f, -0.0353553391f, 0.01413233f, 0.00170482727f, 0.0f, 0.926776695f, 0.188431067f, 0.50127862f, 1.0f},
     {-0.00975900073f, 0.0894427191f, -0.00170482727f, -0.0975900073f, -0.0f, 0.000852413634f, 0.0195180015f, 0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, 4.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {-0.0707106781f, -0.00706616501f, -0.000852413634f, 0.0f, 0.0f, -0.0706616501f, 0.000426206817f, 0.0f, -0.0353553391f, 0.01413233f, 0.00170482727f, 0.0f, 0.926776695f, 0.188431067f, 0.50127862f, 1.0f},
     {-0.00975900073f, 0.0894427191f, -0.00170482727f, -0.0975900073f, -0.0f, 0.000852413634f, 0.0195180015f, 0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, 4.0f, true, -0.3f, 2.5f, 10.0f, 2.59818807f, 2.33836927f,
     {-0.229136127f, 0.567264279f, 0.0361946241f, 0.0780720058f, -0.553487666f, -0.283632139f, -0.0180973121f, -0.0390360029f, 0.0238038531f, 0.354540174f, 0.0300802594f, 0.0487950036f, -0.087715681f, -1.59539873f, 1.00990522f, 2.01128631f},
     {-0.00975900073f, 0.0894427191f, -0.00170482727f, -0.0975900073f, -0.0f, 0.000852413634f, 0.0195180015f, 0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, 4.0f, true, -2.0f, -0.5f, 2.0f, 2.741522f, 2.0f,
     {0.00388764168f, 0.10755596f, 0.0379704859f, 0.0780720058f, -0.0793290066f, -0.0537779799f, -0.0189852429f, -0.0390360029f, 0.0217760725f, 0.0672224749f, 0.0265285359f, 0.0487950036f, -0.155969204f, -0.29470697f, -0.0344252365f, -0.0720470241f},
     {-0.00975900073f, 0.0894427191f, -0.00170482727f, -0.0975900073f, -0.0f, 0.000852413634f, 0.0195180015f, 0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {-2.0f, 1.0f, 4.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {-0.25f, -0.024982666f, -0.000852413634f, 0.0f, 0.0f, -0.24982666f, 0.000426206817f, 0.0f, -0.125f, 0.0499653319f, 0.00170482727f, 0.0f, 1.375f, -0.349063962f, 0.50127862f, 1.0f},
     {-0.00975900073f, 0.0894427191f, -0.00170482727f, -0.0975900073f, -0.0f, 0.000852413634f, 0.0195180015f, 0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {2.0f, -1.0f, -4.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {0.0707106781f, -0.00706616501f, 0.000852413634f, 0.0f, 0.0f, -0.0706616501f, -0.000426206817f, 0.0f, 0.0353553391f, 0.01413233f, -0.00170482727f, 0.0f, 0.0732233047f, 0.188431067f, 0.49872138f, 1.0f},
     {-0.00975900073f, -0.0894427191f, 0.00170482727f, -0.0975900073f, 0.0f, -0.000852413634f, 0.0195180015f, -0.0447213595f, -0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {2.0f, -1.0f, -4.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {0.0707106781f, -0.00706616501f, 0.000852413634f, 0.0f, 0.0f, -0.0706616501f, -0.000426206817f, 0.0f, 0.0353553391f, 0.01413233f, -0.00170482727f, 0.0f, 0.0732233047f, 0.188431067f, 0.49872138f, 1.0f},
     {-0.00975900073f, -0.0894427191f, 0.00170482727f, -0.0975900073f, 0.0f, -0.000852413634f, 0.0195180015f, -0.0447213595f, -0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {2.0f, -1.0f, -4.0f, true, -0.3f, 2.5f, 10.0f, 2.59818807f, 2.33836927f,
     {0.307208132f, 0.567264279f, 0.0418773817f, 0.0780720058f, 0.514451663f, -0.283632139f, -0.0209386908f, -0.0390360029f, 0.0249911506f, 0.354540174f, 0.0187147443f, 0.0487950036f, 2.09900199f, -1.59539873f, 1.00138109f, 2.01128631f},
     {-0.00975900073f, -0.0894427191f, 0.00170482727f, -0.0975900073f, 0.0f, -0.000852413634f, 0.0195180015f, -0.0447213595f, -0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {2.0f, -1.0f, -4.0f, true, -2.0f, -0.5f, 2.0f, 2.741522f, 2.0f,
     {0.0741843642f, 0.10755596f, 0.04010152f, 0.0780720058f, 0.0402930037f, -0.0537779799f, -0.02005076f, -0.0390360029f, 0.0270189312f, 0.0672224749f, 0.0222664677f, 0.0487950036f, 0.0839221802f, -0.29470697f, -0.0376217876f, -0.0720470241f},
     {-0.00975900073f, -0.0894427191f, 0.00170482727f, -0.0975900073f, 0.0f, -0.000852413634f, 0.0195180015f, -0.0447213595f, -0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {2.0f, -1.0f, -4.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {0.25f, -0.024982666f, 0.000852413634f, 0.0f, 0.0f, -0.24982666f, -0.000426206817f, 0.0f, 0.125f, 0.0499653319f, -0.00170482727f, 0.0f, -0.375f, -0.349063962f, 0.49872138f, 1.0f},
     {-0.00975900073f, -0.0894427191f, 0.00170482727f, -0.0975900073f, 0.0f, -0.000852413634f, 0.0195180015f, -0.0447213595f, -0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {1.0f, -2.0f, 4.0f, false, 0.0f, 1.0f, -1.0f, 10.0f, 0.0f,
     {-0.0706616501f, 0.0f, 0.000426206817f, 0.0f, -0.00706616501f, -0.0707106781f, -0.000852413634f, 0.0f, 0.01413233f, -0.0353553391f, 0.00170482727f, 0.0f, 0.506408492f, 0.573223305f, 0.494885518f, 1.0f},
     {-0.0975900073f, 0.0f, 0.000852413634f, -0.00975900073f, -0.0894427191f, -0.00170482727f, 0.0195180015f, -0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {1.0f, -2.0f, 4.0f, false, 0.0f, 1.0f, 2.0f, 10.0f, 2.0f,
     {-0.0706616501f, 0.0f, 0.000426206817f, 0.0f, -0.00706616501f, -0.0707106781f, -0.000852413634f, 0.0f, 0.01413233f, -0.0353553391f, 0.00170482727f, 0.0f, 0.506408492f, 0.573223305f, 0.494885518f, 1.0f},
     {-0.0975900073f, 0.0f, 0.000852413634f, -0.00975900073f, -0.0894427191f, -0.00170482727f, 0.0195180015f, -0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {1.0f, -2.0f, 4.0f, true, -0.3f, 2.5f, 10.0f, 2.59818807f, 2.33836927f,
     {0.514451663f, -0.283632139f, -0.0180973121f, -0.0390360029f, 0.307208132f, 0.567264279f, 0.0361946241f, 0.0780720058f, 0.0249911506f, 0.354540174f, 0.0300802594f, 0.0487950036f, 1.06278434f, 2.65908336f, 1.2813649f, 2.59682635f},
     {-0.0975900073f, 0.0f, 0.000852413634f, -0.00975900073f, -0.0894427191f, -0.00170482727f, 0.0195180015f, -0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {1.0f, -2.0f, 4.0f, true, -2.0f, -0.5f, 2.0f, 2.741522f, 2.0f,
     {0.0402930037f, -0.0537779799f, -0.0189852429f, -0.0390360029f, 0.0741843642f, 0.10755596f, 0.0379704859f, 0.0780720058f, 0.0270189312f, 0.0672224749f, 0.0265285359f, 0.0487950036f, 0.253378983f, 0.511962729f, 0.250353408f, 0.51349302f},
     {-0.0975900073f, 0.0f, 0.000852413634f, -0.00975900073f, -0.0894427191f, -0.00170482727f, 0.0195180015f, -0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}},
    {1.0f, -2.0f, 4.0f, true, 0.5f, 1.5f, 80.0f, 2.82842712f, 2.54558441f,
     {-0.24982666f, 0.0f, 0.000426206817f, 0.0f, -0.024982666f, -0.25f, -0.000852413634f, 0.0f, 0.0499653319f, -0.125f, 0.00170482727f, 0.0f, 0.775156006f, 0.125f, 0.494885518f, 1.0f},
     {-0.0975900073f, 0.0f, 0.000852413634f, -0.00975900073f, -0.0894427191f, -0.00170482727f, 0.0195180015f, -0.0447213595f, 0.00340965453f, 0.0f, 0.0f, 0.0f}}
};
static const Case* current;
static unsigned stage, normals3, normals2;
static const CEngineCamera* active_camera;
static CArray<CEngineScene*> scenes;

static void check(bool ok, const char* what)
{
    if (!ok) { fprintf(stderr, "00b4d370_TEST FAIL %s case %d\n", what, int(current - cases)); exit(1); }
}
static bool near_value(float actual, float wanted)
{
    return fabs(actual - wanted) < 0.0001 * (1.0 + fabs(wanted));
}
C3DVector& C3DVector::AccurateNormalise()
{
    float length = (float)sqrt(X*X + Y*Y + Z*Z);
    check(length > 0, "3D normal length");
    ++normals3;
    X /= length; Y /= length; Z /= length;
    return *this;
}
C2DVector& C2DVector::AccurateNormalise()
{
    float length = (float)sqrt(X*X + Y*Y);
    check(length > 0, "2D normal length");
    ++normals2;
    X /= length; Y /= length;
    return *this;
}
namespace NEngineInternal { CEngineLightingManager* GPLightingManager; }
CEngineLightingManager::CEngineLightingManager() : CEnginePrimitiveManager(scenes) {
    DiffuseVector.Initialise(current->light_x,current->light_y,current->light_z);
}
void CEngineShadowRenderer::BuildDerivedShadowMatriciesFromWorldToShadowMatrix() { check(stage++ == 0, "derived order"); }
void CEngineShadowRenderer::CalcClipVolume(const CEngineCamera& camera) { check(stage++ == 1 && &camera == active_camera, "clip camera"); }
CEngineShadowRenderer::CEngineShadowRenderer()
{
    CEngineCamera camera;
    active_camera = &camera;
    CameraViewMatrix.E11=CameraViewMatrix.E22=CameraViewMatrix.E33=1;
    CameraViewMatrix.E12=CameraViewMatrix.E13=CameraViewMatrix.E21=0;
    CameraViewMatrix.E23=CameraViewMatrix.E31=CameraViewMatrix.E32=0;
    CameraViewMatrix.E41=3; CameraViewMatrix.E42=5; CameraViewMatrix.E43=-4;
    SceneData.CameraPos.Initialise(2,-3,1);
    PerspectiveShadowsEnabled=current->perspective;
    PerspectiveInterpStart=current->interp_start; PerspectiveInterpEnd=current->interp_end;
    MaxShadowDistance=10; ForegroundBufferSpan=2;
    SceneData.ShadowFadeStart=current->fade;
    stage=normals3=normals2=0;
    UpdateShadowSpace(camera);
    check(stage==2 && normals3==28 && normals2==1, "call counts");
    const float magnitude = (float)sqrt(current->light_x*current->light_x + current->light_y*current->light_y + current->light_z*current->light_z);
    check(near_value(SceneData.ShadowLightVector.X,current->light_x/magnitude) &&
          near_value(SceneData.ShadowLightVector.Y,current->light_y/magnitude) &&
          near_value(SceneData.ShadowLightVector.Z,current->light_z/magnitude), "normalized light");
    CMatrix3x4 basis = CalcLocalWorldToBaseShadowSpace(SceneData.ShadowLightVector,20.0f,512.0f);
    const float actual_basis[] = {basis.E11,basis.E12,basis.E13,basis.E21,basis.E22,basis.E23,basis.E31,basis.E32,basis.E33,basis.E41,basis.E42,basis.E43};
    for (int i=0; i<12; ++i) check(near_value(actual_basis[i],current->base_matrix[i]), "basis element");
    const float inv = (float)(1.0 / sqrt(2.0));
    C3DVector tied(inv,inv,0.0f);
    CMatrix3x4 tie = CalcLocalWorldToBaseShadowSpace(tied,2.0f,2.0f);
    check(near_value(tie.E11,-inv) && near_value(tie.E21,inv) && near_value(tie.E32,1.0f), "equal absolute light axes");
    check(near_value(SceneData.ShadowFadeEnd,current->expected_end), "fade end");
    check(near_value(SceneData.ShadowFadeStart,current->expected_start), "fade start");
    for (unsigned i=0; i<16; ++i) {
        float value=SceneData.WorldToShadowBufferMatrix.Data[i/4][i%4];
        if (!near_value(value,current->matrix[i])) {
            fprintf(stderr,"matrix[%u] got %.7g expected %.7g\n",i,value,current->matrix[i]);
            check(false,"world-to-buffer matrix");
        }
    }
    active_camera=0;
}
int main()
{
    if (MATRIX34_INIT_ZERO != 0 || MATRIX34_INIT_IDENTITY != 1) return 2;
    CMatrix4x4 zero_matrix(MATRIX34_INIT_ZERO);
    CMatrix4x4 identity_matrix(MATRIX34_INIT_IDENTITY);
    for (int row=0; row<4; ++row) {
        for (int column=0; column<4; ++column) {
            if (zero_matrix.Data[row][column] != 0.0f) return 3;
            if (identity_matrix.Data[row][column] != (row==column ? 1.0f : 0.0f)) return 4;
        }
    }
    for(unsigned i=0; i<sizeof(cases)/sizeof(cases[0]); ++i) {
        current=&cases[i];
        CEngineLightingManager light;
        NEngineInternal::GPLightingManager=&light;
        CEngineShadowRenderer renderer;
    }
    puts("00b4d370_TEST PASS");
    return 0;
}

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CEnginePrimitiveRenderUtil::~CEnginePrimitiveRenderUtil() {}
CEnginePrimitiveManager::CEnginePrimitiveManager(CArray<CEngineScene*>& input) : SceneList(&input), Enable(true) {}
CEnginePrimitiveManager::~CEnginePrimitiveManager() {}
void CEnginePrimitiveManager::FrameStart() {}
void CEnginePrimitiveManager::FrameEnd() {}
void CEnginePrimitiveManager::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType) { abort(); }
void CEnginePrimitiveManager::RenderBoundingVolume(CEngineSubPrimitiveBase&) { abort(); }
ERendered CEnginePrimitiveManager::RenderPrimitiveToShadowBuffer(CEngineInternalPrimitiveBase&) { abort(); }
bool CEnginePrimitiveManager::PreloadPrimitive(CEngineInternalPrimitiveBase&,const C3DVector&,unsigned long) { abort(); }
void CEnginePrimitiveManager::Render2DPrimitive(CEngineInternalPrimitiveBase&,CEngineSubPrimitiveChain&,ESubPrimitiveType) { abort(); }
void CEnginePrimitiveManager::RenderNonsortedPrimitives() { abort(); }
void CEnginePrimitiveManager::AddStaticShadowData(CEngineInternalPrimitiveBase&,NEngineShadowRenderer::CShadowSceneContext&) { abort(); }
CEngineInternalPrimitiveBase* CEngineLightingManager::CreateInternalPrimitive(EEnginePrimitiveType) { abort(); }
void CEngineLightingManager::GetSupportedTypes(CEnginePrimitiveTypeList&) const { abort(); }
ERendered CEngineLightingManager::RenderPrimitive(CEngineInternalPrimitiveBase&,EEngineRenderLayer,CEngineSubPrimitiveChain&) { abort(); }
unsigned long CEngineLightingManager::PeekSceneFilterFlags() const { return 0; }
unsigned long CEngineShadowRenderer::PeekSceneFilterFlags() const { return 0; }
CEngineComponent::CEngineComponent() {}
CEngineComponent::~CEngineComponent() {}
void CEngineComponent::FrameStart(const CEngineComponentParams&) {}
void CEngineComponent::FrameEnd(const CEngineComponentParams&) {}
bool CEngineComponent::LoadNewScene(const CEngineComponentLoadNewSceneParams&) { return true; }
void CEngineComponent::Render(const CEngineComponentRenderParams&) {}
void CEngineComponent::PreLayerRender(const CEngineComponentRenderParams&) {}
void CEngineComponent::PostLayerRender(const CEngineComponentRenderParams&) {}
void CEngineComponent::WorldFrameUpdate(bool) {}
void CEngineComponent::PausedWorldFrameUpdate() {}
CCharString CEngineComponent::GetConsoleEnableFunctionName() { abort(); }
void CEngineComponent::OnReleaseDefaultPoolResources() {}
bool CEngineComponent::OnRestoreDefaultPoolResources() { return true; }
bool FABLE_FASTCALL GFAssertFailed(const char*,const char*,const char*,unsigned long) { abort(); }
CRenderStateCaptureBlock::CRenderStateCaptureBlock() {}
CRenderStateCaptureBlock::~CRenderStateCaptureBlock() {}
void CTexture::Uninitialise() {}