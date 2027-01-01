// Behaviour test of 0x00495FE0, run on the object of the unit 0x004963A0: every mode from -3 to 20, compared with a second statement of the rules: every byte of the component and every call in its order
#define ROW "00495fe0"
#define PASS "CFrontendGameComponent_SetMode_00495fe0_test PASS"
#include "../tests/00/49/CFrontendGameComponentInputFixture.h"
static void Test()
{
    for (long mode = -3; mode <= 20; ++mode) { Clear(); memcpy(g_want, g_c, SIZE); RefSetMode(g_want, mode); strcpy(g_wantLog, g_log); g_log[0] = 0; RunSetMode(g_c, 0, mode); Compare(); }
}
