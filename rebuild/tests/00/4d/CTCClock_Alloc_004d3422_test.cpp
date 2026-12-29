// Behaviour test for 0x004D3422 CTCClock::Alloc(CThing&), linked with the row's object: 0x14 bytes, the constructor on them with the thing; no
// memory: no constructor and a null result.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CThing { public: int id; };
class CTCBase;
class CTCClock { public: CTCClock(CThing& thing); static CTCBase* __fastcall Alloc(CThing& thing); };
static unsigned char g_block[64]; static bool g_full = false; static unsigned int g_size = 0; static int g_news = 0, g_ctors = 0; static const void *g_this = 0, *g_thing = 0;
void* __cdecl operator new(unsigned int size) { ++g_news; g_size = size; return g_full ? 0 : g_block; }
CTCClock::CTCClock(CThing& thing) { ++g_ctors; g_this = this; g_thing = &thing; }
int main()
{
    CThing thing;
    CTCBase* clock = CTCClock::Alloc(thing);
    CHECK((void*)clock == (void*)g_block); CHECK(g_news == 1 && g_size == 0x14); CHECK(g_ctors == 1 && g_this == g_block && g_thing == &thing);
    g_full = true;
    clock = CTCClock::Alloc(thing);
    CHECK(clock == 0); CHECK(g_news == 2 && g_ctors == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("004d3422_TEST PASS\n");
    return 0;
}
