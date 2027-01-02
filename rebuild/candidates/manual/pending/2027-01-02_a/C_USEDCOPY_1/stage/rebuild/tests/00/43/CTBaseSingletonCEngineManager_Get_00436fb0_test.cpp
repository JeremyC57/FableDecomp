// Behaviour test of 0x00436FB0, CTBaseSingleton<CEngineManager>::Get(), run on the row's own object.
// Expected from the code of Fable.exe: when PClass has its object, that one is returned and nothing else happens. Else new(0x14), the class table, a list node of malloc(0xC) that points to itself twice,
// three zeros for the vector, and CCountedPointer::Reset: an old count block loses one reference (at zero its function runs on its data and the block is freed), a new block of 12 bytes gets count 1, the
// destroy function and the object. Without memory for the object there is no block and the pointer stays 0. The destroy function deletes the object through slot 0 of its class table (0x00437020), which
// calls ~CEngineManager and frees the object when bit 0 of the flag is set.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
typedef unsigned long D;
struct Counted { D* Data; D* Info; };
extern "C" D* __fastcall Get();
#pragma comment(linker, "/alternatename:@Get@0=?Get@?$CTBaseSingleton@VCEngineManager@@@@SIAAVCEngineManager@@XZ")
extern "C" void* const ManagerTable[1];
#pragma comment(linker, "/alternatename:_ManagerTable=??_7CEngineManager@@6B@")
extern "C" Counted ThePointer; Counted ThePointer;
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A=_ThePointer")
static char g_log[60]; static D g_object[7], g_info[5], g_node[5], g_old[3]; static bool g_noObject, g_noInfo; static int g_on;
static void Log(char c) { int n = strlen(g_log); if (n < 58) { g_log[n] = c; g_log[n + 1] = 0; } }
void* __cdecl operator new(unsigned int size)
{
    if (size == 0x14) { Log('O'); return g_noObject ? 0 : g_object + 1; }
    CHECK(size == 0xC && ThePointer.Data == (g_noObject ? 0 : g_object + 1)); Log('I'); return g_noInfo ? 0 : g_info + 1;
}
void __cdecl operator delete(void* p) { Log(p == g_object + 1 ? 'o' : p == g_old ? 'x' : '?'); }
extern "C" void* __cdecl malloc(unsigned int size) { static char own[60000]; static unsigned int at; if (g_on) { CHECK(size == 0xC); Log('N'); return g_node + 1; } void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void*) { if (g_on) Log('?'); }
extern "C" void __fastcall StubGone(D* manager) { CHECK(manager == g_object + 1); Log('~'); }
#pragma comment(linker, "/alternatename:??1CEngineManager@@UAE@XZ=@StubGone@4")
static void __fastcall OldGone(void* data) { CHECK(data == (void*)0x4321 && g_old[0] == 0); Log('z'); }
typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
typedef void (__fastcall* Destroy)(void* data);
static void Run(const char* log, D* data, D* info)
{
    int i; for (i = 0; i < 7; ++i) g_object[i] = 0x5A000000 + i; for (i = 0; i < 5; ++i) { g_info[i] = 0x5B000000 + i; g_node[i] = 0x5C000000 + i; }
    ThePointer.Data = data; ThePointer.Info = info; g_log[0] = 0; g_on = 1;
    char* level = (char*)_alloca(16); D* got = Get(); int moved = level - (char*)_alloca(16); g_on = 0;
    CHECK(moved == 16); CHECK(!strcmp(g_log, log)); CHECK(got == ThePointer.Data); if (strcmp(g_log, log)) printf("%s instead of %s\n", g_log, log);
    if (data) { CHECK(got == data && ThePointer.Info == info); return; }
    CHECK(got == (g_noObject ? 0 : g_object + 1)); CHECK(ThePointer.Info == (g_noObject || g_noInfo ? 0 : g_info + 1));
    if (!g_noObject) {
        CHECK(g_object[1] == (D)ManagerTable && g_object[2] == (D)(g_node + 1) && !g_object[3] && !g_object[4] && !g_object[5] && g_object[0] == 0x5A000000 && g_object[6] == 0x5A000006);
        CHECK(g_node[1] == (D)(g_node + 1) && g_node[2] == (D)(g_node + 1) && g_node[0] == 0x5C000000 && g_node[3] == 0x5C000003 && g_node[4] == 0x5C000004);
    }
    if (ThePointer.Info) CHECK(g_info[1] == 1 && g_info[3] == (D)(g_object + 1) && g_info[0] == 0x5B000000 && g_info[4] == 0x5B000004);
}
int main()
{
    D there = 1, block[3]; int i;
    block[0] = 1; block[1] = 0; block[2] = 0; Run("", &there, block); CHECK(block[0] == 1); Run("", &there, 0);
    g_noInfo = true; Run("ONI", 0, 0); g_noInfo = false; g_noObject = true; Run("O", 0, 0);
    g_old[0] = 2; g_old[1] = (D)OldGone; g_old[2] = 0x4321; Run("O", 0, g_old); CHECK(g_old[0] == 1); Run("Ozx", 0, g_old); g_noObject = false;
    g_old[0] = 3; Run("ONI", 0, g_old); CHECK(g_old[0] == 2); g_old[0] = 1; Run("ONzxI", 0, g_old);
    Run("ONI", 0, 0); Destroy destroy = (Destroy)g_info[2]; CHECK(destroy != 0);
    g_log[0] = 0; destroy(0); CHECK(!g_log[0]); destroy(g_object + 1); CHECK(!strcmp(g_log, "~o"));
    for (i = 0; i < 8; ++i) { g_log[0] = 0; char* level = (char*)_alloca(16); void* p = ((Slot0)ManagerTable[0])(g_object + 1, 0, i); CHECK(level - (char*)_alloca(16) == 16); CHECK(p == g_object + 1 && !strcmp(g_log, i & 1 ? "~o" : "~")); }
    printf(g_fails ? "00436fb0_TEST FAIL\n" : "00436fb0_TEST PASS\n"); return g_fails ? 1 : 0;
}
