// Behaviour test for 0x00CD4490 CCounter::CCounter: runs the row's own constructor from the row's object: one call of the world frame function, one word written.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
class CGameScriptInterfaceBase;
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
CGameScriptInterfaceBase* pDSTGame = (CGameScriptInterfaceBase*)g_game;
static int g_calls = 0; static long g_frame = 0;
static long __fastcall GetWorldFrame(void* self, int) { CHECK(self == g_game); ++g_calls; return g_frame; }
class CCounter { public: long RelevantWorldFrame; CCounter(); };      // the body is in the row's object
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never;
    g_slots[653] = (void*)GetWorldFrame;
    static const long frames[4] = { 0, 1, 123456, -1 };
    for (int n = 0; n < 4; ++n) {
        unsigned long memory[4]; std::memset(memory, 0xcc, sizeof(memory)); g_frame = frames[n]; g_calls = 0;
        CHECK((void*)new ((void*)(memory + 1)) CCounter == (void*)(memory + 1));
        CHECK(g_calls == 1 && (long)memory[1] == frames[n]);
        CHECK(memory[0] == 0xcccccccc && memory[2] == 0xcccccccc && memory[3] == 0xcccccccc);      // nothing else written
    }
    std::printf(g_failed ? "00cd4490_TEST FAIL\n" : "00cd4490_TEST PASS\n");
    return g_failed;
}
