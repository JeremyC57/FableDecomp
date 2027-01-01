// Behaviour test of 0x00494680, run on the object of the unit 0x004963A0: 0 to 30 names with every scroll offset from 0 to 32; an offset behind the end gives 8
#define ROW "00494680"
#define PASS "00494680_TEST PASS"
#include "../tests/00/49/CFrontendGameComponentInputFixture.h"
static void Test()
{
    for (long count = 0; count <= 30; ++count) for (long offset = 0; offset <= 32; ++offset) {
        Clear(); List(g_c, WORLDS, count); At(g_c, WORLDS_OFFSET) = offset; memcpy(g_want, g_c, SIZE); g_wantLog[0] = 0; long left = count - offset;
        CHECK(MaxWorld(g_c) == (left >= 0 && left <= 8 ? left : 8)); Compare();
    }
}
