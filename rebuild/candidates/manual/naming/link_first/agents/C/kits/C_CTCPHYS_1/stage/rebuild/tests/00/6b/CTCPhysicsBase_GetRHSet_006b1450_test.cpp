// Behaviour test for 0x006B1450 CTCPhysicsBase::GetRHSet(float): runs the row's own function: a copy of the default set, whatever the argument.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
class CRightHandedSet { public: float v[6]; CRightHandedSet() { } CRightHandedSet(const CRightHandedSet& o) { std::memcpy(v, o.v, sizeof(v)); } };
class CTCPhysicsBase { protected: static CRightHandedSet DummyRHSet; public: virtual CRightHandedSet GetRHSet(float interpolation) const; friend struct Access; };
CRightHandedSet CTCPhysicsBase::DummyRHSet;
struct Access { static CRightHandedSet& Set() { return CTCPhysicsBase::DummyRHSet; } };
int main()
{
    static unsigned char body[0x40]; int i; for (i = 0; i < 6; ++i) Access::Set().v[i] = 1.5f * (i + 1);
    CRightHandedSet a = ((const CTCPhysicsBase*)body)->CTCPhysicsBase::GetRHSet(0.25f);
    for (i = 0; i < 6; ++i) CHECK(a.v[i] == 1.5f * (i + 1));
    Access::Set().v[5] = -2.0f;
    CRightHandedSet b = ((const CTCPhysicsBase*)body)->CTCPhysicsBase::GetRHSet(1.0f);
    CHECK(b.v[5] == -2.0f && a.v[5] == 9.0f && Access::Set().v[0] == 1.5f);
    std::printf(g_failed ? "006b1450_TEST FAIL\n" : "006b1450_TEST PASS\n");
    return g_failed;
}
