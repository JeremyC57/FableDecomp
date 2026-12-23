// Behaviour test for NUISystem::CClickable::OnRightUnclicked (0x0055AD30); runs the row's own code on an object of 0x194 bytes with test class tables:
// slot 48 gets the state at +0x180, then slot 4 of the base at +4 gets event 0x1d.
#include "../src/compiled/00/55/CClickable_OnRightUnclicked_0055ad30.cpp"      // the row's own code
#include <cstdio>
#include <cstring>
static char g_log[256]; static char room[0x194];
static void Log(const char* what, void* self, long value) { char b[64]; std::sprintf(b, "%s+%lx:%lx;", what, (long)((char*)self - room), value); std::strcat(g_log, b); }
static void __fastcall ChangeStateStub(void* self, int, long state) { Log("state", self, state); }
static void __fastcall IgnoreEventStub(void* self, int, long event) { Log("ignore", self, event); }
static void* g_component[151]; static void* g_observer[6];     // class tables with one filled slot each: any other call crashes
#define CHECK(x) if (!(x)) { std::printf("0055ad30 FAIL: %s (%s)\n", #x, g_log); return 1; }
int main()
{
    g_component[48] = (void*)&ChangeStateStub; g_observer[4] = (void*)&IgnoreEventStub;
    *(void***)room = g_component; *(void***)(room + 4) = g_observer; *(long*)(room + 0x180) = 0x1234; *(long*)(room + 0x16c) = 0x77;
    ((NUISystem::CClickable*)room)->NUISystem::CClickable::OnRightUnclicked();
    CHECK(std::strcmp(g_log, "state+0:1234;ignore+4:1d;") == 0);
    std::printf("OK_0x0055ad30\n");
    return 0;
}
