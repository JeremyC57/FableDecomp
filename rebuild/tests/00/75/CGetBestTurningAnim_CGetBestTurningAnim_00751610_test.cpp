// Takes in the source of the row, whose class stands in the unnamed namespace of that file: CGetBestTurningAnim: the turn from the facing to the target as a part of a full circle, negative to the one side.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "../src/compiled/00/75/CGetBestTurningAnim_CGetBestTurningAnim_00751610.cpp"
C3DVector& C3DVector::AccurateNormalise() { float l = (float)sqrt(X * X + Y * Y + Z * Z); if (l > 0.0f) { X /= l; Y /= l; Z /= l; } return *this; }
static bool Near(float a, float b) { return a - b < 0.0005f && b - a < 0.0005f; }
#define CHECK(x) if (!(x)) { std::printf("00751610_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    struct Look { float angle, match; const void* anim; };
    CHECK(sizeof(CGetBestTurningAnim) == 12)
    for (int from = 0; from < 16; ++from) for (int to = 0; to < 16; ++to) {
        float a = from * 0.39269908f, b = to * 0.39269908f; unsigned char mem[12]; std::memset(mem, 0x55, 12);
        CGetBestTurningAnim* made = new (mem) CGetBestTurningAnim(C3DVector((float)sin(a) * 3.0f, (float)cos(a) * 3.0f, 5.0f), C3DVector((float)sin(b) * 7.0f, (float)cos(b) * 7.0f, -9.0f));
        const Look* look = (const Look*)made; int d = (to - from + 16) % 16; float want = d <= 8 ? d / 16.0f : (d - 16) / 16.0f;
        CHECK(look->match == 0.0f && look->anim == 0)
        CHECK(Near(look->angle, want) || (d == 8 && Near(look->angle, -want)))
    }
    unsigned char mem[12]; const Look* far_look = (const Look*)new (mem) CGetBestTurningAnim(C3DVector(1.0f, 0.0f, 0.0f), C3DVector(-1.0f, 0.0f, 0.0f)); CHECK(Near(far_look->angle, 0.5f) || Near(far_look->angle, -0.5f))
    std::printf("00751610_TEST PASS\n");
    return 0;
}
