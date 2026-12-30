// Links the row's object: std::_Construct(p, value) for CVsyncCallbackTimer::CPendingQuery: the four words of the value at the place that the placement operator new gives (bound here), nothing beside them, and nothing when it
// gives no place.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_news = 0; static size_t g_size = 0; static void *g_at = 0; static bool g_none = false;
void* __cdecl operator new(size_t size, void* at) { ++g_news; g_size = size; g_at = at; return g_none ? 0 : at; }
extern "C" void __fastcall Row(void* at, const void* value);
#pragma comment(linker, "/alternatename:@Row@8=??$_Construct@UCPendingQuery@CVsyncCallbackTimer@@U12@@std@@YIXPAUCPendingQuery@CVsyncCallbackTimer@@ABU12@@Z")
int main()
{
    unsigned long mem[8], want[8], value[4] = { 0x01020304, 0xFFFFFFFF, 0, 0x7F7F7F7F }, was[4]; std::memcpy(was, value, 16); std::memset(mem, 0x5A, sizeof(mem)); std::memset(want, 0x5A, sizeof(want));
    g_none = true; Row(mem + 2, value); CHECK(std::memcmp(mem, want, sizeof(mem)) == 0 && g_news == 1);
    g_none = false; std::memcpy(want + 2, value, 16); Row(mem + 2, value); CHECK(std::memcmp(mem, want, sizeof(mem)) == 0 && std::memcmp(was, value, 16) == 0 && g_news == 2 && g_size == 16 && g_at == mem + 2);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009f7890_TEST PASS\n");
    return 0;
}
