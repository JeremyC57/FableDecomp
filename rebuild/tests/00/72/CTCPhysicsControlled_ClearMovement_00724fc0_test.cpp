// Behaviour test for 0x00724FC0 CTCPhysicsControlled::ResetMovementState: runs the row's own function.
#include <cstdio>
#include <cstring>
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
class CTCPhysicsControlled { public: virtual void ResetMovementState(); };
static unsigned char g_body[0xb0];
int main()
{
    for (int set = 0; set < 2; ++set) {
        std::memset(g_body, 0xff, sizeof(g_body)); g_body[0xa0] = set ? 0xff : 0x01;
        ((CTCPhysicsControlled*)g_body)->CTCPhysicsControlled::ResetMovementState();
        int i; for (i = 0; i < 0xb0; ++i) {
            bool cleared = (i >= 0x28 && i < 0x34) || (i >= 0x88 && i < 0x94);          // Velocity, ImpulseVelocity
            int want = cleared ? 0 : i == 0xa0 ? (set ? 0xfe : 0x02) : 0xff;            // ForcedMoveToPosSet off, ForcedMoveToPosUsePhysics on
            CHECK(g_body[i] == want);
        }
    }
    std::printf(g_failed ? "00724fc0_TEST FAIL\n" : "00724fc0_TEST PASS\n");
    return g_failed;
}
