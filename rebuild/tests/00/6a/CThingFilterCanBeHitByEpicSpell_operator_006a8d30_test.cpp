// Links the row object: CThingFilter_CanBeHitByEpicSpell looks for the component 0x31 of the thing and asks the type of its current mode.
#include <stdio.h>
#include <string.h>
class CThing;
class CTCCreatureModeManager { public: class CModeBase; CModeBase& GetCurrentMode() const; };
static int g_asked, g_wrong; static long g_type;
struct Mode { virtual long a() { ++g_wrong; return 0; } virtual long Type() const { return g_type; } virtual long b() { ++g_wrong; return 0; } };
static Mode g_mode; static unsigned long g_manager = 0x01234560;
CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode() const { ++g_asked; if (this != (const void*)g_manager) ++g_wrong; return *(CModeBase*)&g_mode; }
static unsigned long g_thing[40], g_list[8] = { 0x10, 0x0BAD0000, 0x31, 0x01234560, 0x32, 0x0BAD0004, 0, 0x01234570 };
static void Fill() { g_thing[17] = (unsigned long)g_list; g_thing[18] = (unsigned long)(g_list + 6); }

class CThingFilter_CanBeHitByEpicSpell { public: bool operator()(const CThing&) const; };
#define CHECK(x) if (!(x)) { printf("006a8d30_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    CThingFilter_CanBeHitByEpicSpell filter; const CThing& thing = *(const CThing*)g_thing;
    Fill(); memset(&g_thing[8], 0xff, 36); g_thing[9] &= ~0x20000;             // every component but 0x31
    g_type = 0x40;
    CHECK(filter(thing) && g_asked == 0)
    memset(&g_thing[8], 0, 36); g_thing[9] = 0x20000;                          // 0x31 only
    CHECK(!filter(thing) && g_asked == 1)
    g_type = 0x41; CHECK(!filter(thing))
    g_type = 0x3f; CHECK(filter(thing))
    g_type = 0x42; CHECK(filter(thing) && g_asked == 4 && g_wrong == 0)
    g_type = 0x40; g_list[2] = 0x33; g_list[4] = 0x34; g_manager = 0x01234570; CHECK(!filter(thing) && g_asked == 5 && g_wrong == 0)      // no entry of the kind: the end of the map is read
    printf("006a8d30_TEST PASS\n");
    return 0;
}
