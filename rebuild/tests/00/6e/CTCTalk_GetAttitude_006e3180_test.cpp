// Links the row object: CTCTalk::GetAttitude: 10 while the current mode of the parent thing is 0x56, else the word at +0x18.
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

enum EConversationAttitude { NONE };
class CTCTalk { public: EConversationAttitude GetAttitude() const; };
#define CHECK(x) if (!(x)) { printf("006e3180_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long talk[8];
    for (int i = 0; i < 8; ++i) talk[i] = 20 + i;
    talk[1] = (unsigned long)g_thing;
    const CTCTalk* component = (const CTCTalk*)talk;
    Fill(); memset(&g_thing[8], 0xff, 36); g_thing[9] &= ~0x20000;             // every component but 0x31
    g_type = 0x56;
    CHECK(component->GetAttitude() == 26 && g_asked == 0)
    memset(&g_thing[8], 0, 36); g_thing[9] = 0x20000;                          // 0x31 only
    CHECK(component->GetAttitude() == 10 && g_asked == 1)
    g_type = 0x55; CHECK(component->GetAttitude() == 26)
    g_type = 0x57; CHECK(component->GetAttitude() == 26 && g_asked == 3 && g_wrong == 0)
    g_type = 0x56; g_list[2] = 0x33; g_list[4] = 0x34; g_manager = 0x01234570; CHECK(component->GetAttitude() == 10 && g_asked == 4 && g_wrong == 0)      // no entry of the kind: the end of the map is read
    printf("006e3180_TEST PASS\n");
    return 0;
}
