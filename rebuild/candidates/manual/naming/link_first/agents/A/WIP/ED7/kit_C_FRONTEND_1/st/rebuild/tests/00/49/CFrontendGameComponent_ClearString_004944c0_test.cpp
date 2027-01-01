// Behaviour test of 0x004944C0, run on the object of the unit 0x004963A0: the 128 letters and the position behind them become 0, every other byte stays
#define ROW "004944c0"
#define PASS "CFrontendGameComponent_ClearTextInput_004944c0_test PASS"
#include "../tests/00/49/CFrontendGameComponentInputFixture.h"
static void Test()
{
    Clear(); memcpy(g_want, g_c, SIZE); memset(g_want + TEXT, 0, 128); At(g_want, TEXT_POS) = 0; g_wantLog[0] = 0; RunClearString(g_c); Compare();
}
