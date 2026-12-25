// Behaviour test for 0x00723A60 CTCPhysicsStandard::IsOnAnyStationarySurface: runs the row's own function through every branch.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static bool g_ground = false, g_mesh = false, g_immoveable = false; static void* g_standing = 0; static int g_things = 0;
static bool __fastcall OnGround(void*) { return g_ground; }
static bool __fastcall OnMesh(void*) { return g_mesh; }
static bool __fastcall Immoveable(void*) { return g_immoveable; }
static void* __fastcall StandingOn(void*) { ++g_things; return g_standing; }
class CTCPhysicsStandard { public: virtual bool IsOnAnyStationarySurface() const; };
int main()
{
    static void* table[99]; table[56] = (void*)OnGround; table[55] = (void*)OnMesh; static void* other[99]; other[52] = (void*)Immoveable; static void* things[64]; things[38] = (void*)StandingOn;
    static unsigned char body[0x88], thing[0x98], surface[0x98], physics[0x88]; *(void**)body = table; *(void**)(body + 4) = thing; *(void**)thing = things; *(void**)physics = other;
    const CTCPhysicsStandard* self = (const CTCPhysicsStandard*)body;
    CHECK(!self->CTCPhysicsStandard::IsOnAnyStationarySurface() && g_things == 0);          // in the air
    g_ground = true;  CHECK(self->CTCPhysicsStandard::IsOnAnyStationarySurface() && g_things == 0);
    g_ground = false; g_mesh = true;
    CHECK(self->CTCPhysicsStandard::IsOnAnyStationarySurface() && g_things == 1);           // a mesh that belongs to no thing
    g_standing = surface; CHECK(self->CTCPhysicsStandard::IsOnAnyStationarySurface());      // a thing without physics
    *(void**)(surface + 0x60) = physics; CHECK(self->CTCPhysicsStandard::IsOnAnyStationarySurface());   // it does not move
    physics[0x3c] = 1; CHECK(!self->CTCPhysicsStandard::IsOnAnyStationarySurface());        // it moves
    g_immoveable = true; CHECK(self->CTCPhysicsStandard::IsOnAnyStationarySurface());
    g_immoveable = false; physics[0x3c] = 2; CHECK(self->CTCPhysicsStandard::IsOnAnyStationarySurface());   // it moved before
    std::printf(g_failed ? "00723a60_TEST FAIL\n" : "CTCPhysicsStandard_00723a60_TEST PASS\n");
    return g_failed;
}
