// Behaviour test for 0x0057A5A5, on the row's own source: CTCHeroStats::ResetDeathRecoverMarkerNameToDefault() assigns the default name to the marker
//   name (+0x170). The default is a variable of an unnamed namespace, so the test includes the source instead of linking the object.
#include "../src/compiled/00/57/Destval_CFlash_0057a5a5.cpp"
#include <stdio.h>
#include <string.h>
static int g_assigned; static const CCharString* g_from; static CCharString* g_to;
CCharString::CCharString() { }
CCharString::~CCharString() { }
const CCharString& CCharString::operator=(const CCharString& other) { ++g_assigned; g_to = this; g_from = &other; return *this; }
namespace { CCharString DEFAULT_DEATH_RECOVERY_MARKER_NAME; }

int main()
{
    int fails = 0; static unsigned char stats[0x200]; memset(stats, 0x5A, sizeof stats);
    ((CTCHeroStats*)stats)->ResetDeathRecoverMarkerNameToDefault();
    if (g_assigned != 1 || (unsigned char*)g_to != stats + 0x170 || g_from != &DEFAULT_DEATH_RECOVERY_MARKER_NAME) fails |= 1;
    for (int i = 0; i < 0x200; ++i) if (stats[i] != 0x5A) fails |= 2;
    printf(fails ? "0057a5a5_TEST FAIL %d\n" : "0057a5a5_TEST PASS\n", fails);
    return fails;
}
