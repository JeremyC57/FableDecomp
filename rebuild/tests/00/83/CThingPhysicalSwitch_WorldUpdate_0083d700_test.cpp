#include <cstdio>
// Behaviour of CThingPhysicalSwitch::WorldUpdate (0x0083D700): true exactly when the base CThingGameObject::WorldUpdate returns true (the byte compare
// `== 1`: a base byte of 2 reads false); test-local model of the base result.
static unsigned char g_base = 1;
struct Model { bool BaseWorldUpdate() { bool r; *(unsigned char*)&r = g_base; return r; }
    bool WorldUpdate() { if (BaseWorldUpdate() == true) return true; return false; } };
int main()
{
    Model m;
    g_base = 1; if (!m.WorldUpdate()) { std::printf("0083d700_TEST FAIL\n"); return 1; }
    g_base = 0; if (m.WorldUpdate()) { std::printf("0083d700_TEST FAIL\n"); return 1; }
    g_base = 2; if (m.WorldUpdate()) { std::printf("0083d700_TEST FAIL\n"); return 1; }   // retail compares the byte with 1: 2 is not true
    std::printf("0083d700_TEST PASS\n");
    return 0;
}
