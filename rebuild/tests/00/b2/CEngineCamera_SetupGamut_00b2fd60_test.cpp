#include <math.h>
#include <stdio.h>
#include <stdlib.h>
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

static void check(bool condition, const char* what)
{
    if (!condition) {
        fprintf(stderr, "00b2fd60_TEST FAIL %s\n", what);
        exit(1);
    }
}

static bool near_value(float a, float b)
{
    return fabs(a - b) < 0.0001f;
}

static unsigned normal_count, plane_count;
static float magnitudes[5];
static const CPlane* planes[4];

C3DVector& C3DVector::AccurateNormalise()
{
    check(normal_count < 5, "extra normalisation");
    float length = (float)sqrt(X * X + Y * Y + Z * Z);
    check(length > 0.0f, "degenerate vector");
    magnitudes[normal_count++] = length;
    X /= length;
    Y /= length;
    Z /= length;
    return *this;
}

bool CPlane::Initialise(const C3DVector& normal, float distance)
{
    check(plane_count < 4, "extra plane");
    planes[plane_count++] = this;
    Normal = normal;
    Distance = distance;
    return true;
}

// Construct the shared camera normally. These component functions supply its test vtable.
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
unsigned long CEngineCamera::PeekSceneFilterFlags() const { return 0; }

CEngineCamera::CEngineCamera(bool rotate)
{
    WindowWidth = 8.0f;
    WindowHeight = 4.0f;
    CameraDesc.Window.TLX = 10.0f;
    CameraDesc.Window.TLY = 20.0f;
    WindowCenterX = rotate ? 12.0f : 14.0f;
    WindowCenterY = rotate ? 21.0f : 22.0f;
    OneOverHalfWindowWidth = 0.25f;
    OneOverHalfWindowHeight = 0.5f;
    CameraDesc.FarZPlane = rotate ? 3.0f : 2.0f;
    CMatrix3x4& m = InverseViewTransform;
    m.E11 = rotate ? 0.0f : 1.0f;
    m.E12 = 0.0f;
    m.E13 = rotate ? -1.0f : 0.0f;
    m.E21 = 0.0f;
    m.E22 = 1.0f;
    m.E23 = 0.0f;
    m.E31 = rotate ? 1.0f : 0.0f;
    m.E32 = 0.0f;
    m.E33 = rotate ? 0.0f : 1.0f;
    m.E41 = 5.0f;
    m.E42 = -3.0f;
    m.E43 = 7.0f;
    normal_count = plane_count = 0;
    SetupGamut();
    check(normal_count == 5 && plane_count == 4, "call counts");
    check(near_value(magnitudes[0], 1.0f), "input look length");
    check(near_value(LookVector.X, m.E31) && near_value(LookVector.Y, 0.0f) &&
          near_value(LookVector.Z, m.E33), "world look direction");

    // Plane normals come from x=left*z, x=right*z, y=top*z, y=bottom*z.
    const float world_slopes[] = {
        rotate ? 0.5f : 1.0f, rotate ? 1.5f : 1.0f,
        rotate ? 0.5f : 1.0f, rotate ? 1.5f : 1.0f
    };
    const int call_order[] = {2, 1, 3, 0};
    for (int p = 0; p < 4; ++p) {
        int index = call_order[p];
        const CPlane& plane = FrustrumPlanes[index];
        check(planes[p] == &plane, "plane order");
        float x = index == 0 ? 1.0f : (index == 1 ? -1.0f : 0.0f);
        float y = index == 3 ? 1.0f : (index == 2 ? -1.0f : 0.0f);
        float z = world_slopes[index];
        float length = (float)sqrt(1.0f + z*z);
        float nx = (rotate ? z : x) / length;
        float ny = y / length;
        float nz = (rotate ? -x : z) / length;
        check(near_value(magnitudes[p + 1], 2.0f * CameraDesc.FarZPlane * CameraDesc.FarZPlane * length),
              "corner depths before normalisation");
        check(near_value(plane.Normal.X, nx) && near_value(plane.Normal.Y, ny) &&
              near_value(plane.Normal.Z, nz), "plane direction");
        check(near_value(plane.Distance, 5.0f*nx - 3.0f*ny + 7.0f*nz), "origin depth and world translation");
    }
}
int main()
{
    CEngineCamera centred(false);
    CEngineCamera rotated(true);
    puts("00b2fd60_TEST PASS");
    return 0;
}