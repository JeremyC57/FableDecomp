// ---- CThingFilter_IsInFOV::operator()(const C3DVector&) 0x006A7270, on the copy in the row's own object ----------------------------------
// Not in the kit: the object leaves two names of an unnamed namespace open, and their hash changes with the build path. Run by hand.
// Fable.exe adds the squares of the offset as (Z*Z + X*X) + Y*Y. The sum decides at 0.01 whether a point counts as "at the eye" (always seen).
// For the four points of `edge` that sum is exactly 0.01f, so the cone decides; (Y*Y + X*X) + Z*Z is one unit in the last place less, and a
// point behind the camera would be seen. The results were read from Fable.exe in an emulator with the 53-bit precision the game runs with.
#include <stdlib.h>
#include <float.h>
struct FovFilter { V FromPos, Direction; float CosFOV, FOV; bool AngleTest3D; };
extern "C" bool __fastcall InFOVOfRow(const FovFilter* self, int, const V* pos);
#pragma comment(linker, "/alternatename:@InFOVOfRow@12=??RCThingFilter_IsInFOV@@QBE_NABVC3DVector@@@Z")
unsigned long GFastOneOverSqrtTable[128];
static void FillOneOverSqrtTable()                 // 8 mantissa bits of 1/sqrt, by the lowest exponent bit and 6 mantissa bits
{
    for (int i = 0; i < 128; ++i) {
        int exponent = (i >> 6) ? 127 : 126, result = (0x17c - exponent) >> 1;
        double x = std::ldexp(1.0 + ((i & 63) + 0.5) / 64.0, exponent - 127);
        GFastOneOverSqrtTable[i] = (unsigned long)((std::ldexp(1.0 / std::sqrt(x), 127 - result) - 1.0) * 256.0) & 0xff;
    }
}
static float FromBits(unsigned long bits) { float f; *(unsigned long*)&f = bits; return f; }
static bool Seen(const V& at, const V& direction, float cos_fov, bool angle_test_3d, const V& from)
{
    FovFilter filter; filter.FromPos = from; filter.Direction = direction; filter.CosFOV = cos_fov; filter.FOV = 0.0f; filter.AngleTest3D = angle_test_3d;
    return InFOVOfRow(&filter, 0, &at);
}
static bool ViewConeIsRight()
{
    static const unsigned long edge[4][3] = { { 0x3d486afe, 0x3db29716, 0x3aa644eb }, { 0x3d8597b8, 0x3d9b2c46, 0x3b057bd3 },
                                              { 0x3d861f81, 0x3d9ac531, 0x3967443c }, { 0x3d9cb36f, 0x3d83db18, 0x3a3085e5 } };
    _controlfp(_PC_53, _MCW_PC);
    FillOneOverSqrtTable();
    const V origin(0, 0, 0);
    for (int i = 0; i < 4; ++i) {
        V at(FromBits(edge[i][0]), FromBits(edge[i][1]), FromBits(edge[i][2])), ahead(at.X * 10, at.Y * 10, at.Z * 10), behind(at.X * -10, at.Y * -10, at.Z * -10);
        if (Seen(at, behind, 0.5f, true, origin)) { std::printf("point %d at the edge, behind the camera: seen\n", i); return false; }
        if (!Seen(at, ahead, 0.5f, true, origin)) { std::printf("point %d at the edge, ahead: not seen\n", i); return false; }
    }
    const V dir(0, 1, 0), from(100, 200, 300);
    if (!Seen(V(0.0625f, 0, 0), V(-1, 0, 0), 0.5f, true, origin)) return false;      // at the eye: always seen
    if (Seen(V(0.125f, 0, 0), V(-1, 0, 0), 0.5f, true, origin)) return false;        // no longer at the eye, and behind
    if (!Seen(V(100, 210, 300), dir, 0.9f, true, from) || Seen(V(100, 190, 300), dir, 0.9f, true, from)) return false;
    if (!Seen(V(105, 210, 300), dir, 0.85f, true, from) || Seen(V(105, 210, 300), dir, 0.95f, true, from)) return false;   // cos = 0.894
    if (Seen(V(100, 210, 310), dir, 0.9f, true, from) || !Seen(V(100, 210, 310), dir, 0.9f, false, from)) return false;    // height counts in 3D only
    if (!Seen(V(100, 200, 350), dir, -0.5f, true, from)) return false;               // straight up: cos 0
    for (int n = 0; n < 2000; ++n) {                  // any place and direction: the limit lies just below or just above the exact cosine
        double d[3], a[3], dd = 0, aa = 0, da = 0; int k;
        for (k = 0; k < 3; ++k) { d[k] = (rand() % 2001 - 1000) / 1000.0; a[k] = (rand() % 2001 - 1000) / 1000.0 * (1 + n % 40); }
        bool flat = (n & 1) != 0;
        V face((float)d[0], (float)d[1], (float)d[2]), point((float)(a[0] + 10), (float)(a[1] + 20), (float)(a[2] + 30));
        if (flat) a[2] = 0;
        for (k = 0; k < 3; ++k) { dd += d[k] * d[k]; aa += a[k] * a[k]; da += d[k] * a[k]; }
        if (aa < 0.05 || dd < 0.01) continue;
        double value = da / std::sqrt(aa);           // the filter does not divide by the length of Direction
        if (!Seen(point, face, (float)(value - 2e-4), !flat, V(10, 20, 30)) || Seen(point, face, (float)(value + 2e-4), !flat, V(10, 20, 30))) {
            std::printf("place %d: the limit is not at %f\n", n, value); return false;
        }
    }
    return true;
}
