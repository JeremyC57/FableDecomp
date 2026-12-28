// Behaviour test for 0x004E066C: COpinionOfHeroDef::operator= -- the base class first, then each member of its own
// It links the row's own object. Every byte of the object behind the base: copied where a member stands, untouched where none does; also the object assigned to itself.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* __fastcall Function(void* to, void* edx, const void* from);
#pragma comment(linker, "/alternatename:@Function@12=??4COpinionOfHeroDef@@QAEAAV0@ABV0@@Z")
static unsigned char g_to[68], g_from[sizeof g_to]; static const void* g_source; static int g_calls;
extern "C" void* __fastcall Base(void* to, void*, const void* from)
{
    ++g_calls; CHECK(to == g_to && from == g_source); if (from != to) for (int i = 0x20; i < (int)sizeof g_to; ++i) CHECK(g_to[i] == 0xAB);      // before any member
    memcpy(to, from, 0x20); return to;
}
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@Base@12")
int main()
{
    static const int member[][2] = { { 0x28, 4 }, { 0x2C, 1 }, { 0x30, 12 } };                               // offset and size of each run of members
    for (int seed = 1; seed < 200; seed += 7) {
        unsigned char want[sizeof g_to]; for (int i = 0; i < (int)sizeof g_to; ++i) { g_from[i] = (unsigned char)(i * 5 + seed); g_to[i] = want[i] = 0xAB; }
        memcpy(want, g_from, 0x20); for (int k = 0; k < (int)(sizeof member / sizeof *member); ++k) memcpy(want + member[k][0], g_from + member[k][0], member[k][1]);
        g_calls = 0; g_source = g_from; CHECK(Function(g_to, 0, g_from) == g_to && g_calls == 1); for (int i = 0; i < (int)sizeof g_to; ++i) if (g_to[i] != want[i]) { ++g_fails; printf("offset %x is %02x, expected %02x\n", i, g_to[i], want[i]); }
        g_source = g_to; CHECK(Function(g_to, 0, g_to) == g_to && g_calls == 2 && !memcmp(g_to, want, sizeof want));                       // to itself
    }
    printf(g_fails ? "004e066c_TEST FAIL\n" : "004e066c_TEST PASS\n");
    return g_fails ? 1 : 0;
}
