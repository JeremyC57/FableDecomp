// Leaf: ?SetupGamut@CEngineCamera@@AAEXXZ
// Flags: (none)
// Ego_d engine_camera.cpp, lines 218-262. FableWin confirms the point loop,
// its depth reset, and the distance from each normal to the transformed origin.
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_DEBUGSCRIPT_PASS26
#define FABLE_RETAIL_CENGINECAMERA_SETSTATE_CONTEXT_PASS26
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_PARTICLE_POINT
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_CENGINECAMERA_SCREENTOWORLD
#define FABLE_RETAIL_CPLANE_NORMAL_DISTANCE
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#include "engine/CEngineCamera.h"

void CEngineCamera::SetupGamut()
{
    C3DVector points[5];
    points[0].Initialise(0.0f, 0.0f, 0.0f);
    points[1].Initialise(CameraDesc.Window.TLX, CameraDesc.Window.TLY, CameraDesc.FarZPlane);
    points[2].Initialise(CameraDesc.Window.TLX + WindowWidth, CameraDesc.Window.TLY, CameraDesc.FarZPlane);
    points[3].Initialise(CameraDesc.Window.TLX + WindowWidth, CameraDesc.Window.TLY + WindowHeight, CameraDesc.FarZPlane);
    points[4].Initialise(CameraDesc.Window.TLX, CameraDesc.Window.TLY + WindowHeight, CameraDesc.FarZPlane);

    for (long c1 = 0; c1 < 5; ++c1) {
        TransformScreenXYLinearZToView(points[c1]);
        if (c1 > 0)
            points[c1].Z = CameraDesc.FarZPlane;
        else
            points[c1].Z = 0.0f;
        InverseViewTransform.TransformPoint(points[c1]);
    }

    LookVector.Initialise(0.0f, 0.0f, 1.0f);
    InverseViewTransform.TransformVector(LookVector);
    LookVector.AccurateNormalise();

    C3DVector frustrum_normal_top = (points[2] - points[0]) ^ (points[1] - points[0]);
    C3DVector frustrum_normal_right = (points[3] - points[0]) ^ (points[2] - points[0]);
    C3DVector frustrum_normal_bottom = (points[4] - points[0]) ^ (points[3] - points[0]);
    C3DVector frustrum_normal_left = (points[1] - points[0]) ^ (points[4] - points[0]);

    frustrum_normal_top.AccurateNormalise();
    frustrum_normal_right.AccurateNormalise();
    frustrum_normal_bottom.AccurateNormalise();
    frustrum_normal_left.AccurateNormalise();

    FrustrumPlanes[2].Initialise(frustrum_normal_top, frustrum_normal_top.Dot(points[0]));
    FrustrumPlanes[1].Initialise(frustrum_normal_right, frustrum_normal_right.Dot(points[0]));
    FrustrumPlanes[3].Initialise(frustrum_normal_bottom, frustrum_normal_bottom.Dot(points[0]));
    FrustrumPlanes[0].Initialise(frustrum_normal_left, frustrum_normal_left.Dot(points[0]));
}