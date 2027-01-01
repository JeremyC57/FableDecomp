// Behaviour test for CCamera::GetAngleXZ (0x00A0C450), run on the row's own object: the camera's roll in turns from the rebuilt unrolled up vector.
// Expected values: geometry. The camera looks along a heading and a pitch; its up vector is the unrolled one turned about the view direction by the roll.
#include <cstdio>
#include <math.h>

class C3DVector { public: float X, Y, Z; C3DVector() {} C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) {} };
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
class CCamera {
public:
    C3DVector       WorldPosition;      // +0x00
    CRightHandedSet RHSet;              // +0x0C
    bool            HeightLocked, ViewVecZLocked;
    unsigned long   FOVFlags;
    float           HorizontalFOV, VerticalFOV, Zoom;
    float GetAngleXZ() const;           // the row
};

static bool Near(float a, float b) { return fabs(a - b) < 0.002f; }
static int g_fail;

static void Roll(double heading, double pitch, double roll)
{
    const double T = 6.283185307179586; double h = heading * T, p = pitch * T, r = roll * T;
    double f[3] = { sin(h) * cos(p), cos(h) * cos(p), sin(p) }, u[3] = { -sin(h) * sin(p), -cos(h) * sin(p), cos(p) };
    double s[3] = { f[1] * u[2] - f[2] * u[1], f[2] * u[0] - f[0] * u[2], f[0] * u[1] - f[1] * u[0] };
    CCamera c; c.WorldPosition = C3DVector(5.0f, 6.0f, 7.0f);
    c.RHSet.Forward = C3DVector((float)f[0], (float)f[1], (float)f[2]);
    c.RHSet.Up = C3DVector((float)(u[0] * cos(r) + s[0] * sin(r)), (float)(u[1] * cos(r) + s[1] * sin(r)), (float)(u[2] * cos(r) + s[2] * sin(r)));
    float got = c.GetAngleXZ();
    if (!Near(got, (float)fabs(roll))) { ++g_fail; std::printf("FAIL heading %g pitch %g roll %g: %g\n", heading, pitch, roll, got); }
}

int main()
{
    CCamera camera;
    camera.WorldPosition = C3DVector(0.0f, 0.0f, 0.0f);
    camera.RHSet.Forward = C3DVector(0.0f, 1.0f, 0.0f);
    camera.RHSet.Up = C3DVector(0.0f, 0.0f, 1.0f);              // unrolled: no roll
    float a = camera.GetAngleXZ();
    camera.RHSet.Up = C3DVector(1.0f, 0.0f, 0.0f);              // rolled a quarter turn
    float b = camera.GetAngleXZ();
    camera.RHSet.Up = C3DVector(0.0f, 0.0f, -1.0f);             // upside down: half a turn
    float c = camera.GetAngleXZ();
    camera.RHSet.Forward = C3DVector(1.0f, 0.0f, 0.0f);         // other heading, unrolled
    camera.RHSet.Up = C3DVector(0.0f, 0.0f, 1.0f);
    float d = camera.GetAngleXZ();
    static const double at[7][3] = { { 0.1, 0.05, 0.1 }, { 0.3, -0.1, 0.25 }, { 0.6, 0.2, 0.4 }, { 0.85, -0.2, 0.05 }, { 0.45, 0.12, -0.3 }, { 0.999, 0.01, 0.2 }, { 0.25, 0.0, 0.33 } };
    for (int i = 0; i < 7; ++i) Roll(at[i][0], at[i][1], at[i][2]);
    if (g_fail || !Near(a, 0.0f) || !Near(b, 0.25f) || !Near(c, 0.5f) || !Near(d, 0.0f)) {
        std::printf("00a0c450_TEST FAIL\n");
        return 1;
    }
    std::printf("00a0c450_TEST PASS\n");
    return 0;
}