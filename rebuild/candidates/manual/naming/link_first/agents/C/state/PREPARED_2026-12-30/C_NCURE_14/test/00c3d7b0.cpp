// Links the row's object: CCodaListener::~CCodaListener(). The class's vtable, the update flags at +0x48 as for a new listener, then the base destructor (bound here).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // in the row's object
static unsigned long g_mem[24]; static int g_bases = 0; extern "C" void __fastcall BaseGone(unsigned long* self, int) { ++g_bases; CHECK(self == &g_mem[2] && self[0] == (unsigned long)OwnTable && self[18] == 0x80000000); }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??1CCodaListener@@UAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CCodaListener@@6B@")
#pragma comment(linker, "/alternatename:??1CCodaObject@@UAE@XZ=@BaseGone@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:_CodaFree=_Never")
int main()
{
    int i; for (i = 0; i < 24; ++i) g_mem[i] = 0x5A5A5A5A; Row(&g_mem[2], 0); CHECK(g_bases == 1);
    for (i = 0; i < 24; ++i) if (i != 2 && i != 20) CHECK(g_mem[i] == 0x5A5A5A5A);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00c3d7b0_TEST PASS\n");
    return 0;
}
