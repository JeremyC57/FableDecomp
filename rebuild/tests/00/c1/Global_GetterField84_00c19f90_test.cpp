// Behaviour test of 0x00C19F90, run on the object of the unit: returns the unit size.
#define ROW "00c19f90"
#define PASS "GETTER_FIELD84_TEST PASS"
#include "../tests/00/c1/PKCDefaultFileManagerFixture.h"
static void Test()
{
    memset(g_raw, 0x33, sizeof g_raw); g_m.m_unitSize = 0x89abcdef; CHECK(Dirty(&g_m)->GetUnitSize() == 0x89abcdef); g_m.m_unitSize = 0; CHECK(Dirty(&g_m)->GetUnitSize() == 0); CHECK(g_m.m_nextKey == 0x33333333); ORDER("");
}
