// Behaviour test for 0x006E7FD0, CDefendingCombatantInfo::CProng::GetProngVector. It links the row's object.
// A copy of the prong vector (at +1) is turned by the angle about the axis (0, 0, 1); the prong itself does not change. C3DVector::Rotate 0x00A13C60 is the test's own.
#include <cstdio>
#include <cstring>

class C3DVector { public: float X, Y, Z; C3DVector() { } C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) { } C3DVector(const C3DVector& o) : X(o.X), Y(o.Y), Z(o.Z) { } void Rotate(const C3DVector& axis, float angle); };
static int g_calls; static float g_axis[3], g_angle;
void C3DVector::Rotate(const C3DVector& axis, float angle) { ++g_calls; g_axis[0] = axis.X; g_axis[1] = axis.Y; g_axis[2] = axis.Z; g_angle = angle; float x = X; X = -Y; Y = x; Z += 1.0f; }
class CDefendingCombatantInfo { public: class CProng { public: char Bytes[0x1c]; C3DVector GetProngVector(float angle) const; }; };
#define CHECK(x) if (!(x)) { std::printf("006e7fd0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CDefendingCombatantInfo::CProng prong, before;
    for (int i = 0; i < 50; ++i) {
        float v[3] = { 1.5f * i - 20.0f, 3.0f - i, 0.25f * i }, angle = 0.1f * i - 2.0f;
        std::memset(&prong, i, sizeof prong); std::memcpy(prong.Bytes + 1, v, 12); before = prong; g_calls = 0;
        C3DVector r = prong.GetProngVector(angle);
        CHECK(r.X == -v[1] && r.Y == v[0] && r.Z == v[2] + 1.0f)
        CHECK(g_calls == 1 && g_axis[0] == 0.0f && g_axis[1] == 0.0f && g_axis[2] == 1.0f && g_angle == angle)
        CHECK(std::memcmp(&prong, &before, sizeof prong) == 0)
    }
    std::printf("006e7fd0_TEST PASS\n");
    return 0;
}
