// Behaviour test for 0x00880800 CTCPhysicsBase::HasCollidedWithThingAt: runs the row's own function.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void* g_info = 0; static void* g_asked = 0; static bool g_answer = false; static int g_tests = 0; static const void* g_seen[4];
static void* __fastcall MeshInfo(void* self) { g_asked = self; return g_info; }
class C3DVector; class CPhysicsCollideResponse;
class CTCPhysicsBase { protected: bool HasSphereSphereCollidedAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const;
    public: virtual bool HasCollidedWithThingAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const; };
bool CTCPhysicsBase::HasSphereSphereCollidedAt(const CTCPhysicsBase& other, const C3DVector& pos, CPhysicsCollideResponse& response) const
{ ++g_tests; g_seen[0] = this; g_seen[1] = &other; g_seen[2] = &pos; g_seen[3] = &response; return g_answer; }
int main()
{
    static void* table[97]; table[93] = (void*)MeshInfo; static unsigned char body[0x40], other[0x40], info[4]; static float pos[3], response[7]; *(void**)other = table;
    const CTCPhysicsBase* self = (const CTCPhysicsBase*)body; const CTCPhysicsBase& o = *(const CTCPhysicsBase*)other; const C3DVector& p = *(const C3DVector*)pos; CPhysicsCollideResponse& r = *(CPhysicsCollideResponse*)response;
    g_info = info; g_answer = true;
    CHECK(!self->CTCPhysicsBase::HasCollidedWithThingAt(o, p, r) && g_asked == other && g_tests == 0);      // the other body has a mesh
    g_info = 0;
    CHECK(self->CTCPhysicsBase::HasCollidedWithThingAt(o, p, r) && g_tests == 1);
    CHECK(g_seen[0] == body && g_seen[1] == other && g_seen[2] == pos && g_seen[3] == response);
    g_answer = false;
    CHECK(!self->CTCPhysicsBase::HasCollidedWithThingAt(o, p, r) && g_tests == 2);
    std::printf(g_failed ? "00880800_TEST FAIL\n" : "00880800_TEST PASS\n");
    return g_failed;
}
