// Behaviour test for NUISystem::CClickable::OnDeactivate (0x0055AF30); runs the row's own code on an object of 0x194 bytes with a test class table: the
// base function first, both click flags cleared and nothing else, then slot 4 of the base at +4 gets the events 0x1c and 0x1d.
#define protected public                                   // the function is protected
#include "../src/compiled/00/55/CClickable_OnDeactivate_0055af30.cpp"      // the row's own code
#include <cstdio>
#include <cstring>
static char g_log[256]; static char room[0x194];
static void Log(const char* what, void* self, long value) { char b[64]; std::sprintf(b, "%s+%lx:%lx;", what, (long)((char*)self - room), value); std::strcat(g_log, b); }
static void __fastcall ChangeStateStub(void* self, int, long state) { Log("state", self, state); }
static void __fastcall IgnoreEventStub(void* self, int, long event) { Log("ignore", self, event); }
static void* g_component[151]; static void* g_observer[6];     // class tables with one filled slot each: any other call crashes
#define CHECK(x) if (!(x)) { std::printf("0055af30 FAIL: %s (%s)\n", #x, g_log); return 1; }
namespace NUISystem { void CHoverable::OnDeactivate() { Log("base", this, room[0x170] * 0x100 + room[0x184]); } }
int main()
{
    char before[0x194]; std::memset(room, 0x55, sizeof room); g_observer[4] = (void*)&IgnoreEventStub; *(void***)room = g_component; *(void***)(room + 4) = g_observer;
    std::memcpy(before, room, sizeof room); before[0x170] = before[0x184] = 0;
    ((NUISystem::CClickable*)room)->NUISystem::CClickable::OnDeactivate();
    CHECK(std::strcmp(g_log, "base+0:5555;ignore+4:1c;ignore+4:1d;") == 0 && std::memcmp(room, before, sizeof room) == 0);
    std::printf("0055af30_TEST PASS\n");
    return 0;
}
