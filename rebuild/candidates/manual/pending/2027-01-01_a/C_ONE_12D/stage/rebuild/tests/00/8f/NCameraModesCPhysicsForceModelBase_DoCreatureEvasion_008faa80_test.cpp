// Behaviour test of 0x008FAA80 NCameraModes::CPhysicsForceModelBase::DoCreatureEvasion, which includes the source of the row (it reads a table of an unnamed
// namespace, whose symbol changes with the path): the thing the camera looks at pushes the camera away. Its point (focal X and Y at the camera's height) gives
// 50 / distance at the camera and a tenth of a unit along each axis; the answer is ten times each difference. Images at retail offsets: model LinkedState
// +0x04, Owner +0xA4, thing +0x64 appearance.
#include "008faa80.cpp"
#include <stdio.h>
#include <math.h>
#include <string.h>
namespace { extern const C3DVector UnitSet[4] = { C3DVector(0,0,0), C3DVector(1,0,0), C3DVector(0,1,0), C3DVector(0,0,1) }; }
static int g_bad;
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static unsigned char g_model[0x100], g_state[0x80], g_owner[0x80], g_thing[0x200], g_look[0x80];
static C3DVector g_focal(0, 0, 0); static int g_asked, g_focals;
namespace NCameraModes { const CThingGameObject* CBase::GetObservedThing() const { ++g_asked; WANT((const void*)this == g_owner); return (const CThingGameObject*)g_thing; } }
C3DVector NGraphicAppearance::CTCGraphicAppearance::GetCameraFocalPos(float at) const { ++g_focals; WANT((const void*)this == g_look && at == 1.0f); return g_focal; }
static double At(const C3DVector& p, int axis, const C3DVector& c)
{
    double x = p.X + (axis == 1 ? 0.1 : 0) - c.X, y = p.Y + (axis == 2 ? 0.1 : 0) - c.Y, z = p.Z + (axis == 3 ? 0.1 : 0) - c.Z; return 50.0 / sqrt(x * x + y * y + z * z);
}
static void Run(const C3DVector& camera, const C3DVector& focal)
{
    memset(g_model, 0x33, sizeof g_model); *(void**)(g_model + 4) = g_state; *(void**)(g_model + 0xa4) = g_owner; *(void**)(g_thing + 0x64) = g_look;
    memcpy(g_state, &camera, 12); g_focal = focal; g_asked = g_focals = 0;
    NCameraModes::CPhysicsForceModelBase* model = (NCameraModes::CPhysicsForceModelBase*)g_model;
    C3DVector push = model->NCameraModes::CPhysicsForceModelBase::DoCreatureEvasion();
    C3DVector point(focal.X, focal.Y, camera.Z); const float got[3] = { push.X, push.Y, push.Z };
    for (int i = 0; i < 3; ++i) { double want = 10 * (At(camera, i + 1, point) - At(camera, 0, point)); WANT(fabs(got[i] - want) <= 1e-3 * (fabs(want) + 1)); }
    WANT(g_asked == 1 && g_focals == 1);
}
int main()
{
    Run(C3DVector(10, 20, 5), C3DVector(13, 24, 50)); Run(C3DVector(-3, 2, 1), C3DVector(-1, -4, -7)); Run(C3DVector(0, 0, 0), C3DVector(2, 0, 0)); Run(C3DVector(1, 1, 9), C3DVector(1, -2, 9));
    printf(g_bad ? "008faa80_TEST FAIL\n" : "008faa80_TEST PASS\n");
    return g_bad ? 1 : 0;
}
