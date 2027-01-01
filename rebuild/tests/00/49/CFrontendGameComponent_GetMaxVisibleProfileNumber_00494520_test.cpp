// Behaviour test of 0x00494520, run on the object of the unit 0x004963A0: 0 to 30 names with every scroll offset from 0 to 32; an offset behind the end gives 8
#define ROW "00494520"
#define PASS "00494520_TEST PASS"
#include "../tests/00/49/CFrontendGameComponentInputFixture.h"
static void Test()
{
    for (long count = 0; count <= 30; ++count) for (long offset = 0; offset <= 32; ++offset) {
        Clear(); List(g_c, PROFILES, count); At(g_c, PROFILES_OFFSET) = offset; memcpy(g_want, g_c, SIZE); g_wantLog[0] = 0; long left = count - offset;
        CHECK(MaxProfile(g_c) == (left >= 0 && left <= 8 ? left : 8)); Compare();
    }
}
