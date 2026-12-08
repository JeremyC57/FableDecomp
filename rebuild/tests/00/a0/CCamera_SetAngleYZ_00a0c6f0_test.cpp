// Behaviour test for CCamera::SetAngleYZ (0x00A0C6F0): a copy of the row's logic on stand-alone types. The forward vector keeps its
// heading and takes the new pitch (unit length); the up vector becomes (up heading, new pitch, 1) -- retail's plain component store --
// and both are normalised (AccurateNormalise: divide by the length).
#include <stdio.h>
#include <math.h>
struct V { float X, Y, Z; };
static float AngleXY(const V& v)
{
    float a = (float)atan2(v.X, v.Y) * 0.15915494f;
    if (a < 0.0f || a >= 1.0f) { a = (float)fmod((double)a, 1.0); if (a < 0.0f) a += 1.0f; }
    return a;
}
static void FromAngles(V& v, float xy, float yz, float m)
{
    const double k = 6.283185307179586;
    float c = (float)cos(yz * k);
    v.X = m * c * (float)sin(xy * k); v.Y = m * c * (float)cos(xy * k); v.Z = m * (float)sin(yz * k);
}
static void Normalise(V& v) { float l = (float)sqrt(v.X * v.X + v.Y * v.Y + v.Z * v.Z); v.X /= l; v.Y /= l; v.Z /= l; }
struct Camera {
    V Up, Forward;
    void SetAngleYZ(float angle)
    {
        V forward, up;
        FromAngles(forward, AngleXY(Forward), angle, 1.0f);
        up.X = AngleXY(Up); up.Y = angle; up.Z = 1.0f;
        Up = up; Forward = forward;
        Normalise(Up); Normalise(Forward);
    }
};
static int Near(float a, float b) { return fabs(a - b) < 1e-4f; }

int main()
{
    int fails = 0;
    Camera c = { { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f } };      // looking along +Y (heading 0), up +Z
    c.SetAngleYZ(0.125f);                                            // pitch 45 degrees up
    if (!Near(c.Forward.X, 0.0f) || !Near(c.Forward.Y, 0.70710677f) || !Near(c.Forward.Z, 0.70710677f)) ++fails;
    // up = (0, 0.125, 1) normalised
    float l = (float)sqrt(0.125f * 0.125f + 1.0f);
    if (!Near(c.Up.X, 0.0f) || !Near(c.Up.Y, 0.125f / l) || !Near(c.Up.Z, 1.0f / l)) ++fails;
    Camera d = { { 1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };      // heading 0.25 (along +X)
    d.SetAngleYZ(0.0f);
    if (!Near(d.Forward.X, 1.0f) || !Near(d.Forward.Y, 0.0f) || !Near(d.Forward.Z, 0.0f)) ++fails;
    l = (float)sqrt(0.25f * 0.25f + 1.0f);
    if (!Near(d.Up.X, 0.25f / l) || !Near(d.Up.Y, 0.0f) || !Near(d.Up.Z, 1.0f / l)) ++fails;
    printf(fails ? "00a0c6f0_TEST FAIL\n" : "00a0c6f0_TEST PASS\n");
    return fails ? 1 : 0;
}