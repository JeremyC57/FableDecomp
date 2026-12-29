// Behaviour test for 0x00A73CE0 CPhysicsMesh::HasNavigationLineListInfo() const: the flag at +0x0C, linked with the row object.
#include <cstdio>
class CPhysicsMesh { public: bool HasNavigationLineListInfo() const; };       // the row

int main()
{
    unsigned char w[0x20]; int i; for (i = 0; i < 0x20; ++i) w[i] = 1;
    w[0x0c] = 0; bool ok = !((CPhysicsMesh*)w)->HasNavigationLineListInfo();
    for (i = 0; i < 0x20; ++i) w[i] = 0;
    w[0x0c] = 1; ok &= ((CPhysicsMesh*)w)->HasNavigationLineListInfo();
    std::printf(ok ? "OK_00a73ce0\n" : "00a73ce0_TEST FAIL\n");
    return ok ? 0 : 1;
}
