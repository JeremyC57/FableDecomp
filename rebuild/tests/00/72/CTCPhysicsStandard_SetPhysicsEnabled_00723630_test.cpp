// Behaviour test for 0x00723630 CTCPhysicsStandard::EnablePhysics: runs the row's own function.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static int g_stands = 0; static const void* g_on = (void*)1; static const void* g_self = 0;
static int g_moves = 0; static bool g_moving = false; static unsigned char g_body[0x88];
class CTCPhysicsBase { public: void SetAsMoving(bool moving); void SetThingStandingOn(const CTCPhysicsBase* other) const; };
void CTCPhysicsBase::SetAsMoving(bool moving) { ++g_moves; g_moving = moving; CHECK(g_stands == 0); }
void CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase* other) const { ++g_stands; g_self = this; g_on = other; CHECK((g_body[0x84] & 0x30) == 0); }
class CTCPhysicsStandard { public: virtual void EnablePhysics(bool enabled); };
int main()
{
    CTCPhysicsStandard* self = (CTCPhysicsStandard*)g_body; std::memset(g_body, 0xff, sizeof(g_body)); g_body[0x85] = 0xfb;
    self->CTCPhysicsStandard::EnablePhysics(true);
    CHECK(g_body[0x85] == 0xff && g_body[0x84] == 0xcf && g_moves == 1 && g_moving && g_stands == 1 && g_self == g_body && g_on == 0);
    int i; for (i = 0x28; i < 0x34; ++i) CHECK(g_body[i] == 0);
    CHECK(g_body[0x27] == 0xff && g_body[0x34] == 0xff && g_body[0x3c] == 0xff);            // SetAsMoving is called for the moving bits
    std::memset(g_body, 0, sizeof(g_body)); g_body[0x84] = 0x30; g_body[0x85] = 0x04; g_body[0x28] = 9; g_body[0x3c] = 0x01;
    self->CTCPhysicsStandard::EnablePhysics(false);
    CHECK(g_body[0x85] == 0 && g_body[0x84] == 0x30 && g_body[0x28] == 9 && g_body[0x3c] == 0x02 && g_moves == 1 && g_stands == 1);
    std::printf(g_failed ? "00723630_TEST FAIL\n" : "00723630_TEST PASS\n");
    return g_failed;
}
