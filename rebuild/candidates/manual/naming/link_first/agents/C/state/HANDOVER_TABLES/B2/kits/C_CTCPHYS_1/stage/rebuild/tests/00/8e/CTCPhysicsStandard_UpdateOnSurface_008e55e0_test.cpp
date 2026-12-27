// Behaviour test for 0x008E55E0 CTCPhysicsStandard::UpdateOnSurface: runs the row's own function.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
class CThing;
static int g_stands = 0; static const void* g_on = (void*)1; static const void* g_self = 0;
static bool g_meshIn, g_groundIn, g_meshOut, g_groundOut; static const void* g_things = 0; static const void* g_pos = 0;
class CTCPhysicsBase { public: void SetThingStandingOn(const CTCPhysicsBase* other) const; };
void CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase* other) const { ++g_stands; g_self = this; g_on = other; }
static unsigned char g_other[0x88];
class CTCPhysicsStandard { protected: void GetOnSurfaceParameters(std::vector<CThing*>& things, bool& onMesh, bool& onGround, C3DVector& pos, CTCPhysicsBase*& on) const;
    virtual void UpdateOnSurface(std::vector<CThing*>& things, C3DVector& pos); friend struct Access; };
void CTCPhysicsStandard::GetOnSurfaceParameters(std::vector<CThing*>& things, bool& onMesh, bool& onGround, C3DVector& pos, CTCPhysicsBase*& on) const
{ CHECK(on == 0); g_meshIn = onMesh; g_groundIn = onGround; g_things = &things; g_pos = &pos; onMesh = g_meshOut; onGround = g_groundOut; on = (CTCPhysicsBase*)g_other; }
struct Access { static void Run(void* body, void* things, void* pos) { ((CTCPhysicsStandard*)body)->CTCPhysicsStandard::UpdateOnSurface(*(std::vector<CThing*>*)things, *(C3DVector*)pos); } };
int main()
{
    static unsigned char body[0x88]; static void* things[3]; static float pos[3];
    for (int m = 0; m < 16; ++m) {
        g_meshOut = (m & 1) != 0; g_groundOut = (m & 2) != 0; body[0x84] = (unsigned char)(0xcf | (m & 4 ? 0x20 : 0) | (m & 8 ? 0x10 : 0));
        Access::Run(body, things, pos);
        CHECK(g_things == things && g_pos == pos && g_meshIn == ((m & 4) != 0) && g_groundIn == ((m & 8) != 0));
        CHECK(body[0x84] == (0xcf | (g_meshOut ? 0x20 : 0) | (g_groundOut ? 0x10 : 0)));
        CHECK(g_stands == m + 1 && g_self == body && g_on == (g_groundOut ? (void*)0 : (void*)g_other));    // on the ground: on no thing
    }
    std::printf(g_failed ? "008e55e0_TEST FAIL\n" : "008e55e0_TEST PASS\n");
    return g_failed;
}
